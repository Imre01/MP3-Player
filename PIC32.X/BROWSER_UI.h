
#ifndef BROWSER_UI_H
#define BROWSER_UI_H

#include "ILI9341.h"
#include "FONT.h"

#define UI_LCD_W 320u
#define UI_LCD_H 240u


static void text3 (unsigned char *buffer,unsigned int x,unsigned int y,unsigned char spacing,unsigned int color1,unsigned int color2);
static void tostring3(unsigned long Number,char *out);


static unsigned int UI_CHARACTER_POSITION;
static unsigned char UI_clip_enabled = 0u;
static unsigned int UI_clip_x1 = 0u;
static unsigned int UI_clip_y1 = 0u;
static unsigned int UI_clip_x2 = (UI_LCD_W - 1u);
static unsigned int UI_clip_y2 = (UI_LCD_H - 1u);

static unsigned int UI_MapX(unsigned int x)
{
    return (UI_LCD_W - 1u) - x;
}

static void UI_ClearClip(void)
{
    UI_clip_enabled = 0u;
    UI_clip_x1 = 0u;
    UI_clip_y1 = 0u;
    UI_clip_x2 = UI_LCD_W - 1u;
    UI_clip_y2 = UI_LCD_H - 1u;
}

static void UI_SetClipRect(unsigned int x,unsigned int y,unsigned int w,unsigned int h)
{
    if((w == 0u) || (h == 0u))
    {
        UI_clip_enabled = 1u;
        UI_clip_x1 = 1u;
        UI_clip_y1 = 1u;
        UI_clip_x2 = 0u;
        UI_clip_y2 = 0u;
        return;
    }

    if(x >= UI_LCD_W) x = UI_LCD_W - 1u;
    if(y >= UI_LCD_H) y = UI_LCD_H - 1u;

    UI_clip_enabled = 1u;
    UI_clip_x1 = x;
    UI_clip_y1 = y;
    UI_clip_x2 = x + w - 1u;
    UI_clip_y2 = y + h - 1u;

    if(UI_clip_x2 >= UI_LCD_W) UI_clip_x2 = UI_LCD_W - 1u;
    if(UI_clip_y2 >= UI_LCD_H) UI_clip_y2 = UI_LCD_H - 1u;
}

static void UI_SetWindow(unsigned int x1,unsigned int y1,unsigned int x2,unsigned int y2)
{
    unsigned int px1;
    unsigned int px2;
    unsigned int t;

    if(x1 > x2)
    {
        t = x1; x1 = x2; x2 = t;
    }
    if(y1 > y2)
    {
        t = y1; y1 = y2; y2 = t;
    }

    if(x2 >= UI_LCD_W) x2 = UI_LCD_W - 1u;
    if(y2 >= UI_LCD_H) y2 = UI_LCD_H - 1u;

    px1 = UI_MapX(x1);
    px2 = UI_MapX(x2);
    if(px1 > px2)
    {
        t = px1; px1 = px2; px2 = t;
    }

    Write_Command(0x002Au);
    Write_Data2(px1);
    Write_Data2(px2);
    Write_Command(0x002Bu);
    Write_Data2(y1);
    Write_Data2(y2);
    Write_Command(0x002Cu);
}

static void UI_DrawPixel(unsigned int x,unsigned int y,unsigned int color)
{
    if((x >= UI_LCD_W) || (y >= UI_LCD_H))
    {
        return;
    }

    if(UI_clip_enabled != 0u)
    {
        if((x < UI_clip_x1) || (x > UI_clip_x2) || (y < UI_clip_y1) || (y > UI_clip_y2))
        {
            return;
        }
    }

    UI_SetWindow(x,y,x,y);
    Write_Data(color);
}

static void UI_FillRect(unsigned int x,unsigned int y,unsigned int w,unsigned int h,unsigned int color)
{
    unsigned long count;
    unsigned int x2;
    unsigned int y2;

    if((w == 0u) || (h == 0u)) return;
    if((x >= UI_LCD_W) || (y >= UI_LCD_H)) return;

    x2 = x + w - 1u;
    y2 = y + h - 1u;
    if(x2 >= UI_LCD_W) x2 = UI_LCD_W - 1u;
    if(y2 >= UI_LCD_H) y2 = UI_LCD_H - 1u;

    if(UI_clip_enabled != 0u)
    {
        if(x < UI_clip_x1) x = UI_clip_x1;
        if(y < UI_clip_y1) y = UI_clip_y1;
        if(x2 > UI_clip_x2) x2 = UI_clip_x2;
        if(y2 > UI_clip_y2) y2 = UI_clip_y2;
        if((x > x2) || (y > y2)) return;
    }

    UI_SetWindow(x,y,x2,y2);
    count = (unsigned long)(x2 - x + 1u) * (unsigned long)(y2 - y + 1u);
    while(count-- != 0ul)
    {
        Write_Data(color);
    }
}

static void UI_FillRectI(int x,int y,int w,int h,unsigned int color)
{
    int x2;
    int y2;
    unsigned int ux;
    unsigned int uy;
    unsigned int uw;
    unsigned int uh;

    if((w <= 0) || (h <= 0)) return;

    x2 = x + w - 1;
    y2 = y + h - 1;

    if((x >= (int)UI_LCD_W) || (y >= (int)UI_LCD_H) || (x2 < 0) || (y2 < 0))
    {
        return;
    }

    if(x < 0) x = 0;
    if(y < 0) y = 0;
    if(x2 >= (int)UI_LCD_W) x2 = (int)UI_LCD_W - 1;
    if(y2 >= (int)UI_LCD_H) y2 = (int)UI_LCD_H - 1;

    ux = (unsigned int)x;
    uy = (unsigned int)y;
    uw = (unsigned int)(x2 - x + 1);
    uh = (unsigned int)(y2 - y + 1);

    UI_FillRect(ux,uy,uw,uh,color);
}

static void UI_FillScreen(unsigned int color)
{
    UI_ClearClip();
    UI_FillRect(0u,0u,UI_LCD_W,UI_LCD_H,color);
}

static void UI_DrawHLine(unsigned int x,unsigned int y,unsigned int w,unsigned int color)
{
    UI_FillRect(x,y,w,1u,color);
}

static void UI_DrawHLineI(int x,int y,int w,unsigned int color)
{
    UI_FillRectI(x,y,w,1,color);
}

static void UI_DrawVLine(unsigned int x,unsigned int y,unsigned int h,unsigned int color)
{
    UI_FillRect(x,y,1u,h,color);
}

static void UI_DrawFrame(unsigned int x,unsigned int y,unsigned int w,unsigned int h,unsigned int color)
{
    if((w < 2u) || (h < 2u)) return;
    UI_DrawHLine(x,y,w,color);
    UI_DrawHLine(x,y+h-1u,w,color);
    UI_DrawVLine(x,y,h,color);
    UI_DrawVLine(x+w-1u,y,h,color);
}

static unsigned char UI_CharWidth(unsigned int character,const unsigned short *font)
{
    unsigned char cw;
    cw = font[8u + (character * 4u)];
    if(character == 0u)
    {
        cw = font[8u + (4u * 4u)];
    }
    return cw;
}

static void UI_DrawChar(unsigned int character,unsigned int x,unsigned int y,unsigned int bg,unsigned int fg,unsigned int spacing,const unsigned short *font)
{
    unsigned int counter;
    unsigned int bit;
    unsigned int ii;
    unsigned int row;
    unsigned int start;
    unsigned int char_height;
    unsigned int char_width;
    unsigned int data;
    unsigned int lowbyte;
    unsigned int highbyte;
    unsigned int low1;
    unsigned int high1;
    unsigned int bytewidth;
    unsigned int sp;

    low1 = 0u;
    high1 = 0u;
    char_height = font[6u];
    char_width = font[8u + (character * 4u)];
    bytewidth = (char_width / 8u);
    if((char_width % 8u) != 0u)
    {
        bytewidth++;
    }

    lowbyte = font[9u + (character * 4u)];
    highbyte = font[10u + (character * 4u)];
    high1 = ((highbyte << 8u) & 0xFF00u);
    low1 = (lowbyte & 0x00FFu);
    start = (low1 | high1);

    for(row=0u; row<char_height; row++)
    {
        counter = 0u;
        for(ii=0u; ii<bytewidth; ii++)
        {
            data = font[start++];
            for(bit=0u; bit<8u; bit++)
            {
                if(counter >= char_width)
                {
                    break;
                }
                if(((data >> bit) & 0x01u) == 0u)
                {
                    UI_DrawPixel(x + counter,y + row,bg);
                }
                else
                {
                    UI_DrawPixel(x + counter,y + row,fg);
                }
                counter++;
            }
        }
        for(sp=0u; sp<spacing; sp++)
        {
            UI_DrawPixel(x + counter + sp,y + row,bg);
        }
    }
}

static void UI_Text(const unsigned char *buffer,unsigned int x,unsigned int y,unsigned int spacing,unsigned int bg,unsigned int fg)
{
    unsigned char width;
    UI_CHARACTER_POSITION = 0u;
    while(*buffer != 0u)
    {
        if((*buffer >= 32u) && (*buffer <= 126u))
        {
            UI_DrawChar((unsigned int)(*buffer - 32u),x + UI_CHARACTER_POSITION,y,bg,fg,1u,Times_New_Roman16x16);
            width = UI_CharWidth((unsigned int)(*buffer - 32u),Times_New_Roman16x16);
            UI_CHARACTER_POSITION = UI_CHARACTER_POSITION + (unsigned int)width + spacing;
        }
        buffer++;
    }
}


static void text3 (unsigned char *buffer,unsigned int x,unsigned int y,unsigned char spacing,unsigned int color1,unsigned int color2)
{
    UI_Text((const unsigned char *)buffer,x,y,(unsigned int)spacing,color1,color2);
}

static void tostring3(unsigned long Number,char *out)
{
    char tmp[16];
    unsigned int i = 0u;
    unsigned int j;

    if(out == 0)
    {
        return;
    }

    if(Number == 0ul)
    {
        out[0] = '0';
        out[1] = 0;
        return;
    }

    while((Number != 0ul) && (i < (unsigned int)(sizeof(tmp) - 1u)))
    {
        tmp[i++] = (char)('0' + (Number % 10ul));
        Number /= 10ul;
    }

    for(j = 0u; j < i; j++)
    {
        out[j] = tmp[i - 1u - j];
    }
    out[i] = 0;
}

static void UI_DrawCenteredMessage(const unsigned char *msg,unsigned int y,unsigned int bg,unsigned int fg)
{
    unsigned int w = 0u;
    unsigned int i = 0u;
    while(msg[i] != 0u)
    {
        w += (unsigned int)UI_CharWidth((unsigned int)(msg[i] - 32u),Times_New_Roman16x16) + 1u;
        i++;
    }
    if(w > UI_LCD_W) w = UI_LCD_W;
    UI_Text(msg,(UI_LCD_W - w) / 2u,y,1u,bg,fg);
}

#endif
