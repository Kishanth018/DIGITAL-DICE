#include <lpc21xx.h>
#include "lcd_header.h"
#define SW 14

void LCD_STR(unsigned char* str);

int main()
{
    unsigned char res = 0;
    unsigned int i;
		int count=0;

    IODIR0=SW;         // Switch input

    LCD_INIT();        //Lcd intialization
    
    while(1)
    {
				LCD_CMD(0x80);                   
				LCD_STR("--DIGITAL DICE--");
				
				T1PR=6-1;                           //PR value             
				T1TCR=0X01;                         //start the timer
			
			  LCD_CMD(0XC0);                     
				LCD_STR("PRESS THE SWITCH   ");      
			
        
        while(((IOPIN0 >> SW) & 1) == 1);    // Wait for switch press
		  	count++;
				LCD_CMD(0X01);
				LCD_CMD(0X80);
				LCD_STR("ROLLING...      ");

       
        // Dice rolling animation
        for(i = 0; i < 20; i++)
        {
            res = (T1TC ^ T1PC) % 6 + 1;     //generate random number
						LCD_CMD(0XC7);
            LCD_DATA(res+'0');               //each loop it print random value 
            delay_millisecond(20);           //with  delay of 20ms 
        }

        // Final dice value printing
        res = (T1TC ^ T1PC) % 6 + 1;          //generate random number for final value
				LCD_CMD(0XC5);                        
				LCD_STR(">");
        LCD_CMD(0xC7);
        LCD_DATA(res+'0');                    //print the final number after rolled
				LCD_CMD(0xC9);
				LCD_STR("<");
				delay_millisecond(500);
				LCD_CMD(0x80);
				LCD_STR("   COUNT = ");
				LCD_DATA((count/10)+'0');
				LCD_DATA((count%10)+'0');
			


        
        while(((IOPIN0 >> SW) & 1) == 0);     // Wait for switch release
        delay_millisecond(400);               // delay to see the rolled number
    }
}

void LCD_STR(unsigned char* str)
{
    while(*str)
    {
        LCD_DATA(*str++);
    }
}

