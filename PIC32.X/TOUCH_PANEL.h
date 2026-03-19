#ifndef TOUCH_PANEL_RTP_H
#define TOUCH_PANEL_RTP_H

#include <xc.h>
#include "DELAY.h"

#define TOUCH_SCREEN_W 240u
#define TOUCH_SCREEN_H 320u

/* Original touch wiring from your ILI9341 project */
#define TOUCH_XP_TRIS     TRISEbits.TRISE4
#define TOUCH_XP_LAT      LATEbits.LATE4
#define TOUCH_XM_TRIS     TRISEbits.TRISE8
#define TOUCH_XM_LAT      LATEbits.LATE8
#define TOUCH_YP_TRIS     TRISGbits.TRISG15
#define TOUCH_YP_LAT      LATGbits.LATG15
#define TOUCH_YM_TRIS     TRISEbits.TRISE9
#define TOUCH_YM_LAT      LATEbits.LATE9

#define TOUCH_X_ADC_TRIS  TRISDbits.TRISD15
#define TOUCH_Y_ADC_TRIS  TRISDbits.TRISD14

/* Keep these as simple switches in case your panel is mounted differently. */
#define TOUCH_SWAP_XY     0u
#define TOUCH_INVERT_X    0u
#define TOUCH_INVERT_Y    0u

static void Touch_ADC_Init(void)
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
    ADCCON1bits.SELRES = 2;
    ADCCON1bits.STRGSRC = 1;

    ADCCON2bits.SAMC = 1;
    ADCCON2bits.ADCDIV = 1;

    ADCCON3bits.ADCSEL = 0;
    ADCCON3bits.CONCLKDIV = 1;
    ADCCON3bits.VREFSEL = 0;

    ADC0TIMEbits.ADCDIV = 1;
    ADC1TIMEbits.ADCDIV = 1;
    ADC2TIMEbits.ADCDIV = 1;
    ADC3TIMEbits.ADCDIV = 1;
    ADC4TIMEbits.ADCDIV = 1;

    ADC0TIMEbits.SAMC = 1;
    ADC1TIMEbits.SAMC = 1;
    ADC2TIMEbits.SAMC = 1;
    ADC3TIMEbits.SAMC = 1;
    ADC4TIMEbits.SAMC = 1;

    ADC0TIMEbits.SELRES = 2;
    ADC1TIMEbits.SELRES = 2;
    ADC2TIMEbits.SELRES = 2;
    ADC3TIMEbits.SELRES = 2;
    ADC4TIMEbits.SELRES = 2;

    ADCFLTR1bits.DFMODE = 1;
    ADCFLTR1bits.OVRSAM = 5;
    ADCFLTR1bits.AFGIEN = 1;
    ADCFLTR1bits.AFEN = 1;

    ADCTRGMODE = 0;
    ADCCSS1 = 0;
    ADCCSS2 = 0;
    ADCANCONbits.WKUPCLKCNT = 7;
    ADCTRGSNS = 0;

    ADCTRG1bits.TRGSRC0 = 1;
    ADCTRG1bits.TRGSRC1 = 1;
    ADCTRG1bits.TRGSRC2 = 1;
    ADCTRG1bits.TRGSRC3 = 1;
    ADCTRG2bits.TRGSRC4 = 1;
    ADCTRG2bits.TRGSRC5 = 1;
    ADCTRG2bits.TRGSRC6 = 1;
    ADCTRG2bits.TRGSRC7 = 1;
    ADCTRG3bits.TRGSRC8 = 1;
    ADCTRG3bits.TRGSRC9 = 1;
    ADCTRG3bits.TRGSRC10 = 1;
    ADCTRG3bits.TRGSRC11 = 1;

    ANSELDSET = 0x0000C000u;

    ADCCON1bits.ON = 1;

    while(!ADCCON2bits.BGVRRDY) { }
    while(ADCCON2bits.REFFLT) { }

    ADCANCONbits.ANEN0 = 1;
    ADCANCONbits.ANEN1 = 1;
    ADCANCONbits.ANEN2 = 1;
    ADCANCONbits.ANEN3 = 1;
    ADCANCONbits.ANEN4 = 1;
    ADCANCONbits.ANEN7 = 1;

    while(!ADCANCONbits.WKRDY0) { }
    while(!ADCANCONbits.WKRDY1) { }

    ADCCON3bits.DIGEN0 = 1;
    ADCCON3bits.DIGEN1 = 1;
    ADCCON3bits.DIGEN2 = 1;
    ADCCON3bits.DIGEN3 = 1;
    ADCCON3bits.DIGEN4 = 1;
    ADCCON3bits.DIGEN7 = 1;

    TOUCH_XP_TRIS = 1;
    TOUCH_XM_TRIS = 1;
    TOUCH_YP_TRIS = 1;
    TOUCH_YM_TRIS = 1;
    TOUCH_X_ADC_TRIS = 1;
    TOUCH_Y_ADC_TRIS = 1;
}

static unsigned int Touch_ADC_Read(unsigned int achannel)
{
    ADCCON3bits.ADINSEL = achannel;
    ADCFLTR1bits.CHNLID = achannel;
    ADCCON3bits.GSWTRG = 1;
    ADCCON3bits.RQCNVRT = 1;

    if(achannel < 32u)
    {
        while(((ADCDSTAT1 >> achannel) & 1u) == 0u) { }
    }
    else
    {
        while(((ADCDSTAT2 >> (achannel - 32u)) & 1u) == 0u) { }
    }

    return *(&ADCDATA0 + achannel);
}

static void Touch_Idle_IO(void)
{
    TOUCH_XP_LAT = 0;
    TOUCH_XM_LAT = 0;
    TOUCH_YP_LAT = 0;
    TOUCH_YM_LAT = 0;
    TOUCH_XP_TRIS = 1;
    TOUCH_XM_TRIS = 1;
    TOUCH_YP_TRIS = 1;
    TOUCH_YM_TRIS = 1;
    TOUCH_X_ADC_TRIS = 1;
    TOUCH_Y_ADC_TRIS = 1;
}

static unsigned int Touch_Read_X_Raw(void)
{
    unsigned int data;
    asm volatile("di");
    TOUCH_XP_TRIS = 0;
    TOUCH_XP_LAT = 1;
    TOUCH_XM_TRIS = 0;
    TOUCH_XM_LAT = 0;
    TOUCH_Y_ADC_TRIS = 1;
    delay_ms(5);
    data = Touch_ADC_Read(33u) / 10u;
    delay_ms(5);
    Touch_Idle_IO();
    asm volatile("ei");
    return data;
}

static unsigned int Touch_Read_Y_Raw(void)
{
    unsigned int data;
    asm volatile("di");
    TOUCH_YP_TRIS = 0;
    TOUCH_YP_LAT = 1;
    TOUCH_YM_TRIS = 0;
    TOUCH_YM_LAT = 0;
    TOUCH_X_ADC_TRIS = 1;
    delay_ms(5);
    data = Touch_ADC_Read(32u) / 10u;
    delay_ms(5);
    Touch_Idle_IO();
    asm volatile("ei");
    return data;
}

static unsigned char Touch_Map_To_Screen(unsigned int raw_x,
                                         unsigned int raw_y,
                                         unsigned int *sx,
                                         unsigned int *sy)
{
    long mx = (long)raw_x;
    long my = (long)raw_y;
    long t;

    if((mx < 4l) || (my < 4l))
    {
        return 0u;
    }

    if(TOUCH_SWAP_XY != 0u)
    {
        t = mx;
        mx = my;
        my = t;
    }

    if(TOUCH_INVERT_X != 0u) mx = (TOUCH_SCREEN_W - 1u) - mx;
    if(TOUCH_INVERT_Y != 0u) my = (TOUCH_SCREEN_H - 1u) - my;

    if((mx < 0l) || (my < 0l) || (mx >= (long)TOUCH_SCREEN_W) || (my >= (long)TOUCH_SCREEN_H))
    {
        return 0u;
    }

    *sx = (unsigned int)mx;
    *sy = (unsigned int)my;
    return 1u;
}

static unsigned char Touch_Read_Screen(unsigned int *sx, unsigned int *sy)
{
    unsigned int x1, y1, x2, y2;
    unsigned int mx, my;

    x1 = Touch_Read_X_Raw();
    y1 = Touch_Read_Y_Raw();
    x2 = Touch_Read_X_Raw();
    y2 = Touch_Read_Y_Raw();

    if(((x1 > x2) ? (x1 - x2) : (x2 - x1)) > 12u) return 0u;
    if(((y1 > y2) ? (y1 - y2) : (y2 - y1)) > 12u) return 0u;

    if(Touch_Map_To_Screen((x1 + x2) >> 1, (y1 + y2) >> 1, &mx, &my) == 0u)
    {
        return 0u;
    }

    *sx = mx;
    *sy = my;
    return 1u;
}

#endif
