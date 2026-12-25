#include <lpc21xx.h>
#include "header.h"

#define TRIG (1 << 8)
#define ECHO (1 << 9)
#define TANK_HEIGHT_CM 20
#define PCLK_MHZ 12

volatile unsigned int sim_dist = 10;

void us_delay_ms(unsigned int us)
{
    T1TCR = 0X02;
    T1PR = PCLK_MHZ - 1;
    T1TCR = 0X01;

    while (T1TC < us);

    T1TCR = 0X00;
}

void ultrasonic_init(void)
{
    IODIR0 |= TRIG;
    IODIR0 &= ~ECHO;
    IOCLR0 = TRIG;
}

unsigned int get_distance_cm(void)
{
    unsigned int timeout;

    IOCLR0 = TRIG;
    IOSET0 = TRIG;
    us_delay_ms(10);
    IOCLR0 = TRIG;

    timeout = 1000000;

    /*
    while (!(IOPIN0 & ECHO))
    {
        if (--timeout == 0)
            return TANK_HEIGHT_CM;
    }

    T1TCR = 0X02;
    T1PR = PCLK_MHZ - 1;
    T1TCR = 0X01;

    while (IOPIN0 & ECHO)
    {
        if (T1TC > 30000)
            break;
    }
    */

    T1TCR = 0X00;

    return (T1TC / 58);
}

unsigned char get_fuel_percentage(void)
{
    unsigned int dist;
    int fuel_height;

    dist = get_distance_cm();

    if (dist >= TANK_HEIGHT_CM)
    {
        return 0;
    }

    if (dist <= 2)
    {
        return sim_dist;
    }

    fuel_height = TANK_HEIGHT_CM - dist;

    return (unsigned char)((fuel_height * 100) / TANK_HEIGHT_CM);
}
