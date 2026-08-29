

#include <xc.h>
#include "matrix_keypad.h"
#include "clcd.h"
#include "timer0.h"
#include "adc.h"
#include "main.h"
#include "can.h"


#define _XTAL_FREQ 20000000
#define MAXSPEED  100

unsigned int speed=0;
unsigned int val=0;
unsigned int pwmcount=0;
char arr[10];
unsigned char cangear;
char canspd[10];

void main(void)
{
  init_can();
  init_timer0();
  init_adc();
  init_matrix_keypad();
  init_clcd();
  GIE=1;
  PEIE=1;
  TMR0IF = 0;
  TRISA5=1; 
  
  unsigned char col=0;
  arr[4]='N';
  clcd_print("NORMAL MODE", LINE1(0));


  while (1)
  {
  unsigned int msgid=0x35E;
    
    unsigned long sum=0;
    for (int i=0; i < 20; i++)
    {
      sum=sum + read_adc(4);
    }
    val =sum / 20;
    unsigned char key =read_switches(STATE_CHANGE);
    speed = (((unsigned long) val * MAXSPEED) / 1023);
    speed_to_str(speed, arr);
    

    if (key == MK_SW1)  //->gear
    {
      if (arr[4] == 'N')
        arr[4]='1';
      else if (arr[4] >= '1' && arr[4] < '6')
        arr[4]++;
      else if (arr[4] == '6')
        arr[4]='R';
      key=0;
    } 
    else if (key == MK_SW2)
    {
      if (arr[4] == 'R')
        arr[4]='6';
      else if (arr[4] > '1' && arr[4] <= '6')
        arr[4]--;
      else if (arr[4] == '1')
        arr[4]='N';
      key=0;
    } 
    else if (key == MK_SW3)
    {
      col=1;
      msgid=0x70;
      speed=0;
      arr[4]='N';
      clcd_print("COLLISION MODE", LINE1(0)); 

    }
    
    if (col)
    {
      speed=0;
      arr[4]='N';
    }
   
    can_transmit(msgid, speed, arr[4]);
//    __delay_ms(100);

  }
  return;
}

void speed_to_str(unsigned int speed, char *str)
{
  unsigned char hundreds;
  unsigned char tens;
  unsigned char ones;

  hundreds = speed / 100;
  tens = (speed / 10) % 10;
  ones = speed % 10;

  if (hundreds == 0)
    str[0] = ' ';
  else
    str[0] = hundreds + '0';

  if (hundreds == 0 && tens == 0)
    str[1] = ' ';
  else
    str[1] = tens + '0';

  str[2] = ones + '0';
  str[3] = '\0';
}
