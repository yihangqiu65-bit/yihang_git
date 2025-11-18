
#ifndef __GPIO_H__
#define __GPIO_H__
#include "./base_reg.h"
#include <stdint.h>



/*gpio初始化结构体

    unsigned int pins;         //引脚号
    unsigned int mode;         //模式
	unsigned int type;         // 正常/开漏输出	
    unsigned int intr_ena;     // 中断使能
	unsigned int wakeup_ena;   // 唤醒
	unsigned int intr_type;    // 中断触发类型
*/

/*IO_MUX 初始化

	unsigned int mode;   // 模式
	unsigned int type;   // 类型
	unsigned int drive;  // 驱动能力
	unsigned int pu;   // 上拉
    unsigned int pd;    //下拉
	unsigned int original_level;    // 初始电平 	
*/


typedef struct 
{
    unsigned int pins;         // 引脚号
    unsigned int mode;         // 模式 输入/输出
    unsigned int type;         // 正常/开漏输出	
    unsigned int drive;        // 驱动能力
    unsigned int pu;           // 上拉
    unsigned int pd;           // 下拉

    unsigned int mcu_sel;      //功能选择
    unsigned int intr_ena;     // 中断使能
    unsigned int intr_type;    // 中断触发类型


}io_init_t;


// IO_MUX寄存器位域结构体
typedef struct {
    volatile uint32_t MCU_OE      : 1;  // [0]  睡眠模式输出使能
    volatile uint32_t SLP_SEL     : 1;  // [1]    睡眠模式选择（1=使能）
    volatile uint32_t MCU_WPD     : 1;  // [2]    睡眠模式下拉使能
    volatile uint32_t MCU_WPU     : 1;  // [3]    睡眠模式上拉使能
    volatile uint32_t MCU_IE      : 1;  // [4]    睡眠模式输入使能
    volatile uint32_t MCU_DRV     : 2;  // [6:5]  睡眠模式驱动强度（0~3）
    volatile uint32_t FUN_WPD     : 1;  // [7]    正常模式下拉使能
    volatile uint32_t FUN_WPU     : 1;  // [8]    正常模式上拉使能
    volatile uint32_t FUN_IE      : 1;  // [9]   正常模式输入使能
    volatile uint32_t FUN_DRV     : 2;  // [11:10]正常模式驱动强度（0~3）
    volatile uint32_t MCU_SEL     : 3;  // [14:12]功能选择（0~7）
    volatile uint32_t reserved    : 16; // [31:16]保留位
} io_mux_reg_t;

// GPIO寄存器位域结构体
typedef struct {
    volatile uint32_t reserved0      : 2;  // [1:0] 保留位
    volatile uint32_t PAD_DRIVER     : 1;  // [2]    GPIO_PINn_PAD_DRIVER（0=正常输出，1=开漏输出）
    volatile uint32_t reserved1      : 4;  // [6:3] 保留位
    volatile uint32_t INT_TYPE       : 3;  // [9:7]  GPIO_PINn_INT_TYPE（0=禁用，1=上升沿，2=下降沿，3=任意沿，4=低电平，5=高电平）
    volatile uint32_t WAKEUP_ENABLE  : 1;  // [10]   GPIO_PINn_WAKEUP_ENABLE（0=禁用，1=使能）
    volatile uint32_t reserved2      : 2;  // [12:11]保留位
    volatile uint32_t INT_ENA        : 4;  // [16:13]GPIO_PINn_INT_ENA（bit0=APP CPU中断，bit1=APP非屏蔽中断，bit2=PRO CPU中断，bit3=PRO非屏蔽中断）
    volatile uint32_t reserved3      : 15; // [31:17]保留位
} gpio_pin_reg_t;

//func_in
typedef struct
{
    volatile uint32_t func_gpio_num    : 6;  // [5:0] 选择的 GPIO 输入源编号
    volatile uint32_t func_invert      : 1;  // [6] 输入信号翻转选择
    volatile uint32_t func_sig_path    : 1;  // [7] 输入路径选择（0=IO_MUX, 1=GPIO Matrix）
    volatile uint32_t reserved         : 24; // [31:8]
} gpio_func_in_sel_cfg_reg_t;


//func_out
typedef struct
{
    volatile uint32_t func_signal_num      : 9;  // [8:0]  外设输出信号选择
    volatile uint32_t func_invert          : 1;  // [9]    输出反转选择
    volatile uint32_t func_source          : 1;  // [10]   输出使能来源（0=外设，1=GPIO_ENABLE）
    volatile uint32_t func_invert_enable   : 1;  // [11]   输出使能翻转
    volatile uint32_t reserved             : 20; // [31:12]
} gpio_func_out_sel_cfg_reg_t;






// GPIO交换矩阵寄存器结构体封装（按地址偏移顺序排列，基地址0x3FF44000）
typedef struct {
    volatile unsigned int res0;          // 0x0000 保留（未定义寄存器）
    volatile unsigned int OUT;           // 0x0004 输出电平寄存器（GPIO0-31，读/写）
    volatile unsigned int OUT_W1TS;      // 0x0008 输出置位寄存器（GPIO0-31，只写1生效）
    volatile unsigned int OUT_W1TC;      // 0x000C 输出清零寄存器（GPIO0-31，只写1生效）
    volatile unsigned int OUT1;          // 0x0010 输出电平寄存器（GPIO32-39，读/写）
    volatile unsigned int OUT1_W1TS;     // 0x0014 输出置位寄存器（GPIO32-39，只写1生效）
    volatile unsigned int OUT1_W1TC;     // 0x0018 输出清零寄存器（GPIO32-39，只写1生效）
    volatile unsigned int res1;          // 0x001C 保留（未定义寄存器）
    volatile unsigned int ENABLE;        // 0x0020 输出使能寄存器（GPIO0-31，读/写）
    volatile unsigned int ENABLE_W1TS;   // *0x0024 输出使能置位寄存器（GPIO0-31，只写1生效）
    volatile unsigned int ENABLE_W1TC;   // *0x0028 输出使能清零寄存器（GPIO0-31，只写1生效）
    volatile unsigned int ENABLE1;       // 0x002C 输出使能寄存器（GPIO32-39，读/写）
    volatile unsigned int ENABLE1_W1TS;  // *0x0030 输出使能置位寄存器（GPIO32-39，只写1生效）
    volatile unsigned int ENABLE1_W1TC;  // *0x0034 输出使能清零寄存器（GPIO32-39，只写1生效）
    volatile unsigned int res2;          // 0x0038 保留（未定义寄存器）
    volatile unsigned int IN;            // 0x003C 输入电平寄存器（GPIO0-31，只读）
    volatile unsigned int IN1;           // 0x0040 输入电平寄存器（GPIO32-39，只读）
} gpio_swap_matrix_t;






//
typedef struct
{
    unsigned int gpio_num_in;   //引脚号
    unsigned int signal_num_in; //信号编号
    unsigned int select_in;     //选择通道 0/1，1_gpio_matrix，0_io_mux
    unsigned int invert_in;     //是否反转 0/1，1翻转
}attach_in_t;

//
typedef struct
{
    unsigned int gpio_num_out;  //引脚号
    unsigned int signal_num_out; //信号编号
    unsigned int invert_en_out;      //1_enable, 0 
    unsigned int invert_out;     //1_invert, 0
    unsigned int oen_source_out;    //输出使能来源 1_gpio, 0_外设
}attach_out_t;




// GPIO引脚定义 (0-39)
#define GPIO_PIN_0      (1 << 0)
#define GPIO_PIN_1      (1 << 1)
#define GPIO_PIN_2      (1 << 2)
#define GPIO_PIN_3      (1 << 3)
#define GPIO_PIN_4      (1 << 4)
#define GPIO_PIN_5      (1 << 5)
#define GPIO_PIN_6      (1 << 6)
#define GPIO_PIN_7      (1 << 7)
#define GPIO_PIN_8      (1 << 8)
#define GPIO_PIN_9      (1 << 9)
#define GPIO_PIN_10     (1 << 10)
#define GPIO_PIN_11     (1 << 11)
#define GPIO_PIN_12     (1 << 12)
#define GPIO_PIN_13     (1 << 13)
#define GPIO_PIN_14     (1 << 14)
#define GPIO_PIN_15     (1 << 15)
#define GPIO_PIN_16     (1 << 16)
#define GPIO_PIN_17     (1 << 17)
#define GPIO_PIN_18     (1 << 18)
#define GPIO_PIN_19     (1 << 19)
#define GPIO_PIN_21     (1 << 21)
#define GPIO_PIN_22     (1 << 22)
#define GPIO_PIN_23     (1 << 23)
#define GPIO_PIN_25     (1 << 25)
#define GPIO_PIN_26     (1 << 26)
#define GPIO_PIN_27     (1 << 27)
#define GPIO_PIN_32     (1ULL << 32)
#define GPIO_PIN_33     (1ULL << 33)
#define GPIO_PIN_34     (1ULL << 34)
#define GPIO_PIN_35     (1ULL << 35)
#define GPIO_PIN_36     (1ULL << 36)
#define GPIO_PIN_37     (1ULL << 37)
#define GPIO_PIN_38     (1ULL << 38)
#define GPIO_PIN_39     (1ULL << 39)


//RTC_GPIO（低功耗）映射-----------------------------------//
typedef enum {
    RTC_GPIO0 = 36,   // SENSOR_VP, ADC_H/ADC1_CH0, RTC_GPIO0
    RTC_GPIO1 = 37,   // SENSOR_CAPP, ADC_H/ADC1_CH1, RTC_GPIO1
    RTC_GPIO2 = 38,   // SENSOR_CAPN, ADC_H/ADC1_CH2, RTC_GPIO2
    RTC_GPIO3 = 39,   // SENSOR_VN, ADC_H/ADC1_CH3, RTC_GPIO3
    RTC_GPIO4 = 34,   // VDET_1, ADC1_CH6, RTC_GPIO4
    RTC_GPIO5 = 35,   // VDET_2, ADC1_CH7, RTC_GPIO5
    RTC_GPIO6 = 25,   // GPIO25, DAC_1/ADC2_CH8, RTC_GPIO6
    RTC_GPIO7 = 26,   // GPIO26, DAC_2/ADC2_CH9, RTC_GPIO7
    RTC_GPIO8 = 33,   // 32K_XN, XTAL_32K_N/ADC1_CH5/TOUCH8, RTC_GPIO8
    RTC_GPIO9 = 32,   // 32K_XP, XTAL_32K_P/ADC1_CH4/TOUCH9, RTC_GPIO9
    RTC_GPIO10 = 4,   // GPIO4, ADC2_CH0/TOUCH0, RTC_GPIO10, I2C_SCL*
    RTC_GPIO11 = 0,   // GPIO0, ADC2_CH1/TOUCH1, RTC_GPIO11, I2C_SDA*
    RTC_GPIO12 = 2,   // GPIO2, ADC2_CH2/TOUCH2, RTC_GPIO12, I2C_SCL*
    RTC_GPIO13 = 15,  // MTDO, ADC2_CH3/TOUCH3, RTC_GPIO13, I2C_SDA*
    RTC_GPIO14 = 13,  // MTCK, ADC2_CH4/TOUCH4, RTC_GPIO14
    RTC_GPIO15 = 12,  // MTDI, ADC2_CH5/TOUCH5, RTC_GPIO15
    RTC_GPIO16 = 14,  // MTMS, ADC2_CH6/TOUCH6, RTC_GPIO16
    RTC_GPIO17 = 27,  // GPIO27, ADC2_CH7/TOUCH7, RTC_GPIO17
} rtc_gpio_num_t;

//----------------GPIO 模式-----------------------//

//引脚模式
#define MODE_GPIO_INPUT      0  //输入模式
#define MODE_GPIO_OUTPUT     1  //输出模式



//引脚类型
#define GPIO_PUSH_PULL  0  //推挽
#define GPIO_OPEN_DRIAN 1  //开漏

//驱动强度
#define GPIO_DRIVE_5MA   0  //  5mA
#define GPIO_DRIVE_10MA  1  // 10mA
#define GPIO_DRIVE_20MA  2  // 20mA
#define GPIO_DRIVE_40MA  3  // 40mA

//上下拉电阻
#define GPIO_DIABLE_PU   0  // 禁止上拉
#define GPIO_ENABLE_PU   1  // 使能上拉
#define GPIO_DIABLE_PD   0  // 禁止下拉
#define GPIO_ENABLE_PD   1  // 使能下拉

//muc_sel 功能选择0-5
#define GPIO_FUNC_0   0  // 禁止上拉
#define GPIO_FUNC_1   1  // 使能上拉
#define GPIO_FUNC_2   2  // 禁止下拉
#define GPIO_FUNC_3   3  // 使能下拉
#define GPIO_FUNC_4   4  // 禁止下拉
#define GPIO_FUNC_5   5  // 使能下拉


//中断类型
#define GPIO_INTR_UP       1 //上升沿触发
#define GPIO_INTR_DOWN     2 //下降沿触发
#define GPIO_INTR_UPDOWN   3 //任意沿触发
#define GPIO_INTR_HIGH     4 //高电平触发
#define GPIO_INTR_LOW      5 //低电平触发


//GPIO功能域/数字/RTC低功耗
#define GPIO_DOMAIN_DIGITAL  0 // 数字域 GPIO
#define GPIO_DOMAIN_RTC      1 // RTC 域 GPIO (低功耗)  

//GPIO 外设信号绑定配置 
// 信号输入选择方式
#define select_in_0   0  // 通过 IO_MUX
#define select_in_1   1  // 通过 GPIO_Matrix

// 输入信号翻转
#define invert_in_0   0  // 不翻转
#define invert_in_1   1  // 翻转

// 输出信号翻转使能
#define invert_disable_out_0  0  // 不使能翻转
#define invert_enable_out_1   1  // 使能翻转

// 输出信号翻转
#define invert_out_0          0  // 不翻转
#define invert_out_1          1  // 翻转

// 输出使能来源
#define source_out_0        0  // 来源外设
#define source_out_1              1  // 来源 GPIO_ENABLE_REG




// ==================== 引脚电平状态 ====================
typedef enum {
    GPIO_PIN_RESET = 0,
    GPIO_PIN_SET = 1,
} gpio_pin_state_t;





//************************************************引脚配置控制*******************************************
//数字GPIO 控制
//控制内容：中断使能，唤醒，中断触发方式，输出方式(普通，开漏)
#define GPIO_PINn_REG(n)        (*(gpio_pin_reg_t*)(GPIO_BASE_ADDR + 0x0088 + (n) * 4))

// 每个寄存器间隔 4 字节
#define GPIO_FUNC_IN_SEL_CFG_REG(y)   (GPIO_FUNC_IN_SEL_CFG_BASE  + ((y) * 4))
#define GPIO_FUNC_OUT_SEL_CFG_REG(n)  (GPIO_FUNC_OUT_SEL_CFG_BASE + ((n) * 4))

//API函数


//IO配置函数
void io_init(gpio_swap_matrix_t *GPIOx, io_init_t *gpioInit);
// void rtc_io_init(gpio_swap_matrix_t *GPIOx, rtc_io_init_t *rtc_gpioInit);


//GPIO_引脚功能绑定
void gpio_func_attach_in(attach_in_t *attach_in);
void gpio_func_attach_out(attach_out_t *attach_out);


#endif