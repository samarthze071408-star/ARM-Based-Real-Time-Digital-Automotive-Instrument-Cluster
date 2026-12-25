#include <lpc21xx.h>
#include "header.h"

volatile unsigned int tx_flag1 = 0, tx_flag2 = 0, tx_flag3 = 0;
volatile unsigned int status = 0;

void EINT1_ISR(void) __irq
{
    tx_flag1 ^= 1;

    if (tx_flag1)
        IOCLR0 = 1 << 17;
    else
        IOSET0 = 1 << 17;

    EXTINT = (1 << 1);
    VICVectAddr = 0;
}

void EINT2_ISR(void) __irq
{
    tx_flag2 ^= 1;

    if (tx_flag2)
        IOCLR0 = 1 << 18;
    else
        IOSET0 = 1 << 18;

    EXTINT = (1 << 2);
    VICVectAddr = 0;
}

void EINT0_ISR(void) __irq
{
    tx_flag3 ^= 1;

    if (tx_flag3)
        IOCLR0 = 1 << 19;
    else
        IOSET0 = 1 << 19;

    EXTINT = (1 << 0);
    VICVectAddr = 0;
}

void enit0_init(void)
{
    PINSEL0 &= ~((3u << 28) | (3u << 30));
    PINSEL0 |= ((2u << 28) | (2u << 30));

    PINSEL1 &= ~(3u << 0);
    PINSEL1 |= (1 << 0);

    // PINSEL0 = 0XA0000000;
    // PINSEL1 = 0X1;
    // EXTMODE = (1 << 1) | (1 << 2) | (1 << 0);

    EXTMODE = 0x07;
    EXTPOLAR = 0X00;
    EXTINT = 0X07;
}

void config_vic_eint(void)
{
    VICIntSelect = 0;

    VICVectAddr0 = (unsigned int)EINT0_ISR;
    VICVectCntl0 = (1 << 5) | 14;

    VICVectAddr1 = (unsigned int)EINT1_ISR;
    VICVectCntl1 = (1 << 5) | 15;

    VICVectAddr2 = (unsigned int)EINT2_ISR;
    VICVectCntl2 = (1 << 5) | 16;

    VICIntEnable = (1 << 14) | (1 << 15) | (1 << 16);
}
