#ifndef __BASE_REG_H__
#define __BASE_REG_H__

#include <stdint.h>

// 加密和安全外设
#define DPORT_REG_BASE           0x3FF00000UL
#define AES_ACCELERATOR_BASE     0x3FF01000UL
#define RSA_ACCELERATOR_BASE     0x3FF02000UL
#define SHA_ACCELERATOR_BASE     0x3FF03000UL
#define SECURE_BOOT_BASE         0x3FF04000UL

// 系统外设
#define CACHE_MMU_TABLE_BASE     0x3FF10000UL
#define PID_CONTROLLER_BASE      0x3FF1F000UL
#define SYSCON_BASE              0x3FF66000UL
#define RNG_BASE                 0x3FF75000UL  

// 通信接口
#define UART0_BASE               0x3FF40000UL
#define UART1_BASE               0x3FF50000UL
#define UART2_BASE               0x3FF6E000UL
#define SPI0_BASE                0x3FF43000UL
#define SPI1_BASE                0x3FF42000UL
#define SPI2_BASE                0x3FF64000UL
#define SPI3_BASE                0x3FF65000UL
#define I2C0_BASE                0x3FF53000UL
#define I2C1_BASE                0x3FF67000UL
#define I2S0_BASE                0x3FF4F000UL
#define I2S1_BASE                0x3FF6D000UL
#define TWAI_BASE                0x3FF6B000UL

// GPIO 和 IO 控制
#define GPIO_BASE_ADDR           0x3FF44000UL
#define IO_MUX_BASE_ADDR         0x3FF49000UL
#define RTC_BASE                 0x3FF48000UL

// 定时器和PWM
#define TIMG0_BASE               0x3FF5F000UL
#define TIMG1_BASE               0x3FF60000UL
#define LED_PWM_BASE             0x3FF59000UL
#define MCPWM0_BASE              0x3FF5E000UL
#define MCPWM1_BASE              0x3FF6C000UL
#define PCNT_BASE                0x3FF57000UL
#define RMT_BASE                 0x3FF56000UL

// 存储和外设接口
#define SDIO_SLAVE0_BASE         0x3FF4B000UL
#define SDIO_SLAVE1_BASE         0x3FF55000UL
#define SDIO_SLAVE2_BASE         0x3FF58000UL
#define SDMMC_BASE               0x3FF68000UL
#define UDMA0_BASE               0x3FF54000UL
#define UDMA1_BASE               0x3FF4C000UL

// 其他外设
#define EMAC_BASE                0x3FF69000UL
#define EFUSE_CONTROLLER_BASE    0x3FF5A000UL
#define FLASH_ENCRYPTION_BASE    0x3FF5B000UL


// *   IO_MUX寄存器定义
// * ============================================================
// *
#define IO_MUX_BASE_ADDR       0x3FF49000UL

#define IO_MUX_PIN_CTRL        (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0000))  // 引脚控制寄存器
#define IO_MUX_GPIO36          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0004))  // GPIO36 配置
#define IO_MUX_GPIO37          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0008))  // GPIO37 配置
#define IO_MUX_GPIO38          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x000C))  // GPIO38 配置
#define IO_MUX_GPIO39          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0010))  // GPIO39 配置
#define IO_MUX_GPIO34          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0014))  // GPIO34 配置
#define IO_MUX_GPIO35          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0018))  // GPIO35 配置
#define IO_MUX_GPIO32          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x001C))  // GPIO32 配置
#define IO_MUX_GPIO33          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0020))  // GPIO33 配置
#define IO_MUX_GPIO25          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0024))  // GPIO25 配置
#define IO_MUX_GPIO26          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0028))  // GPIO26 配置
#define IO_MUX_GPIO27          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x002C))  // GPIO27 配置
#define IO_MUX_MTMS            (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0030))  // JTAG TMS
#define IO_MUX_MTDI            (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0034))  // JTAG TDI
#define IO_MUX_MTCK            (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0038))  // JTAG TCK
#define IO_MUX_MTDO            (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x003C))  // JTAG TDO
#define IO_MUX_GPIO2           (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0040))  // GPIO2 配置
#define IO_MUX_GPIO0           (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0044))  // GPIO0 配置
#define IO_MUX_GPIO4           (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0048))  // GPIO4 配置
#define IO_MUX_GPIO16          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x004C))  // GPIO16 配置
#define IO_MUX_GPIO17          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0050))  // GPIO17 配置
#define IO_MUX_SD_DATA2        (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0054))  // SD 数据线2
#define IO_MUX_SD_DATA3        (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0058))  // SD 数据线3
#define IO_MUX_SD_CMD          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x005C))  // SD 命令线
#define IO_MUX_SD_CLK          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0060))  // SD 时钟线
#define IO_MUX_SD_DATA0        (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0064))  // SD 数据线0
#define IO_MUX_SD_DATA1        (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0068))  // SD 数据线1
#define IO_MUX_GPIO5           (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x006C))  // GPIO5 配置
#define IO_MUX_GPIO18          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0070))  // GPIO18 配置
#define IO_MUX_GPIO19          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0074))  // GPIO19 配置
#define IO_MUX_GPIO20          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0078))  // GPIO20 配置
#define IO_MUX_GPIO21          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x007C))  // GPIO21 配置
#define IO_MUX_GPIO22          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0080))  // GPIO22 配置
#define IO_MUX_U0RXD           (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0084))  // UART0 RX
#define IO_MUX_U0TXD           (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x0088))  // UART0 TX
#define IO_MUX_GPIO23          (*(io_mux_reg_t*)(IO_MUX_BASE_ADDR + 0x008C))  // GPIO23 配置

static io_mux_reg_t* const io_mux_map[40] = {
    &IO_MUX_GPIO0,0, &IO_MUX_GPIO2, 0, &IO_MUX_GPIO4, &IO_MUX_GPIO5,
    0,0,0,0,0,0,0,0,0,0,
    &IO_MUX_GPIO16,&IO_MUX_GPIO17,0,0,&IO_MUX_GPIO20,&IO_MUX_GPIO21,
    &IO_MUX_GPIO22,&IO_MUX_GPIO23,0,&IO_MUX_GPIO25,&IO_MUX_GPIO26,&IO_MUX_GPIO27,
    0,0,0,0,&IO_MUX_GPIO32,&IO_MUX_GPIO33,&IO_MUX_GPIO34,&IO_MUX_GPIO35,
    &IO_MUX_GPIO36,&IO_MUX_GPIO37,&IO_MUX_GPIO38,&IO_MUX_GPIO39
};





// 定义GPIO交换矩阵寄存器组指针（基地址0x3FF44000）
#define GPIO_SWAP_MATRIX ((gpio_swap_matrix_t*)0x3FF44000)


#define GPIO_FUNC_IN_SEL_CFG_ADDR(y)  (GPIO_BASE_ADDR + 0x130 + ((y) * 4))
#define GPIO_FUNC_OUT_SEL_CFG_ADDR(n) (GPIO_BASE_ADDR + 0x530 + ((n) * 4))

#define GPIO_FUNC_IN_SEL_CFG(y)   ((volatile gpio_func_in_sel_cfg_reg_t *)(GPIO_FUNC_IN_SEL_CFG_ADDR(y)))
#define GPIO_FUNC_OUT_SEL_CFG(n)  ((volatile gpio_func_out_sel_cfg_reg_t *)(GPIO_FUNC_OUT_SEL_CFG_ADDR(n)))


//定义uart0，uart1，uart2基地址
#define  UART0   ((uart_t *)0x50002000)
#define  UART1   ((uart_t *)0x50003000)
#define  UART2   ((uart_t *)0x50004000)


#endif // __BASE_REG_H__

