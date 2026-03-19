#ifndef ILI9341_H
#define ILI9341_H

#include <xc.h>
#include "DELAY.h"

#define TFT_RS_pin      LATCbits.LATC3
#define TFT_WR_pin      LATCbits.LATC4
#define TFT_RD_pin      LATCbits.LATC2
#define TFT_RST_pin     LATCbits.LATC1
#define TFT_data_out_port LATB

#define White        0xFFFF
#define Black        0x0000
#define Grey         0xF7DE
#define Grey2        0x8430
#define Light_Grey   0xC618
#define Dark_Grey    0x8410
#define Purple       0xF81F
#define Grey_Blue    0x5458
#define Blue         0x001F
#define Dark_Blue    0x01CF
#define Light_Blue   0x051F
#define Light_Blue_2 0x7D7C
#define Red          0xF800
#define Green        0x07E0
#define Cyan         0x7FFF
#define Yellow       0xFFE0
#define Orange       0xFC08
#define Magenta      0xF81F

static void Write_Command(unsigned int command)
{
    TFT_RS_pin = 0;
    TFT_data_out_port = command;
    TFT_WR_pin = 0;
    TFT_WR_pin = 1;
}

static void Write_Data(unsigned int data)
{
    TFT_RS_pin = 1;
    TFT_data_out_port = data;
    TFT_WR_pin = 0;
    TFT_WR_pin = 1;
}

static void Write_Data2(unsigned int data)
{
    Write_Data((data >> 8) & 0xFFu);
    Write_Data(data & 0xFFu);
}

static void TFT_PORT_init(void)
{
    ANSELB = 0x0000;
    ANSELC &= (unsigned int)(~0x001Eu);
    TRISB = 0x0000;
    TRISCbits.TRISC1 = 0;
    TRISCbits.TRISC2 = 0;
    TRISCbits.TRISC3 = 0;
    TRISCbits.TRISC4 = 0;
    LATB = 0xFFFF;
    LATCbits.LATC1 = 1;
    LATCbits.LATC2 = 1;
    LATCbits.LATC3 = 1;
    LATCbits.LATC4 = 1;
    Delay_ms(10);
}

static void TFT_reset(void)
{
    TFT_RST_pin = 1;
    Delay_ms(50);
    TFT_RST_pin = 0;
    Delay_ms(50);
    TFT_RST_pin = 1;
    Delay_ms(120);
}

static void SetCurPos(unsigned int StartX, unsigned int StartY)
{
    Write_Command(0x002Au);
    Write_Data2(StartX);
    Write_Data2(0x013Fu);
    Write_Command(0x002Bu);
    Write_Data2(StartY);
    Write_Data2(0x00EFu);
    Write_Command(0x002Cu);
}

static void TFT_init(void)
{
    TFT_PORT_init();
    TFT_reset();
    TFT_RD_pin = 1;
    Delay_ms(20);

    Write_Command(0x0028u);
    Write_Command(0x0011u);
    Write_Data(0x0000u);

    Write_Command(0x00CBu);
    Write_Data(0x0039u);
    Write_Data(0x002Cu);
    Write_Data(0x0000u);
    Write_Data(0x0034u);
    Write_Data(0x0002u);

    Write_Command(0x00CFu);
    Write_Data(0x0000u);
    Write_Data(0x0081u);
    Write_Data(0x0030u);

    Write_Command(0x00E8u);
    Write_Data(0x0085u);
    Write_Data(0x0001u);
    Write_Data(0x0079u);

    Write_Command(0x00EAu);
    Write_Data(0x0000u);
    Write_Data(0x0000u);

    Write_Command(0x00EDu);
    Write_Data(0x0064u);
    Write_Data(0x0003u);
    Write_Data(0x0012u);
    Write_Data(0x0081u);

    Write_Command(0x00F7u);
    Write_Data(0x0020u);

    Write_Command(0x00C0u);
    Write_Data(0x0026u);

    Write_Command(0x00C1u);
    Write_Data(0x0011u);

    Write_Command(0x00C5u);
    Write_Data(0x0035u);
    Write_Data(0x003Eu);

    Write_Command(0x00C7u);
    Write_Data(0x00BEu);

    Write_Command(0x0036u);
    Write_Data(0x0028u);

    Write_Command(0x00B1u);
    Write_Data(0x0000u);
    Write_Data(0x0010u);

    Write_Command(0x00B6u);
    Write_Data(0x000Au);
    Write_Data(0x00A2u);

    Write_Command(0x003Au);
    Write_Data(0x0055u);

    Write_Command(0x00F2u);
    Write_Data(0x0002u);

    Write_Command(0x0026u);
    Write_Data(0x0001u);

    Write_Command(0x0011u);
    Delay_ms(80);
    Write_Command(0x0029u);

    Write_Command(0x002Au);
    Write_Data2(0x0000u);
    Write_Data2(0x013Fu);
    Write_Command(0x002Bu);
    Write_Data2(0x0000u);
    Write_Data2(0x00EFu);
    Write_Command(0x002Cu);
}

#endif
