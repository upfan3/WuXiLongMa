# 逆变器 Modbus 寄存器映射修改方案

## 一、背景分析

### 1.1 协议对照

根据 H52C0 监控模块上位机 ModBus 通信协议文档：

| 上位机输入寄存器地址 | 含义 | 逆变器侧协议对应 |
|---|---|---|
| 660~662 | 1号逆变器：输出电压(0.1V)、输出电流(0.01A)、输出功率(0.01W) | AI寄存器 3~5（Vac_out, Iac_out, P_out） |
| 663~665 | 1号逆变器：保留 | — |
| 666~667 | 保留 | — |
| ... | 每台逆变器占6个寄存器 | |
| 70 | 1号逆变器告警 | DI寄存器 8 |
| 71 | 2号逆变器告警 | DI寄存器 8 |
| ... | 每台逆变器占1个寄存器 | |

> 注意：上位机协议中每台逆变器AI只占6个寄存器（电压/电流/功率+3保留），而逆变器设备侧AI有8个（多了直流输入电压、交流输入频率、负载率、温度）。如果需要在上位机侧暴露全部8个AI值，则需要将AI区域扩展为每台8个寄存器（660~667对应1号逆变器全部8个AI）。

### 1.2 当前代码现状

**逆变器数据结构（user/globalval.h）**：
- `inv` 是单个 `Inverter_t` 变量（非数组），只存储1台逆变器数据
- `Inverter_t` 包含 AI 字段（Vdc_in, Vac_in, Freq_in, Vac_out, Iac_out, P_out, Load_rate, Temp）、DI_status、各告警位、版本号

**逆变器数据采集（user/user.cpp）**：
- `InvCmdPolling()` 轮询地址 0~14（INVERT_NUM=0x0F），但所有逆变器数据都写入同一个 `inv` 变量（后者覆盖前者）
- `Inv_ReadReg(offset)` 按 offset 0~10 返回 `inv` 结构体字段

**Modbus RTU 处理（user/battery.cpp）**：
- `gModbusReg[]` 大小 = `MB_BATT_BASE` = 0x0200，存放电池数据
- `maxReg = LI_BATTERY_NUM * MB_BATT_BASE` = 6 × 0x200 = 0x0C00
- 被注释掉的代码引用了 `MB_BATT_AREA_END`、`MB_INV`、`MB_INV_AI_END`、`MB_INV_BASE` 等未定义的宏
- 03H/04H 读命令的范围校验使用 `maxReg`，只覆盖电池区域
- 06H 写命令同样只覆盖电池区域

**核心问题**：
1. `inv` 是单变量，无法存储多台逆变器数据
2. 被注释代码引用的宏 `MB_BATT_AREA_END`、`MB_INV`、`MB_INV_AI_END`、`MB_INV_BASE` 均未定义
3. `maxReg` 只覆盖电池区域，逆变器地址超出范围会被拒绝
4. 06H 写命令的范围校验也需要同步修改

---

## 二、修改方案

### 2.1 设计思路

```
Modbus 寄存器地址空间布局：
┌─────────────────────────────────────────────────────┐
│ 0x0000 ~ 0x0BFF  电池区域（6块 × 0x200）           │  ← gModbusReg[]
│ 0x0C00 ~ 0x0C07  逆变器1 AI（660~667 = 8个寄存器） │  ← Inv_ReadReg(0~7)
│ 0x0C08 ~ 0x0C0F  逆变器2 AI（668~675）             │  ← Inv_ReadReg(0~7) 第2台
│ ...                                                 │
│ 0x0C00 + N*8     逆变器N AI                         │
│                                                     │
│ 告警区域（单独映射到地址70）                         │  ← 特殊处理
└─────────────────────────────────────────────────────┘
```

**关键决策**：上位机协议中逆变器AI地址 660~667 和告警地址 70 是输入寄存器（功能码04）的地址，与电池区域（保持寄存器/输入寄存器 0~719）在同一地址空间内。

由于电池区域占 0x0000~0x0BFF（0~3071），而逆变器AI地址 660~667 落在电池区域内（660 < 3072），存在地址冲突。因此需要将逆变器区域映射到电池区域之后。

**建议方案**：将逆变器数据映射到电池区域之后的扩展地址空间，同时在上位机查询时进行地址转换。

### 2.2 具体修改步骤

#### 步骤1：将 `inv` 改为数组（globalval.h）

```c
// 修改前：
extern Inverter_t inv;

// 修改后：
#define INV_MAX_NUM  10  // 最多支持10台逆变器（按协议660~719共10台）
extern Inverter_t inv[INV_MAX_NUM];
```

#### 步骤2：修改 `Inv_ReadReg` 支持逆变器编号（user.cpp）

```c
// 修改前：
static u16 Inv_ReadReg(u16 offset)

// 修改后：
u16 Inv_ReadReg(u8 invIndex, u16 offset)
{
    if (invIndex >= INV_MAX_NUM) return 0;
    switch (offset)
    {
        case 0:  return inv[invIndex].Vdc_in;
        case 1:  return inv[invIndex].Vac_in;
        case 2:  return inv[invIndex].Freq_in;
        case 3:  return inv[invIndex].Vac_out;
        case 4:  return inv[invIndex].Iac_out;
        case 5:  return inv[invIndex].P_out;
        case 6:  return inv[invIndex].Load_rate;
        case 7:  return inv[invIndex].Temp;
        case 8:  return inv[invIndex].DI_status;   // 告警/DI
        case 9:  return inv[invIndex].VersionHigh;
        case 10: return inv[invIndex].VersionLow;
        default: return 0;
    }
}
```

> 注意：需要将函数从 `static` 改为非 static（或在 battery.cpp 中 extern 声明），以便 battery.cpp 调用。

#### 步骤3：修改逆变器数据解析，按地址索引写入（user.cpp）

在 `ParseInverterData` 函数中，将所有 `inv.xxx` 改为 `inv[当前逆变器索引].xxx`：

```c
// 需要传入当前逆变器索引 invIndex
// 将 inv.Vdc_in = Inverter_buf[0]; 
// 改为 inv[invIndex].Vdc_in = Inverter_buf[0];
// 以此类推
```

#### 步骤4：定义逆变器 Modbus 地址映射宏（battery.cpp）

```c
// ===================== 逆变器区域 Modbus 地址映射 =====================
// 电池区域: 0x0000 ~ (LI_BATTERY_NUM * MB_BATT_BASE - 1)
#define MB_BATT_AREA_END     (LI_BATTERY_NUM * MB_BATT_BASE)   // 0x0C00

// 逆变器AI区域：每台8个寄存器，紧跟电池区域之后
#define MB_INV_AI_BASE       MB_BATT_AREA_END                  // 0x0C00
#define MB_INV_AI_REGS       8                                  // 每台逆变器8个AI寄存器
#define MB_INV_AI_END        (MB_INV_AI_BASE + INV_MAX_NUM * MB_INV_AI_REGS)  // 0x0C00 + 80 = 0x0C50

// 逆变器告警区域：每台1个寄存器，紧跟AI区域之后
#define MB_INV_WAR_BASE      MB_INV_AI_END                     // 0x0C50
#define MB_INV_WAR_END       (MB_INV_WAR_BASE + INV_MAX_NUM)   // 0x0C5A

// 总寄存器空间上限
#define MB_TOTAL_REG_END     MB_INV_WAR_END
```

#### 步骤5：修改 `ModbusRTU_HandleFrame` 中的读寄存器逻辑（battery.cpp）

**修改 maxReg**：

```c
// 修改前：
u16 maxReg = LI_BATTERY_NUM * MB_BATT_BASE;

// 修改后：
u16 maxReg = MB_TOTAL_REG_END;
```

**修改03H/04H读寄存器的数据获取逻辑**：

```c
for (u16 i = 0; i < count; i++)
{
    u16 v;
    u16 regAddr = start + i;

    if (regAddr < MB_BATT_AREA_END)  // 电池区域
    {
        v = gModbusReg[regAddr];
    }
    else if (regAddr >= MB_INV_AI_BASE && regAddr < MB_INV_AI_END)  // 逆变器AI区域
    {
        u16 offset = regAddr - MB_INV_AI_BASE;
        u8 invIndex = offset / MB_INV_AI_REGS;   // 逆变器编号 0~9
        u16 fieldOffset = offset % MB_INV_AI_REGS; // 寄存器偏移 0~7
        v = Inv_ReadReg(invIndex, fieldOffset);
    }
    else if (regAddr >= MB_INV_WAR_BASE && regAddr < MB_INV_WAR_END)  // 逆变器告警区域
    {
        u8 invIndex = regAddr - MB_INV_WAR_BASE;
        v = Inv_ReadReg(invIndex, 8);  // offset=8 对应 DI_status
    }
    else
    {
        v = 0;  // 无效地址
    }

    send[3 + i*2]     = v >> 8;
    send[3 + i*2 + 1] = v & 0xFF;
}
```

**修改06H写寄存器的范围校验**：

```c
// 修改前：
if (reg >= maxReg)

// 修改后（06H只允许写电池区域，逆变器区域只读）：
if (reg >= MB_BATT_AREA_END)
{
    send[0] = addr; send[1] = func | 0x80; send[2] = 0x02;
    u16 crc = count_CRC(send, 3);
    send[3] = crc & 0xFF; send[4] = crc >> 8;
    return 5;
}
```

#### 步骤6：处理上位机地址到内部地址的转换（可选）

如果上位机直接按协议文档中的地址 660~667 / 70 查询，则需要在读寄存器逻辑中增加地址映射：

```c
// 地址映射方案B：直接映射协议地址
// 上位机查询地址 660~667 → 1号逆变器AI
// 上位机查询地址 70 → 1号逆变器告警

// 在03H/04H处理中，先判断是否是逆变器协议地址：
if (regAddr >= 660 && regAddr <= 719)  // 逆变器AI区域（协议地址）
{
    u16 offset = regAddr - 660;
    u8 invIndex = offset / 6;        // 每台6个寄存器
    u16 fieldOffset = offset % 6;    // 0=电压, 1=电流, 2=功率, 3~5=保留
    // 映射到 Inv_ReadReg 的 offset
    u16 aiMap[6] = {3, 4, 5, 0, 0, 0}; // 电压→3, 电流→4, 功率→5, 保留→0
    v = Inv_ReadReg(invIndex, aiMap[fieldOffset]);
}
else if (regAddr >= 70 && regAddr <= 79)  // 逆变器告警区域（协议地址）
{
    u8 invIndex = regAddr - 70;
    v = Inv_ReadReg(invIndex, 8);  // DI_status
}
else if (regAddr < MB_BATT_AREA_END)  // 电池区域
{
    v = gModbusReg[regAddr];
}
else
{
    v = 0;
}
```

> **推荐使用方案B**（直接映射协议地址），这样上位机无需修改查询地址，直接按协议文档中定义的地址 660~667、70 即可访问逆变器数据。

---

## 三、方案对比

| 对比项 | 方案A（扩展地址空间） | 方案B（直接映射协议地址，推荐） |
|---|---|---|
| 上位机是否需要改地址 | 需要，改为电池区域之后的扩展地址 | 不需要，直接用协议文档地址660/70 |
| 代码复杂度 | 较低，地址连续 | 稍高，需要地址映射 |
| 与协议文档一致性 | 不一致，内部扩展地址 | 完全一致 |
| 对现有电池区域影响 | 无冲突 | 需确认电池区域不使用660~667和70 |

**方案B的地址冲突风险**：
- 电池区域：每块电池 0x200=512 个寄存器，6块共 3072 个（0~3071）
- 地址 70 和 660~667 均落在 0~3071 范围内
- 如果电池区域实际使用了这些地址，则存在冲突

> 需要确认：电池区域是否实际占用了地址 70 和 660~667。如果没有占用（只是预留空间），则方案B可行；如果占用了，则只能用方案A。

---

## 四、修改文件清单

| 文件 | 修改内容 |
|---|---|
| `user/globalval.h` | 1. 添加 `#define INV_MAX_NUM 10`；2. 将 `extern Inverter_t inv;` 改为 `extern Inverter_t inv[INV_MAX_NUM];` |
| `user/user.cpp` | 1. `Inv_ReadReg` 改为 `u16 Inv_ReadReg(u8 invIndex, u16 offset)`，去掉 static；2. 数据解析函数中 `inv.xxx` 改为 `inv[invIndex].xxx`；3. 添加函数声明到头文件或 extern |
| `user/battery.cpp` | 1. 添加逆变器地址映射宏定义；2. 修改 `ModbusRTU_HandleFrame` 中的 `maxReg`；3. 取消注释03H/04H读逻辑并按方案重写；4. 修改06H写范围校验 |

---

## 五、注意事项

1. **`inv` 数组大小**：协议支持10台逆变器（660~719共60个寄存器/6=10台），但当前 `INVERT_NUM=0x0F=15`，轮询地址 0~14。需要确认实际接入的逆变器数量，`INV_MAX_NUM` 取 10 即可（协议上限），或根据实际配置。

2. **逆变器轮询与数据存储**：当前 `InvCmdPolling` 轮询地址 0~14 但都写入同一个 `inv`。改为数组后，需要将轮询地址作为数组索引传入解析函数。

3. **地址冲突确认**：如果采用方案B，务必确认电池区域（`gModbusReg[]`）没有在地址 70 和 660~667 处存放有效数据。从代码看，电池区域每块占 0x200 个寄存器，地址 70 落在第1块电池（0~511）范围内，地址 660 落在第2块电池（512~1023）范围内。如果这些位置有电池数据，则必须用方案A。

4. **功能码04 vs 03**：协议文档中逆变器AI和告警属于"输入寄存器"（功能码04），电池数据可能属于"保持寄存器"（功能码03）。当前代码03H和04H用同一逻辑处理。如果上位机用04H读逆变器、用03H读电池，则需要分开处理。
