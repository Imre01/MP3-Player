#ifndef DELAY_H
#define DELAY_H

#include <xc.h>

static void delay_ms(unsigned long x)
{
    unsigned long i;
    unsigned long j;
    for(i=0u;i<x;i++)
    {
        for(j=0u;j<10000u;j++)
        {
            asm volatile("nop");
        }
    }
}

static void Delay_ms(int x)
{
    delay_ms((unsigned long)x);
}

static void delay_us(unsigned long x)
{
    unsigned long i;
    for(i=0u;i<x;i++)
    {
        asm volatile("nop");
        asm volatile("nop");
        asm volatile("nop");
        asm volatile("nop");
    }
}

static void Delay_us(int x)
{
    delay_us((unsigned long)x);
}

#endif
