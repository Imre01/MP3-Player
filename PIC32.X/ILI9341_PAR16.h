#ifndef ILI9341_PAR16_H
#define ILI9341_PAR16_H

#include <xc.h>
#include "DELAY.h"

#define TFT_RS_pin      LATCbits.LATC3
#define TFT_WR_pin      LATCbits.LATC4
#define TFT_RD_pin      LATCbits.LATC2
#define TFT_RST_pin     LATCbits.LATC1
#define TFT_data_out_port LATB

#define TFT_WIDTH  240u
#define TFT_HEIGHT 320u

/* Use the original portrait orientation from your working ILI9341 code. */
#define ILI9341_MADCTL_PORTRAIT 0x0028u

static void TFT_Write_Bus(unsigned int data)
{
    TFT_data_out_port = (data & 0xFFFFu);
    TFT_WR_pin = 0;
    asm volatile("nop");
    TFT_WR_pin = 1;
}

static void TFT_Write_Command(unsigned int command)
{
    TFT_RS_pin = 0;
    TFT_Write_Bus(command);
}

static void TFT_Write_Data(unsigned int data)
{
    TFT_RS_pin = 1;
    TFT_Write_Bus(data);
}

static void TFT_Write_Data2(unsigned int data)
{
    TFT_RS_pin = 1;
    TFT_Write_Bus((data >> 8) & 0xFFu);
    TFT_Write_Bus(data & 0xFFu);
}

static void TFT_Column_Address_Set(unsigned int StartX, unsigned int EndX)
{
    TFT_Write_Command(0x002A);
    TFT_Write_Data2(StartX);
    TFT_Write_Data2(EndX);
}

static void TFT_Page_Address_Set(unsigned int StartY, unsigned int EndY)
{
    TFT_Write_Command(0x002B);
    TFT_Write_Data2(StartY);
    TFT_Write_Data2(EndY);
}

static void TFT_Set_Window(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1)
{
    TFT_Column_Address_Set(x0, x1);
    TFT_Page_Address_Set(y0, y1);
    TFT_Write_Command(0x002C);
}

static void TFT_PORT_init(void)
{
    TRISB = 0x0000;
    TRISCbits.TRISC1 = 0;
    TRISCbits.TRISC2 = 0;
    TRISCbits.TRISC3 = 0;
    TRISCbits.TRISC4 = 0;

    TFT_RS_pin = 1;
    TFT_WR_pin = 1;
    TFT_RD_pin = 1;
    TFT_RST_pin = 1;
}

static void TFT_reset(void)
{
    TFT_RST_pin = 1;
    Delay_ms(100);
    TFT_RST_pin = 0;
    Delay_ms(100);
    TFT_RST_pin = 1;
    Delay_ms(120);
}

static void TFT_init(void)
{
    TFT_PORT_init();
    TFT_reset();
    TFT_RD_pin = 1;

    /* Keep the init order close to the original ILI9341 project. */
    TFT_Write_Command(0x0028);

    TFT_Write_Command(0x00CB); TFT_Write_Data(0x0039); TFT_Write_Data(0x002C); TFT_Write_Data(0x0000); TFT_Write_Data(0x0034); TFT_Write_Data(0x0002);
    TFT_Write_Command(0x00CF); TFT_Write_Data(0x0000); TFT_Write_Data(0x0081); TFT_Write_Data(0x0030);
    TFT_Write_Command(0x00E8); TFT_Write_Data(0x0085); TFT_Write_Data(0x0001); TFT_Write_Data(0x0079);
    TFT_Write_Command(0x00EA); TFT_Write_Data(0x0000); TFT_Write_Data(0x0000);
    TFT_Write_Command(0x00ED); TFT_Write_Data(0x0064); TFT_Write_Data(0x0003); TFT_Write_Data(0x0012); TFT_Write_Data(0x0081);
    TFT_Write_Command(0x00F7); TFT_Write_Data(0x0020);
    TFT_Write_Command(0x00C0); TFT_Write_Data(0x0026);
    TFT_Write_Command(0x00C1); TFT_Write_Data(0x0011);
    TFT_Write_Command(0x00C5); TFT_Write_Data(0x0035); TFT_Write_Data(0x003E);
    TFT_Write_Command(0x00C7); TFT_Write_Data(0x00BE);

    TFT_Write_Command(0x0036);
    TFT_Write_Data(ILI9341_MADCTL_PORTRAIT);

    TFT_Write_Command(0x00B1); TFT_Write_Data(0x0000); TFT_Write_Data(0x0010);
    TFT_Write_Command(0x00B6); TFT_Write_Data(0x000A); TFT_Write_Data(0x00A2);
    TFT_Write_Command(0x003A); TFT_Write_Data(0x0055);
    TFT_Write_Command(0x00F2); TFT_Write_Data(0x0002);
    TFT_Write_Command(0x0026); TFT_Write_Data(0x0001);

    TFT_Write_Command(0x0011);
    Delay_ms(80);
    TFT_Write_Command(0x0029);
    Delay_ms(20);

    TFT_Set_Window(0u, 0u, TFT_WIDTH - 1u, TFT_HEIGHT - 1u);
}

static void TFT_Draw_Pixel(unsigned int X, unsigned int Y, unsigned int COLOR)
{
    if((X >= TFT_WIDTH) || (Y >= TFT_HEIGHT))
    {
        return;
    }

    TFT_Set_Window(X, Y, X, Y);
    TFT_Write_Data(COLOR);
}

static void TFT_Fill_Rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color)
{
    unsigned long count;
    if((x >= TFT_WIDTH) || (y >= TFT_HEIGHT) || (w == 0u) || (h == 0u))
    {
        return;
    }

    if((x + w) > TFT_WIDTH)
    {
        w = TFT_WIDTH - x;
    }

    if((y + h) > TFT_HEIGHT)
    {
        h = TFT_HEIGHT - y;
    }

    TFT_Set_Window(x, y, x + w - 1u, y + h - 1u);
    for(count = 0ul; count < ((unsigned long)w * (unsigned long)h); count++)
    {
        TFT_Write_Data(color);
    }
}

static void TFT_Fill_Screen(unsigned int color)
{
    TFT_Fill_Rect(0u, 0u, TFT_WIDTH, TFT_HEIGHT, color);
}

#endif
