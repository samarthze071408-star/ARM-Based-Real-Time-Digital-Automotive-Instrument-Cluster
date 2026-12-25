#include <lpc21xx.h>
#include "header.h"
#include <stdio.h>

extern volatile unsigned int tx_flag1;
extern volatile unsigned int tx_flag2;
extern volatile unsigned int tx_flag3;

CAN1 v1;

u32 adc_value, speed, i;
float temp, vout, avg1;

u32 my_adc_read(u32 ch)
{
    u32 r;

    ADCR = 0X00200400 | (1 << ch) | (1 << 24);
    while (((r = ADDR) & 0X80000000) == 0);
    ADCR = 0X00200400;

    return (r >> 6) & 0x3ff;
}

unsigned char fuel;

main()
{
    IODIR0 = 1 << 17 | 1 << 18 | 1 << 19;
    IOSET0 = 1 << 17 | 1 << 18 | 1 << 19;

    v1.id = 0x100;
    v1.rtr = 0;
    v1.dlc = 8;
    v1.ff = 0;
    v1.byteA = 0;
    v1.byteB = 0;

    can1_init();
    adc_init();
    enit0_init();
    config_vic_eint();
    uart0_init(9600);

    PINSEL1 = 0X15440001;

    ultrasonic_init();

    while (1)
    {
        uart0_tx_string("\r\nhello");

        avg1 = 0;

        for (i = 0; i < 30; i++)
        {
            adc_value = my_adc_read(0);
            avg1 += (adc_value * 330.0) / 1023.0;
        }

        temp = avg1 / 30;
        speed = (my_adc_read(1) * 100) / 1023;
        fuel = 0x0; // (my_adc_read(2) * 100) / 1023;

        // speed
        // adc_val1 = adc_read(1);
        // speed = (adc_val1 * 100) / 1023.0;

        fuel = get_fuel_percentage();

        v1.byteA = (((unsigned int)temp) & 0xff)
                   | ((speed & 0xff) << 8)
                   | ((fuel & 0xff) << 16);

        v1.byteB = (tx_flag1 & 0xff)
                   | ((tx_flag2 & 0xff) << 8)
                   | ((tx_flag3 & 0xff) << 16);

        // delay_ms(100);
        can1_tx(v1);

        // uart0_tx_string("temp:");
        // uart0_tx_integer(temp);

        // uart0_tx_string("\r\nspeed:");
        // uart0_tx_integer(speed);

        // uart0_tx_string("\r\nfuel:");
        // uart0_tx_integer(fuel);

        // uart0_tx_string("\r\nflag1:");
        // uart0_tx_integer(tx_flag1);

        // uart0_tx_string("\r\nflag2:");
        // uart0_tx_integer(tx_flag2);

        // uart0_tx_string("\r\nflag3:");
        // uart0_tx_integer(tx_flag3);

        if (tx_flag1 == 1)
        {
            IOCLR0 = 1 << 17;
        }
        else
        {
            IOSET0 = 1 << 17;
        }

        if (tx_flag2 == 1)
        {
            IOCLR0 = 1 << 18;
        }
        else
        {
            IOSET0 = 1 << 18;
        }

        if (tx_flag3 == 1)
        {
            IOCLR0 = 1 << 19;
        }
        else
        {
            IOSET0 = 1 << 19;
        }

        delay_ms(100);
    }
}
