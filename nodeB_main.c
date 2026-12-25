#include <lpc21xx.h>
#include "header.h"

// #define SW1 ((IOPIN0 >> 17) & 1)
// #define SW2 ((IOPIN0 >> 18) & 1)
// #define SW3 ((IOPIN0 >> 19) & 1)

// CAN1 r1;

unsigned int temp, speed, fuel;
volatile int flag1, flag2, flag3;
float avg1;

// #define HL  ((IOPIN0 >> 14) & 1)
// #define IND ((IOPIN0 >> 15) & 1)
// #define CNE ((IOPIN0 >> 16) & 1)

int main()
{
    CAN1 r1;

    can1_init();
    uart0_init(9600);
    uart0_tx_string("start\r\n");

    IODIR0 |= (1 << 14) | (1 << 15) | (1 << 16);
    IOSET0 = (1 << 14) | (1 << 15) | (1 << 16);

    // config_vic_eint();

    while (1)
    {
        can1_rx(&r1);

        // if (1)
        if (r1.id == 0x100 && r1.rtr == 0)
        {
            temp = r1.byteA & 0xff;
            speed = (r1.byteA >> 8) & 0xff;
            // fuel = (r1.byteB >> 8) & 0xff;

            flag1 = r1.byteB & 0xff;
            flag2 = (r1.byteB >> 8) & 0xff;
            flag3 = (r1.byteB >> 16) & 0xff;

            uart0_tx_string("temperature:");
            uart0_tx_integer(temp);
            uart0_tx_string("c\r\n");

            uart0_tx_string("speed:");
            uart0_tx_integer(speed);
            uart0_tx_string("kmph\r\n");

            uart0_tx_string("fuel:");
            uart0_tx_integer(fuel);
            uart0_tx_string("%\r\n");

            if (flag1 == 1)
            {
                IOCLR0 = 1 << 14;
                uart0_tx_string("HEADLIGHT ON\r\n");
            }
            else
            {
                IOSET0 = 1 << 14;
                uart0_tx_string("HEADLIGHT off\r\n");
            }

            if (flag2 == 1)
            {
                IOCLR0 = 1 << 15;
                uart0_tx_string("indicator ON\r\n");
            }
            else
            {
                IOSET0 = 1 << 15;
                uart0_tx_string("indicator off\r\n");
            }

            if (flag3 == 1)
            {
                IOCLR0 = 1 << 16;
                uart0_tx_string("central lockON\r\n");
            }
            else
            {
                IOSET0 = 1 << 16;
                uart0_tx_string("central lock OFF\r\n");
            }
        }
    }
}
/*
if (r1.id == 0x123)
{
    if (r1.byteA == 1)
    {
        IOSET0 = 1 << 14;
        uart0_tx_string("headlight on\r\n");
    }
    else if (r1.byteA == 0)
    {
        IOCLR0 = 1 << 14;
        uart0_tx_string("headlight off\r\n");
    }
    else if (r1.byteA == 2)
    {
        IOSET0 = 1 << 15;
        uart0_tx_string("INDICATOR ON\r\n");
    }
    else if (r1.byteA == 3)
    {
        IOSET0 = 1 << 16;
        uart0_tx_string("centrol lock ON\r\n");
    }
*/
