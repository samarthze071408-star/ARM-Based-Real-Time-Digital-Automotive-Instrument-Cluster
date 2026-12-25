#include <lpc21xx.h>

void adc_init()
{
    PINSEL1 = 0X15440001;
    ADCR = 0X0200400;
}

#define DONE ((ADDR >> 31) & 1)

unsigned int adc_read(unsigned int ch_num)
{
    unsigned int result = 0;

    ADCR &= ~0XFFFFFF00;
    ADCR |= (1 << ch_num);
    ADCR |= (1 << 24);

    while (DONE == 0);

    ADCR ^= (1 << 24);
    ADCR ^= (1 << ch_num);

    result = (ADDR >> 6) & 0X3FF;

    return result;
}
