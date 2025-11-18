#ifndef __UART_H__
#define __UART_H__

#include "base_reg.h"
#include "gpio.h"

// UART 寄存器结构体定义
typedef struct {
    // FIFO 配置寄存器 (0x00-0x10)
    volatile uint32_t FIFO;           // 0x00: FIFO 数据寄存器
    volatile uint32_t INT_RAW;        // 0x04: 原始中断状态
    volatile uint32_t INT_ST;         // 0x08: 屏蔽中断状态
    volatile uint32_t INT_ENA;        // 0x0C: 中断使能位
    volatile uint32_t INT_CLR;        // 0x10: 中断清除位
    
    // 配置寄存器 (0x14-0x2C)
    volatile uint32_t CLKDIV;         // 0x14: 时钟分频配置
    volatile uint32_t AUTOBAUD;       // 0x18: 波特率自检寄存器配置
    volatile uint32_t STATUS;         // 0x1C: UART 状态寄存器
    volatile uint32_t CONF0;          // 0x20: 配置寄存器 0
    volatile uint32_t CONF1;          // 0x24: 配置寄存器 1
    volatile uint32_t LOWPULSE;       // 0x28: 波特率自检最低低电平脉冲持续时间寄存器
    volatile uint32_t HIGHPULSE;      // 0x2C: 波特率自检最短高电平脉冲持续时间寄存器
    
    // 流控和配置寄存器 (0x30-0x44)
    volatile uint32_t RXD_CNT;        // 0x30: 波特率自检沿变化计数寄存器
    volatile uint32_t FLOW_CONF;      // 0x34: 软件流控配置
    volatile uint32_t SLEEP_CONF;     // 0x38: 睡眠模式配置
    volatile uint32_t SWFC_CONF;      // 0x3C: 软件流控字符配置
    volatile uint32_t IDLE_CONF;      // 0x40: 帧结束空闲配置
    volatile uint32_t RS485_CONF;     // 0x44: RS485 模式配置
    
    // AT 转义序列检测寄存器 (0x48-0x54)
    volatile uint32_t AT_CMD_PRECNT;  // 0x48: 字符序列发送前的时序配置
    volatile uint32_t AT_CMD_POSTCNT; // 0x4C: 字符序列发送后的时序配置
    volatile uint32_t AT_CMD_GAPTOUT; // 0x50: 超时配置寄存器
    volatile uint32_t AT_CMD_CHAR;    // 0x54: AT 转义序列检测配置
    
    // 存储器和FIFO状态寄存器 (0x58-0x6C)
    volatile uint32_t MEM_CONF;       // 0x58: UART 阈值和分配配置
    volatile uint32_t MEM_TX_STATUS;  // 0x5C: TX FIFO 写入、读取偏移地址
    volatile uint32_t MEM_RX_STATUS;  // 0x60: RX FIFO 写入、读取偏移地址
    volatile uint32_t MEM_CNT_STATUS; // 0x64: 接受和发送存储器配置
    volatile uint32_t POSPULSE;       // 0x68: 波特率自检高电平脉冲寄存器
    volatile uint32_t NEGPULSE;       // 0x6C: 波特率自检低电平脉冲寄存器
} uart_t;



typedef struct 
{
    uint32_t baudRate;       //波特率
    uint32_t wordLength;     // 数据长度
    uint32_t parity;         // 奇偶校验
    uint32_t stopBits;       // 停止位
    uint32_t mode;           // USART_MODE_xx
    uint8_t  fifoEnable;     // 0/1：是否开启 FIFO     
}uart_init_t;

void uart2_gpio_init(void);


void uart2_init(void);















// UART寄存器结构体封装（按地址偏移顺序排列）
typedef struct {
    // FIFO数据寄存器
    volatile unsigned int FIFO;                // 0x0000 FIFO 数据寄存器 (读/写)
    volatile unsigned int INT_RAW;             // 0x0004 原始中断状态 (只读)
    volatile unsigned int INT_ST;              // 0x0008 屏蔽中断状态 (只读)
    volatile unsigned int INT_ENA;             // 0x000C 中断使能位 (读/写)
    volatile unsigned int INT_CLR;             // 0x0010 中断清除位 (只写)
    volatile unsigned int CLKDIV;              // 0x0014 时钟分频配置 (读/写)
    volatile unsigned int AUTOBAUD;            // 0x0018 波特率自检寄存器配置 (读/写)
    volatile unsigned int STATUS;              // 0x001C UART 状态寄存器 (只读)
    volatile unsigned int CONF0;               // 0x0020 配置寄存器 0 (读/写)
    volatile unsigned int CONF1;               // 0x0024 配置寄存器 1 (读/写)
    volatile unsigned int LOWPULSE;            // 0x0028 波特率自检最低低电平脉冲持续时间寄存器 (只读)
    volatile unsigned int HIGHPULSE;           // 0x002C 波特率自检最短高电平脉冲持续时间寄存器 (只读)
    volatile unsigned int RXD_CNT;             // 0x0030 波特率自检沿变化计数寄存器 (只读)
    volatile unsigned int FLOW_CONF;           // 0x0034 保留
    volatile unsigned int SLEEP_CONF;          // 0x0038 睡眠模式配置 (读/写)
    volatile unsigned int SWFC_CONF;           // 0x003C 软件流控字符配置 (读/写)
    volatile unsigned int IDLE_CONF;           // 0x0040 帧结束空闲配置 (读/写)
    volatile unsigned int RS485_CONF;          // 0x0044 RS485 模式配置 (读/写)
    volatile unsigned int AT_CMD_PRECNT;       // 0x0048 字符序列发送前的时序配置 (读/写)
    volatile unsigned int AT_CMD_POSTCNT;      // 0x004C 字符序列发送后的时序配置 (读/写)
    volatile unsigned int AT_CMD_GAPTOUT;      // 0x0050 超时配置寄存器 (读/写)
    volatile unsigned int AT_CMD_CHAR;         // 0x0054 AT 转义序列检测配置 (读/写)
    volatile unsigned int MEM_CONF;            // 0x0058 UART 阈值和分配配置 (读/写)
    volatile unsigned int MEM_TX_STATUS;       // 0x005C TX FIFO 写入、读取偏移地址 (只读)
    volatile unsigned int MEM_RX_STATUS;       // 0x0060 RX FIFO 写入、读取偏移地址 (只读)
    volatile unsigned int MEM_CNT_STATUS;      // 0x0064 接受和发送存储器配置 (只读)
    volatile unsigned int POSPULSE;            // 0x0068 波特率自检高电平脉冲寄存器 (只读)
    volatile unsigned int NEGPULSE;            // 0x006C 波特率自检低电平脉冲寄存器 (只读)
} uart_t;










#endif 