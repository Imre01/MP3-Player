#ifndef ADC_TOUCH_H
#define ADC_TOUCH_H

#include <xc.h>
#include "DELAY.h"

#define TOUCH_ADC_CH_X   33u /* RD15 / AN33 = Y+ sense */
#define TOUCH_ADC_CH_Y   32u /* RD14 / AN32 = X+ sense */

static void touch_delay_us_local(unsigned int x)
{
    volatile unsigned int i;
    for(i=0u; i<(x * 32u); i++)
    {
        asm volatile("nop");
    }
}

static void touch_release_bus(void)
{
    /* All touch drive pins high-Z when idle */
    TRISEbits.TRISE4 = 1;  /* X+ drive */
    TRISEbits.TRISE8 = 1;  /* Y- drive */
    TRISEbits.TRISE9 = 1;  /* X- drive */
    TRISGbits.TRISG15 = 1; /* Y+ drive */

    LATEbits.LATE4 = 0;
    LATEbits.LATE8 = 0;
    LATEbits.LATE9 = 0;
    LATGbits.LATG15 = 0;
}

static void init_ADC(void)
{
    ADCCON1 = 0;
    ADCCON2 = 0;
    ADCCON3 = 0;
    ADCANCON = 0;
    ADCTRGSNS = 0;

    ADCIMCON1 = 0;
    ADCIMCON2 = 0;
    ADCIMCON3 = 0;
    ADCGIRQEN1 = 0;
    ADCGIRQEN2 = 0;
    ADCEIEN1 = 0;
    ADCEIEN2 = 0;
    ADCCMPCON1 = 0;
    ADCCMPCON2 = 0;
    ADCCMPCON3 = 0;
    ADCFLTR1 = 0;
    ADCFLTR2 = 0;
    ADCFLTR3 = 0;

    ADCCON1bits.FRACT = 0;
    ADCCON1bits.SELRES = 3;   /* 12-bit */
    ADCCON1bits.STRGSRC = 1;  /* software */

    ADCCON2bits.SAMC = 8;
    ADCCON2bits.ADCDIV = 1;

    ADCCON3bits.ADCSEL = 0;
    ADCCON3bits.CONCLKDIV = 1;
    ADCCON3bits.VREFSEL = 0;

    /* Keep timing on the generic ADC time registers for XC32 compatibility. */
    ADC0TIMEbits.ADCDIV = 1;
    ADC1TIMEbits.ADCDIV = 1;
    ADC2TIMEbits.ADCDIV = 1;
    ADC3TIMEbits.ADCDIV = 1;
    ADC4TIMEbits.ADCDIV = 1;

    ADC0TIMEbits.SAMC = 8;
    ADC1TIMEbits.SAMC = 8;
    ADC2TIMEbits.SAMC = 8;
    ADC3TIMEbits.SAMC = 8;
    ADC4TIMEbits.SAMC = 8;

    ADC0TIMEbits.SELRES = 3;
    ADC1TIMEbits.SELRES = 3;
    ADC2TIMEbits.SELRES = 3;
    ADC3TIMEbits.SELRES = 3;
    ADC4TIMEbits.SELRES = 3;

    ADCTRGMODE = 0;
    ADCCSS1 = 0;
    ADCCSS2 = 0;
    ADCANCONbits.WKUPCLKCNT = 7;

    /* RD14 = AN32, RD15 = AN33 */
    ANSELDSET = 0x0000C000u;
    TRISDbits.TRISD14 = 1;
    TRISDbits.TRISD15 = 1;

    touch_release_bus();

    ADCCON1bits.ON = 1;
    while(!ADCCON2bits.BGVRRDY) {}
    while(ADCCON2bits.REFFLT) {}

    ADCANCONbits.ANEN7 = 1;
    while(!ADCANCONbits.WKRDY7) {}

    ADCCON3bits.DIGEN7 = 1;
}

static unsigned int readADC(unsigned int achannel)
{
    ADCCON3bits.ADINSEL = achannel;
    ADCCON3bits.RQCNVRT = 1;
    if(achannel < 32u)
    {
        while((ADCDSTAT1 & (1u << achannel)) == 0u) {}
    }
    else
    {
        while((ADCDSTAT2 & (1u << (achannel - 32u))) == 0u) {}
    }
    return (unsigned int)(*(&ADCDATA0 + achannel));
}

static unsigned int touch_read_x_raw_once(void)
{
    /* User wiring:
       X+ -> RE4, RD14(AN) ; X- -> RE9 ; Y+ -> RG15, RD15(AN) ; Y- -> RE8
       Read X: drive X+ high / X- low, read Y+ on RD15(AN33)
    */
    touch_release_bus();
    TRISEbits.TRISE4 = 0;
    LATEbits.LATE4 = 1;
    TRISEbits.TRISE9 = 0;
    LATEbits.LATE9 = 0;
    touch_delay_us_local(100u);
    return readADC(TOUCH_ADC_CH_X);
}

static unsigned int touch_read_y_raw_once(void)
{
    /* Read Y: drive Y+ high / Y- low, read X+ on RD14(AN32) */
    touch_release_bus();
    TRISGbits.TRISG15 = 0;
    LATGbits.LATG15 = 1;
    TRISEbits.TRISE8 = 0;
    LATEbits.LATE8 = 0;
    touch_delay_us_local(100u);
    return readADC(TOUCH_ADC_CH_Y);
}

static unsigned char touch_read_raw_pair(unsigned int *raw_x,unsigned int *raw_y)
{
    unsigned int xs[5];
    unsigned int ys[5];
    unsigned int i;
    unsigned int minx, maxx, miny, maxy;
    unsigned long sumx, sumy;

    for(i=0u; i<5u; i++)
    {
        xs[i] = touch_read_x_raw_once();
        ys[i] = touch_read_y_raw_once();
    }
    touch_release_bus();

    minx = maxx = xs[0];
    miny = maxy = ys[0];
    sumx = 0ul;
    sumy = 0ul;

    for(i=0u; i<5u; i++)
    {
        if(xs[i] < minx) minx = xs[i];
        if(xs[i] > maxx) maxx = xs[i];
        if(ys[i] < miny) miny = ys[i];
        if(ys[i] > maxy) maxy = ys[i];
        sumx += xs[i];
        sumy += ys[i];
    }

    /* No-touch/floating rejection: reject unstable or rail-hugging samples */
    if((maxx - minx) > 220u) return 0u;
    if((maxy - miny) > 220u) return 0u;
    if((minx < 20u) || (maxx > 4090u)) return 0u;
    if((miny < 20u) || (maxy > 4090u)) return 0u;

    *raw_x = (unsigned int)(sumx / 5ul);
    *raw_y = (unsigned int)(sumy / 5ul);
    return 1u;
}

/* Legacy wrappers kept for compatibility/debug */
static int read_x(void)
{
    unsigned int rx, ry;
    if(touch_read_raw_pair(&rx, &ry) == 0u) return 0;
    (void)ry;
    return (int)rx;
}

static int read_y(void)
{
    unsigned int rx, ry;
    if(touch_read_raw_pair(&rx, &ry) == 0u) return 0;
    (void)rx;
    return (int)ry;
}

#endif
