#ifndef LCD_H
#define LCD_H

typedef unsigned int U32;
typedef unsigned char U8;
typedef signed char S8;
typedef float F32;

void delay_milliseconds(U32);
void lcd_cmd(U8);
void lcd_data(U8);
void lcd_init(void);
void lcd_str(U8 *);
void lcd_integer(int);
void Float_display(F32);

#endif
