/* main_nodeB_RX.c */
#include<LPC21XX.h>
#include "header.h"
#include "lcd.h"
#define IR1 1<<4
#define IR2 1<<5
void lcd_display(unsigned char);
main(){	
	unsigned char hr,min,sec;
	int cnt=6;
	CAN2_MSG m1;
	CAN2_MSG m2;
	m2.id=0x101;
	m2.rtr=0;
	m2.dlc=1;
	m2.byteA=0x01;
	lcd_init();
	can2_init();
	IODIR0 &=~IR1|IR2;
	lcd_cmd(0x80);
	lcd_str("SMART PARKING");
	lcd_cmd(0xc5);
	lcd_str("AND");
	lcd_cmd(0x95);
	lcd_str("SLOT OCCUPANCY");
	lcd_cmd(0xD5);
	lcd_str("DETECTION SYSTEM");
	delay_ms(1000);
	lcd_cmd(0x01);
	lcd_cmd(0x02);
	lcd_cmd(0x80);
	lcd_str("TOTAL SLOT:6");
	while(1){
		if((IOPIN0&IR1)==0)
		{
			if(cnt>0)
			{
			cnt--;
			lcd_display(cnt);
			can2_rx(&m1);
			if(m1.id==0x000001AF){
			hr   = (m1.byteA >>16)& 0xFF;
        	min  = (m1.byteA >> 8) & 0xFF;
        	sec  = (m1.byteA & 0xFF);
			lcd_cmd(0x94);
			lcd_data((hr/16)+48);

			lcd_data((hr%16)+48);

			lcd_data(':');
			lcd_data((min/16)+48);

			lcd_data((min%16)+48);

			lcd_data(':');
			lcd_data((sec/16)+48);

			lcd_data((sec%16)+48);
			}
			can2_tx(m2);
			lcd_cmd(0xd5);
			lcd_str("GATE OPEN ");
			delay_ms(3000);
			lcd_cmd(0xd5);
			lcd_str("GATE CLOSE");
			}
			delay_ms(300);
		}
		if((IOPIN0&IR2)==0)
		{
			if(cnt<6)
			{
		 		cnt++;
		 		lcd_display(cnt);
				can2_tx(m2);
				lcd_cmd(0xd5);
				lcd_str("GATE OPEN ");
				delay_ms(3000);
				lcd_cmd(0xd5);
				lcd_str("GATE CLOSE");
			}
			delay_ms(300);
		}
	
}
}
void lcd_display(unsigned char n)
{
	lcd_cmd(0xc0);
	lcd_str("AVAILABLE SLOT:");
	lcd_data(n+48);
}

