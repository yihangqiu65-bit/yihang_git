#include "../include/gpio.h"
#include "../include/base_reg.h"
#include <stdint.h>
/*
 * 功能：GPIO初始化的函数
 * 参数：
 * 		@ GPIOx ：那个组的GPIO引脚   
 * 		@ gpioInit : GPIO初始化的结构体指针
 * 返回值：
 * 		无
 * */
void io_init(gpio_swap_matrix_t *GPIOx, io_init_t *gpioInit)
{

    int pinNum;
    io_mux_reg_t *IO_MUXx;
    for (pinNum = 0; pinNum < 40; pinNum++)
    {

        if (gpioInit->pins & (0x1 << pinNum))
        {
            io_mux_reg_t *IO_MUXx;
            io_mux_reg_t *IO_MUXx = io_mux_map[pinNum];
            if (IO_MUXx == 0)
                continue; // 无效引脚直接跳过

            //0-31引脚
            if (gpioInit->mode == MODE_GPIO_OUTPUT && pinNum < 32) 
            {
                // 输出使能
                GPIOx->ENABLE_W1TS = (1U << pinNum);
                // FUN_IE 输出使能
                IO_MUXx->FUN_IE |= (1U << 9);
            } 
            if (gpioInit->mode == MODE_GPIO_INPUT && pinNum < 32) 
            {
                // 输出禁止
                GPIOx->ENABLE_W1TC = (1U << pinNum);
                // FUN_IE 输入使能
                IO_MUXx->FUN_IE &= ~(1U << 9);
            }
            //32-39引脚
            if (gpioInit->mode == MODE_GPIO_OUTPUT && pinNum > 31) 
            {
                // 输出使能
                GPIOx->ENABLE1_W1TS = (1U << (pinNum-32));
                // FUN_IE 输出使能
                IO_MUXx->FUN_IE |= (1 << 9);
            } 
            if (gpioInit->mode == MODE_GPIO_INPUT && pinNum >31) 
            {
                // 输出禁止
                GPIOx->ENABLE1_W1TC = (1 << (pinNum-32));
                // FUN_IE 输入使能
                IO_MUXx->FUN_IE &= ~(1 << 9);
            }
            //输出类型--正常/开漏
            GPIO_PINn_REG(pinNum).PAD_DRIVER = gpioInit->type;
                
            // ==================== IO_MUX 配置 ====================
            //驱动能力
            IO_MUXx->FUN_DRV &= (~(0x3 <<  10));
            IO_MUXx->FUN_DRV |= (gpioInit->drive << 10);
        
            //上拉电阻
            IO_MUXx->FUN_WPU &= (~(0x1 << 8));
            IO_MUXx->FUN_WPU |= (gpioInit->pu << 8);
            //下拉电阻
            IO_MUXx->FUN_WPD &= (~(0x1 << 7));
            IO_MUXx->FUN_WPD |= (gpioInit->pd << 7);

            //IO_MUX 功能选择
            IO_MUXx->MCU_SEL &= (~(0X7 << 12));
            IO_MUXx->MCU_SEL |= (gpioInit->mcu_sel << 12);       
        }   
    }
}



void gpio_func_attach_in(attach_in_t *attach_in)
{
    //signum确认信号来源&地址
    volatile gpio_func_in_sel_cfg_reg_t *func_in = GPIO_FUNC_IN_SEL_CFG(attach_in->signal_num_in);
    //选择GPIO引脚
    func_in->func_gpio_num &= (~(0x3F << 0));
    func_in->func_gpio_num |= (attach_in->gpio_num_in << 0);
    //选择是否翻转
    func_in->func_invert &= (~(0x1 << 6));
    func_in->func_invert |= (attach_in->invert_in << 6);
    //路径 GPIO交换矩阵/IO_MUX
    func_in->func_sig_path &= (~(0x1 << 7));
    func_in->func_sig_path |= (attach_in->select_in << 7);
}



void gpio_func_attach_out(attach_out_t *attach_out)
{
    volatile gpio_func_out_sel_cfg_reg_t *func_out = GPIO_FUNC_OUT_SEL_CFG(attach_out->gpio_num_out);
    //选择信号源
    func_out->func_signal_num &= (~(0x1FF << 0));
    func_out->func_signal_num |= (attach_out->signal_num_out << 0);
    //翻转输出使能
    func_out->func_invert_enable &= (~(0x1 << 11));
    func_out->func_invert_enable |= (attach_out->invert_en_out << 11);
    //翻转输出
    func_out->func_invert &= (~(0x1 << 9));
    func_out->func_invert |= (attach_out->invert_out << 9);
    //输出使能信号来源
    func_out->func_source &= (~(0x1 << 10));
    func_out->func_source |= (attach_out->oen_source_out << 10);
}























