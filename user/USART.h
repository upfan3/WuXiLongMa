#ifndef USART_H
#define USART_H

#include "Tqueue.h"


class UsartPort{
	
private:
	
u8 m_Comid ;
u32 m_bouad;
Queue<u8> *m_precvdat;
Queue<u8> *m_psenddat;
Ts_gpio *m_pCtrIo;
u8 m_tail;
u8 m_rendflag;
u8 m_frameEnd;   // 线路空闲(帧结束)标志: 由 USART IDLE 中断置位
//u8 m_Exdflag;
//u8 * m_Exdatabuf;
//u16 m_Exlen;
//u16 m_ExMax;

public:
	
//CanPort(void){};	
UsartPort(void)
{}
UsartPort(u8 Comid,u16 bouad,Queue<u8> *rdatbuf,Queue<u8> *sdatbuf);
u8 SendData(u8 *pdat);
void SendData(u8 *pbuf,u16 len);
void SendDataEx(u8 *pbuf,u16 len);
void SendDataReplace(u8 *pbuf,u16 len);   // 拷贝进自有发送队列，避免覆盖正在发送的帧
u16  GetRxSize(void);                    // 接收缓冲内可用字节数
bool GetRxByte(u8 &b);                   // 从接收缓冲取1字节并弹出
void ClearRxBuf(void);                   // 清空接收缓冲
static void IRQpfn(UsartPort &s);
void EnableRecv(void);
void DisableRecv(void);
void CRCcheck(u8 *pdat,u16 len);
 void onRecvFrame(PTRFUN1 pFun=NULL);
bool onRecvCommon(PTRFUN1 pFun);
void	onRecvModulebus(PTRFUN1 pFun);
bool IsTxEmpty(void);          // 发送队列是否已全部发出
 void SetTail(u8 taii)
 {
	   m_tail=taii;
 }	 
};





#endif

