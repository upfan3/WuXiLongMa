#include "USART.h"
#include "globalval.h"

#define COM1 0
#define COM2 1
#define COM3 2
#define COM4 3

#define COM1RECVBUF 1440
#define COM1SENDBUF 1440
#define COM4SENDBUF 1024

//--------------------- Modbus RTU 组帧辅助 ---------------------------------
#define MODBUS_FRAME_MAX   264          // 单帧最大长度(FC16 最多 246 字节数据 + 9 字节头尾)
static u8 modbusFrameBuf[MODBUS_FRAME_MAX];

// 计算前 len 字节的 Modbus CRC16 (多项式 0xA001, 低字节在前)
static u16 ModbusCrc16(const u8 *p, u16 len)
{
	u16 crc = 0xFFFF;
	for(u16 i = 0; i < len; i++)
	{
		crc ^= (u16)p[i];
		for(u8 j = 0; j < 8; j++)
		{
			if(crc & 0x0001) { crc >>= 1; crc ^= 0xA001; }
			else             { crc >>= 1; }
		}
	}
	return crc;
}

// 校验一帧请求(len 为含 CRC 的整帧长度)
static bool ModbusCrcOk(const u8 *p, u16 len)
{
	if(len < 4) return false;
	u16 calc = ModbusCrc16(p, len - 2);
	u16 recv = (u16)p[len - 2] | ((u16)p[len - 1] << 8);
	return (calc == recv);
}

// 由功能码推断 Modbus RTU 请求帧总长(含 CRC)
// 返回: >0 期望帧长; 0 数据不足暂无法判定; 0xFFFF 非法帧
static u16 ModbusReqFrameLen(const u8 *p, u16 avail)
{
	if(avail < 2) return 0;
	switch(p[1])
	{
		case 0x01: case 0x02: case 0x03: case 0x04:
		case 0x05: case 0x06: case 0x07: case 0x08:
		case 0x0B: case 0x0C: case 0x11:
			return 8;                       // 定长请求: 地址+功能码+4字节+CRC
		case 0x0F: case 0x10:
			if(avail < 7) return 0;         // 需要读到字节数域
			{
				u8 bc = p[6];               // 数据字节数
				if((bc == 0) || (bc & 0x01) || (bc > 246)) return 0xFFFF;
				return (u16)(9 + bc);       // 地址+功能码+4字节+字节数+数据+CRC
			}
		default:
			return 8;                       // 未知功能码按定长请求处理, 由上层回异常
	}
}


//---------------------------GD32F105 usart硬件相关配置----------------------------------------------
const Ts_gpio usartCtrIO[4]={ GPIOA,GPIO_PIN_8 ,GPIOD,GPIO_PIN_7 ,GPIOE,GPIO_PIN_15 ,GPIOA,GPIO_PIN_15};
const Ts_gpio  usartTxIO[4]={ GPIOA,GPIO_PIN_9 ,GPIOD,GPIO_PIN_5 ,GPIOB,GPIO_PIN_10 ,GPIOC,GPIO_PIN_10};
const Ts_gpio  usartRxIO[4]={GPIOA,GPIO_PIN_10 ,GPIOD,GPIO_PIN_6 ,GPIOB,GPIO_PIN_11 ,GPIOC,GPIO_PIN_11};
const uint32_t usartCom[4]={USART0,USART1,USART2,UART3};
const rcu_periph_enum usartRCUCom[4]  ={RCU_USART0,RCU_USART1,RCU_USART2,RCU_UART3};
const rcu_periph_enum usartRCUTxRx[4] ={RCU_GPIOA ,RCU_GPIOD ,RCU_GPIOB ,RCU_GPIOC};
const rcu_periph_enum usartRCUCTR[4]  ={RCU_GPIOA ,RCU_GPIOD ,RCU_GPIOE ,RCU_GPIOA};
const Ts_nvic usartNvic[4]={USART0_IRQn,0,2,USART1_IRQn,0,3,USART2_IRQn,1,2,UART3_IRQn,1,3};//中断优先级配置

//*************初始化USART合局变量*******************************************************************/
Queue<u8> com4rbuf(COM1RECVBUF),com4sbuf(COM4SENDBUF);
Queue<u8> com3rbuf(40),com3sbuf(15);
Queue<u8> com1rbuf(450),com1sbuf(16);
UsartPort gcom4(COM4,9600,&com4rbuf,&com4sbuf);
UsartPort gcom3(COM3,9600,&com3rbuf,&com3sbuf); //背板RS485_2
UsartPort gcom1(COM1,9600,&com1rbuf,&com1sbuf); //背板RS485_1
UsartPort *pusart4=&gcom4;
UsartPort *pusart3=&gcom3;	
UsartPort *pusartBatt   = &gcom1;
//#pragma arm section code=".ARM.__at_0x8002440" 
extern u16 packlen;
//extern u8 UpdateFlag;
#ifdef __cplusplus
 extern "C" {
#endif
	
/*usart时钟及GPIO配置*/
void usart_gpio_config(u8 Comid)
{
	         rcu_periph_clock_enable(RCU_AF);
	         rcu_periph_clock_enable( usartRCUCom[Comid]);//串口时钟使能
	         rcu_periph_clock_enable(usartRCUTxRx[Comid]);//收发引脚时钟使能
	         rcu_periph_clock_enable( usartRCUCTR[Comid]);//控制引脚时钟使能
	         gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);
	         gpio_init(usartRxIO[Comid].gpio_periph , GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,usartRxIO[Comid].pin); //USART_RX
	         gpio_init(usartTxIO[Comid].gpio_periph , GPIO_MODE_AF_PP,       GPIO_OSPEED_50MHZ,usartTxIO[Comid].pin); //USART_TX
	         gpio_init(usartCtrIO[Comid].gpio_periph,GPIO_MODE_OUT_PP,       GPIO_OSPEED_50MHZ,usartCtrIO[Comid].pin);//USART_485_CTR
					 gpio_bit_reset(usartCtrIO[Comid].gpio_periph, usartCtrIO[Comid].pin);//设置为接收模式
}
	


	
	 


/*usart寄存器配置*/
void usart_config(u8 Comid,uint16_t usart_baudrate)
{
	
	 /* USART configure */
    usart_deinit( usartCom[Comid]);
    usart_baudrate_set( usartCom[Comid], usart_baudrate);
    usart_word_length_set( usartCom[Comid], USART_WL_8BIT);
    usart_stop_bit_set( usartCom[Comid], USART_STB_1BIT);
    usart_parity_config( usartCom[Comid], USART_PM_NONE);
    usart_hardware_flow_rts_config( usartCom[Comid], USART_RTS_DISABLE);
    usart_hardware_flow_cts_config( usartCom[Comid], USART_CTS_DISABLE);
    usart_receive_config( usartCom[Comid], USART_RECEIVE_ENABLE);
    usart_transmit_config( usartCom[Comid], USART_TRANSMIT_ENABLE);
    usart_enable( usartCom[Comid]);
	
	
	
	
}



/*usart中断优先级配置*/
void usart_nvic_config(u8 Comid)
{
	
	nvic_irq_enable(usartNvic[Comid].nvic_irq,
	                usartNvic[Comid].nvic_irq_pre_priority,
	                usartNvic[Comid].nvic_irq_sub_priority);

}




/*Usart初始化*/
void Usart_Init(u8 Comid,uint16_t usart_baudrate)
{
	usart_gpio_config(Comid);
	usart_config(Comid,usart_baudrate);
	usart_nvic_config(Comid);
	usart_interrupt_enable(usartCom[Comid], USART_INT_RBNE);
	usart_interrupt_enable(usartCom[Comid], USART_INT_IDLE);   // 空闲线检测: 判定 Modbus RTU 帧结束

}

void UART3_IRQHandler ()
{
	
	UsartPort::IRQpfn(gcom4);
}


void USART0_IRQHandler ()
{
	
	UsartPort::IRQpfn(gcom1);
}


void USART2_IRQHandler ()
{
	
	UsartPort::IRQpfn(gcom3);
}

#ifdef __cplusplus
}
#endif

void UsartPort::EnableRecv(void)
{
	usart_interrupt_enable(usartCom[m_Comid], USART_INT_RBNE);
}

void UsartPort::DisableRecv(void)
{
	usart_interrupt_disable(usartCom[m_Comid], USART_INT_RBNE);
}
void UsartPort::CRCcheck(u8 *pdat,u16 len)
{	//计算CRC校验值
		u16 regcrc=0xFFFF;
			for( u8 i=0;i<len-2;i++)
			{
				regcrc=regcrc^(u16)pdat[i];
				for(u8 j=0;j<8;j++)
				{
					   if((regcrc&0x0001)==0x0001)
						 {
							  regcrc=regcrc>>1;
							 regcrc=regcrc^0xA001;
					
							
						 }
             else
						 {
							 regcrc=regcrc>>1;
						 }
						 
							
				}
				
				
				
			}
			
     *(u16 *)&pdat[len-2]=regcrc;
}

UsartPort::UsartPort(u8 Comid,u16 bouad,Queue<u8> *rdatbuf,Queue<u8> *sdatbuf)
{
	   Usart_Init(Comid,bouad);
	         m_precvdat=rdatbuf;
	         m_psenddat=sdatbuf;
	         m_pCtrIo=(Ts_gpio *)&usartCtrIO[Comid];
	         m_Comid=Comid;
	         m_rendflag=0;
	         m_frameEnd=0;
	         m_tail=0x0d;
	         

}



void UsartPort::SendData(u8 *pbuf,u16 len)
{
	u16 i=0;

		
			 if(m_psenddat==NULL) return;
			 if(m_pCtrIo!=NULL)
			  gpio_bit_set(m_pCtrIo->gpio_periph, m_pCtrIo->pin);//设置为发送模式
				while(len--)
				{
					m_psenddat->push(pbuf[i++]);
		
				}

				 usart_interrupt_enable(usartCom[m_Comid], USART_INT_TBE); 
		
}

void UsartPort::SendDataEx(u8 *pbuf,u16 len)
{

	
    m_psenddat->base=pbuf;
    m_psenddat->write=len;
    m_psenddat->maxsize=4096;
    m_psenddat->read=0;

   gpio_bit_set(m_pCtrIo->gpio_periph, m_pCtrIo->pin);//设置为发送模式
     usart_interrupt_enable(usartCom[m_Comid], USART_INT_TBE); 

}

void UsartPort::SendDataReplace(u8 *pbuf,u16 len)
{
    if(m_psenddat==NULL || pbuf==NULL || len==0) return;
    // 未分配自有发送缓冲时，退化为原 SendDataEx 方式
    if(m_psenddat->base==NULL || m_psenddat->maxsize==0)
    {
        SendDataEx(pbuf,len);
        return;
    }
    // 队列最大可用字节数为 maxsize-1（环形队列判满留1字节）
    if(len >= m_psenddat->maxsize) return;   // 放不下则丢弃本帧，不发送

    // 等上一帧发送完（发送队列清空）再覆盖，避免新旧帧交错
    // 本函数只在任务上下文被调用，可延时等待；正常一问一答时队列已空不会等待
    u32 tmo = 0;
    while(!m_psenddat->IsEmpty())
    {
        vTaskDelay(pdMS_TO_TICKS(1));
        if(++tmo > 600) return;   // 异常忙超时则放弃本次响应
    }

    // 关闭本串口发送类中断，防止覆盖过程中被发送中断改写队列
    usart_interrupt_disable(usartCom[m_Comid], USART_INT_TBE);
    usart_interrupt_disable(usartCom[m_Comid], USART_INT_TC);

    m_psenddat->read  = 0;
    m_psenddat->write = 0;
    for(u16 i = 0; i < len; i++)
        m_psenddat->push(pbuf[i]);            // 整帧拷贝进自有发送队列

    if(m_pCtrIo != NULL)
        gpio_bit_set(m_pCtrIo->gpio_periph, m_pCtrIo->pin); // 485置发送
    usart_interrupt_enable(usartCom[m_Comid], USART_INT_TBE); // 启动发送
}

bool UsartPort::IsTxEmpty(void)
{
    return m_psenddat->IsEmpty();
}

u16 UsartPort::GetRxSize(void)
{
    if(m_precvdat == NULL) return 0;
    taskENTER_CRITICAL();
    u16 n = m_precvdat->size();
    taskEXIT_CRITICAL();
    return n;
}

bool UsartPort::GetRxByte(u8 &b)
{
    if(m_precvdat == NULL) return false;
    taskENTER_CRITICAL();
    bool ok = false;
    if(!m_precvdat->IsEmpty())
    {
        b  = m_precvdat->top();
        m_precvdat->pop();
        ok = true;
    }
    taskEXIT_CRITICAL();
    return ok;
}

void UsartPort::ClearRxBuf(void)
{
    if(m_precvdat == NULL) return;
    taskENTER_CRITICAL();
    m_precvdat->read  = 0;
    m_precvdat->write = 0;
    taskEXIT_CRITICAL();
}



void UsartPort::IRQpfn(UsartPort &s)
{u8 tmp;
	bool flag;
	
	if( usart_flag_get(usartCom[s.m_Comid], USART_FLAG_PERR) != RESET)
	{
		  usart_data_receive(usartCom[s.m_Comid]);
	}
	else if(usart_flag_get(usartCom[s.m_Comid], USART_FLAG_ORERR) != RESET)
	{
		   usart_data_receive(usartCom[s.m_Comid]);
	}
	else if(usart_flag_get(usartCom[s.m_Comid], USART_FLAG_FERR) != RESET)
	{
		   usart_data_receive(usartCom[s.m_Comid]);
	}
	
	if(usart_interrupt_flag_get(usartCom[s.m_Comid], USART_INT_FLAG_RBNE) != RESET)
	{
		   tmp=(u8)usart_data_receive(usartCom[s.m_Comid]);
		    
		    if(s.m_precvdat==NULL)  //接收指针为空,返回
							return ; 
            flag=s.m_precvdat->push(tmp)	;					
						if(!flag)//接收队列满，接收失败，返回
							return ;
						
						  if(s.m_tail==tmp)
						 {
							 s.m_rendflag=1;
						 }
	}
	else if(usart_interrupt_flag_get(usartCom[s.m_Comid], USART_INT_FLAG_IDLE) != RESET)
	{
		   /* 空闲线检测: 收完最后一个字节后线路空闲 >= 1 个字符时间,
		      说明本次数据突发已结束, 可作为 Modbus RTU 的帧边界 */
		   volatile u32 tmps;
		   tmps = USART_STAT(usartCom[s.m_Comid]);   // 先读 STAT
		   tmps = USART_DATA(usartCom[s.m_Comid]);   // 再读 DATA, 清除 IDLEF
		   (void)tmps;
		   s.m_frameEnd = 1;
	}
	else if(usart_interrupt_flag_get(usartCom[s.m_Comid], USART_INT_FLAG_TBE) != RESET)
	{
		    
		       if(s.m_psenddat->IsEmpty())//发送队列为空,返回
						 {
							  usart_interrupt_disable(usartCom[s.m_Comid],USART_INT_TBE);//关发送缓冲空中断
							  usart_interrupt_enable(usartCom[s.m_Comid], USART_INT_TC);//打开发送完成中断
							 
						 }
						 else //发送队列不为空,
						 {
							     tmp =s.m_psenddat->top();
		            
							    usart_data_transmit(usartCom[s.m_Comid], tmp);
		               s.m_psenddat->pop();
						 }
					 
				
	}else if(usart_interrupt_flag_get(usartCom[s.m_Comid], USART_INT_FLAG_TC) != RESET)
	{
		      usart_interrupt_flag_clear(usartCom[s.m_Comid], USART_INT_FLAG_TC);//清除收送完成中断标专
		      if(s.m_pCtrIo!=NULL)//若485控制脚存在
			    gpio_bit_reset(s.m_pCtrIo->gpio_periph, s.m_pCtrIo->pin);//设置为接收模式
				 usart_interrupt_disable(usartCom[s.m_Comid],USART_INT_TC);//关发送完成中断
	}
	
	
}


void  UsartPort::onRecvFrame(PTRFUN1 pFun)
{size_t _size,tmp;
	u8 *pdat=NULL;
	u8 *psend=NULL;
	u16 i=0;
   
	 

	  if(UpdateFlag==0)//非升级状态情况下
		{
        if(m_rendflag == 0)  
        {  
            if(m_precvdat->IsFull())  
            {  
                m_precvdat->write = 0;  
                m_precvdat->read = 0;  
            }  
            // ★ 0x7E/MNC 协议需要等 0x0D 帧尾  
            // Modbus RTU 用功能码定长 + CRC 判定帧边界  
            // 这里不 return，让后面根据数据内容判断  
        }  
        m_rendflag = 0;  
        _size = m_precvdat->size();  
        tmp = _size;  
  
        if(_size == 0)  
            return;  
  
        // ★ 跳过了 DisableRecv，先判断数据再决定是否处理  
        // 对于 Modbus：按帧长解析 + CRC 校验，逐帧消费（不依赖 0x0D 帧尾）  
        // 对于 0x7E/MNC：必须有 0x0D 帧尾才完整  
  
        // ===== 协议自动识别(修正) =====
        // 只按帧首字节判定协议: 0x7E 或 "MNC" 开头 = 1363 协议; 其它 = Modbus RTU
        // 不能在整段数据里搜索 0x7E! Modbus 的起始地址/寄存器数量/CRC 都可能恰好是 0x7E,
        // 一旦被误判为 1363 帧头, 又会因缺少 0x0D 帧尾而 return, 且不清空缓冲区,
        // 下一次轮询重复同样误判 -> 彻底不响应, 必须断电才能恢复。
        bool headerFound = false;
        if(m_precvdat->base[m_precvdat->read] == 0x7E)
        {
            headerFound = true;
        }
        else if(m_precvdat->base[m_precvdat->read] == 'M')
        {
            if(m_precvdat->size() >= 3 &&
               m_precvdat->base[m_precvdat->read + 1] == 'N' &&
               m_precvdat->base[m_precvdat->read + 2] == 'C')
            {
                headerFound = true;
            }
        }

        if(headerFound)  
        {  
            // 检查是否收到了 0x0D 帧尾（之前 m_rendflag 的标记）  
            // 如果当前没有帧尾标记，说明帧不完整，等待下次轮询  
            // 注意：这里 m_rendflag 已经被清零了，需要检查缓冲区末尾  
            if(m_precvdat->base[m_precvdat->write - 1] != 0x0D)  
            {  
                // 0x7E/MNC 帧不完整，等待更多数据  
                return;  
            }  
        }  
  
        DisableRecv();  
  
        pdat = &m_precvdat->base[m_precvdat->read];

			 
			 
			 
			 

			if(!headerFound)
			{
				/* ===== Modbus RTU: 逐帧解析, 按帧消费, 不再整包清空 ===== */
				DisableRecv();
				while(1)
				{
					u16 avail = m_precvdat->size();
					if(avail == 0) break;

					/* 把当前可用数据拷进本地缓冲, 规避环形缓冲回绕 */
					u16 n = (avail > MODBUS_FRAME_MAX) ? MODBUS_FRAME_MAX : avail;
					for(u16 k = 0; k < n; k++)
					{
						modbusFrameBuf[k] = m_precvdat->base[(m_precvdat->read + k) % m_precvdat->maxsize];
					}

					u16 need = ModbusReqFrameLen(modbusFrameBuf, n);

					if(need == 0xFFFF)                        /* 非法长度: 丢1字节重新同步 */
					{
						m_precvdat->read = (m_precvdat->read + 1) % m_precvdat->maxsize;
						continue;
					}

					if((need == 0) || (avail < need))         /* 本帧尚未收全 */
					{
						if(m_frameEnd)                        /* 线路已空闲 => 残帧, 丢弃 */
						{
							m_precvdat->read = m_precvdat->write;
						}
						break;                                /* 否则等下一次轮询 */
					}

					if(!ModbusCrcOk(modbusFrameBuf, need))    /* CRC 错: 丢1字节重新同步 */
					{
						m_precvdat->read = (m_precvdat->read + 1) % m_precvdat->maxsize;
						continue;
					}

					/* 一帧完整且 CRC 正确, 交给上层处理并逐帧应答 */
					if(pFun==NULL)
					{
						SendData(modbusFrameBuf,(u8)need);
					}
					else
					{
						u16 datlen=0;
						psend=(u8 *)pFun((u8 *)modbusFrameBuf,&datlen);
						if(psend!=NULL)
						{
							if(datlen==0) datlen= strlen((const char *)psend);
							if(datlen>0) SendDataReplace(psend,datlen);
							psend=NULL;
						}
					}

					m_precvdat->read = (m_precvdat->read + need) % m_precvdat->maxsize;
				}
				m_frameEnd = 0;
				EnableRecv();//打开串口接收中断
				return;
			}

			if(pFun==NULL)
			{
			  SendData(pdat,(u8)_size);
			}
			else{
				
				 u16 datlen=0;
				psend=(u8 *)pFun((u8 *)pdat,&datlen);
				
				if(psend!=NULL)
				{
					
				
					if(datlen==0)
					datlen= strlen((const char *)psend);//获取数据段长度
					
					if(datlen>0)
					{
						 SendDataReplace(psend,datlen);//响应请求(拷贝入队，避免覆盖)
					}
					
          	psend=NULL;				
					
				}

			}
			
				m_precvdat->read=0;
				m_precvdat->write=0;
				EnableRecv();//打开串口接收中断
			  
	
		}
		else if(UpdateFlag==1) //处理在线升级情况
		{	
			 u8 _ERR=0;
			 _size=m_precvdat->size();
				//taskENTER_CRITICAL();
			 if(_size< packlen)//接收数据包时为1046 接收校验包长为22
			 {
				 
				 

				 if(m_precvdat->IsFull())//接收缓冲满
				{
					  m_precvdat->write=0;
						m_precvdat->read=0;
					 _ERR=1;
				}
				else
				{
				  return;
				}
			 }
			 
			 
		DisableRecv();//关串口接收中断
			 
			 if(_ERR==1)//接收缓冲满错误处理
			 {
				   
				    pdat[7]=UPDATE_ERR;//返回错
			 }
			 else//无错误，复制接收数据
			{
   						tmp=_size;
      ////////////通信错误，开头多了几个无关字节/////////////////////

				for(u16 t=m_precvdat->read;t<m_precvdat->write;t++)
				{    if((m_precvdat->base[t]=='M')&&(m_precvdat->base[t+1]=='N')&&(m_precvdat->base[t+2]=='C'))
						{

							m_precvdat->read=t;
							 break;
						}
			  }
			////////////////////////////////////////////////////////////////////	
				
				

				 pdat=&m_precvdat->base[m_precvdat->read];
				
				
				

		    }
			
			        u16 datlen=0;
			        psend=(u8 *)pFun((u8 *)pdat,&datlen);//调用接收处理函数
								
								if(psend!=NULL)
								{
									
								 
									
									if(datlen>0)
									{
										 SendDataReplace(psend,datlen);//响应请求(拷贝入队，避免覆盖)
									}
									//vPortFree(psend);//释放发送数据内存
								
										psend=NULL;				
									
							}

								
							m_precvdat->read=0;
							m_precvdat->write=0;
							EnableRecv();//打开串口接收中断
	
    }
}

bool  UsartPort::onRecvCommon(PTRFUN1 pFun)
{
	size_t _size;
	u8 *pdat = NULL, i = 0;
	
	if(m_rendflag==0) //等待0x0D
	{
		if(m_precvdat->IsFull())
		{
				m_precvdat->write=0;
				m_precvdat->read=0;
		}
		
		return false;
		
	}

	m_rendflag = 0;
	_size = m_precvdat->size();
	pdat = m_precvdat->base;
	
	
	
	if(_size==0)
		return false;
	
	DisableRecv();//关串口接收中断
			 

			 	for(u16 t=m_precvdat->read;t<m_precvdat->write;t++)
				{    if(((m_precvdat->base[t]=='M')&&(m_precvdat->base[t+1]=='N')&&(m_precvdat->base[t+2]=='C'))||(m_precvdat->base[t]==0x7E))
						{

							m_precvdat->read=t;// 将读指针更新到帧头位置
							 break;
						}
			  }
			 // 定位到有效数据的起始位置
			  pdat=&m_precvdat->base[m_precvdat->read];
	
	if(pFun!=NULL)
	 pFun((u8 *)pdat,&_size);
	
	m_precvdat->write=0;
	m_precvdat->read=0;
  pdat	= NULL;	
	EnableRecv();//打开串口接收中断
	return true;
}


void  UsartPort::onRecvModulebus(PTRFUN1 pFun)
{
	u16 maxs  = m_precvdat->maxsize;
	u16 avail = m_precvdat->size();
	if(avail == 0)
		return;

	DisableRecv();   // 处理期间关接收中断(RBNE), 避免读写指针竞态

	u8 buf[264];
	if(avail > sizeof(buf)) avail = (u16)sizeof(buf);
	for(u16 k = 0; k < avail; k++)
		buf[k] = m_precvdat->base[(m_precvdat->read + k) % maxs];
	memset(&buf[avail], 0, sizeof(buf) - avail);   // 尾部清零, 防止上层越界读到脏数据

	u16 consumed = 0;
	while(avail - consumed >= 5)
	{
		u8 *p   = &buf[consumed];
		u16 left = avail - consumed;
		u8  func = p[1];
		u16 L   = 0;

		if(func & 0x80)                        // 异常应答: addr+func+code+CRC = 5
		{
			if(left >= 5 && ModbusCrcOk(p, 5)) L = 5;
		}
		else if(func == 0x06 || func == 0x10)  // 写应答: 8
		{
			if(left >= 8 && ModbusCrcOk(p, 8)) L = 8;
		}
		else if(func == 0x03 || func == 0x04)  // 读应答: 变长, 用 CRC 定界
		{
			u16 want = 5 + p[2];               // 先按声明的 byteCount 试
			if(want <= left && ModbusCrcOk(p, want))
				L = want;
			else                           // 声明长度和实际不符(BMS 字节数不准) -> 逐长度扫描
			{
				for(u16 cand = 5; cand <= left; cand++)
				{
					if(ModbusCrcOk(p, cand)) { L = cand; break; }
				}
			}
		}
		else                                   // 未知功能码/噪声 -> 丢 1 字节重新同步
		{
			consumed++;
			continue;
		}

		if(L == 0)
		{
			if(m_frameEnd)                     // 线路已空闲却仍无法定界 -> 丢 1 字节重新同步
			{
				consumed++;
				continue;
			}
			break;                             // 可能还在接收, 留给下次
		}

		if(pFun != NULL)
		{
			u16 flen = L;                  // 把 CRC 定界得到的真实帧长传给回调
			pFun(p, &flen);
		}

		consumed += L;
	}

	for(u16 k = 0; k < consumed; k++)
		m_precvdat->pop();

	m_frameEnd = 0;
	EnableRecv();      // 恢复接收中断
}


#pragma arm section







