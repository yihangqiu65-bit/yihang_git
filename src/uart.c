#include "../include/gpio.h"
#include "../include/base_reg.h"
#include "../include/uart.h"


void uart2_gpio_init(void)
{
    //gpio_rx
    io_init_t gpioInit;

    gpioInit.pins = GPIO_PIN_17;
    gpioInit.mode = MODE_GPIO_OUTPUT;  //输出模式
    gpioInit.pu = GPIO_DIABLE_PU;
    gpioInit.pd = GPIO_DIABLE_PD;
    gpioInit.type = GPIO_PUSH_PULL;
    gpioInit.drive = GPIO_DRIVE_5MA;
    gpioInit.mcu_sel = GPIO_FUNC_4;
    io_init(GPIO_SWAP_MATRIX,&gpioInit);

    //gpio_tx
    //gpio_rx
    io_init_t gpioInit2;

    gpioInit.pins = GPIO_PIN_14;
    gpioInit.mode = MODE_GPIO_OUTPUT;  //输出模式
    gpioInit.pu = GPIO_DIABLE_PU;
    gpioInit.pd = GPIO_DIABLE_PD;
    gpioInit.type = GPIO_PUSH_PULL;
    gpioInit.drive = GPIO_DRIVE_5MA;
    gpioInit.mcu_sel = GPIO_FUNC_4;
    io_init(GPIO_SWAP_MATRIX,&gpioInit2);
}

//GPIO_引脚功能绑定
void gpio_func_attach_in(attach_in_t *attach_in)
{
    attach_in_t uart2rx;
    uart2rx.gpio_num_in = GPIO_PIN_4;
    uart2rx.signal_num_in = 198;
    uart2rx.select_in = select_in_1;
    uart2rx.invert_in = invert_in_0;
}

void gpio_func_attach_out(attach_out_t *attach_out)
{
    attach_out_t uart2tx;
    uart2tx.gpio_num_out = GPIO_PIN_17;
    uart2tx.signal_num_out = 198;
    uart2tx.invert_en_out = invert_disable_out_0;
    uart2tx.invert_out = invert_out_0;
    uart2tx.oen_source_out = source_out_0;
}



void uart2_init(uart_t *uartX, uart_init_t *uartInit)
{
    uart_init_t uartInit;
    uartX->CLKDIV &= (~(0xFFFFFF << 0));  //整数小数位清零
    //整数
    uartX->CLKDIV |= ((uint32_t)80000000/(uartInit->baudRate*16)&(0xFFFFF) << 0); // 115200 = 80mhz/(clkdiv*16) 
    //小数
    uartX->CLKDIV |= (()80000000/(uartInit->baudRate*16) << 20); // 115200 = 80mhz/(clkdiv*16) 






}














