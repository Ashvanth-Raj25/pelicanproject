/*
 * File:   pelicanproject.c
 * Author: ashva
 *
 * Created on 23 July, 2025, 10:01 PM
 */// CONFIG1
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.



#include<xc.h>
char str[30]="VEHICLES CROSSING";
char str1[30]="PRESS BUTTON TO STOP";
char str2[30]="PEDESTRIANS CROSSING";
char str3[30]="STOP VEHICLES";
void command(char,char);
void enable();
void delay(unsigned int);
void display(char*);
void led();
void timer(int);
int count;
char arr[30]={0X3F,0X06,0X5B,0X4F,0X66,0X6D,0X7D,0X07,0X7F,0X6F};
int count,i,j;
void __interrupt()plc()
{
    if(INTF==1)
    {
        command(0,0x80);
        display(str2);
        command(0,0x18);
        command(0,0xc0);
        display(str3);
        RD7=1;RD2=1;
        RD3=0;RD4=0;RD5=0;
        led();
        RD7=0;
        command(0,0x01);
        INTF=0;
}
}
void led()
{
    for( int num=10;num>=0;num--)
        { 
        int tens=num/10,ones=num%10;
       
               RD1=1;RD0=0;
                PORTC=arr[tens];
                delay(60000);
                RD0=1;RD1=0;
                PORTC=arr[ones];
                delay(20000);
        }
    PORTC=0X00;
        }
void main(void) 
{
    PORTA=PORTB=PORTC=PORTD=PORTE=0X00;
    TRISA=TRISC=TRISD=TRISE=0X00;
    TRISB=0X01;
    ANSEL=ANSELH=0X00;
    INTCON=0X90;
    T1CON=0X21;
    TMR1=2958;
    command(0,0x38);
    command(0,0x0E);
    command(0,0x01);
    while(1)
    {
        
    command(0,0x80);     
    display(str);
    //command(0,0x01);
    //delay(1000);
    command(0,0xc0);
    display(str1);
    RD5=1;RD2=1;RD3=0;RD4=0;
    timer(10);
    RD5=1;RD3=1;RD2=0;RD4=0;
    timer(5);
    RD5=1;RD4=1;RD3=0;RD2=0;
    timer(10);   
   
   }
}

 void display(char *string)
{
  for(int i=0;string[i]!='\0';i++)
      {
      command(1,string[i]);
      }
}
void enable()
{
    RE1=1;
    delay(50);
    RE1=0;
    delay(50);
}
void delay(unsigned int a)
{

      while(a--);     
 }
void command(char re,char rs)
{
    RE0=re;
    PORTA=rs;
    enable();
}
void timer(int a)
{
    int count=a*4;
    while(count)
    {
    if(TMR1IF==1)
        {
            count--;
            TMR1IF=0;
            TMR1=2958;
    }
}
}