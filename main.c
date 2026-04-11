#include <msp430.h>

int led_flag=0;

void delay_ms(int d)
{
  while(d--)
  {
    __delay_cycles(1000);
  }
}
int main(void)
{
  WDTCTL = WDTPW | WDTHOLD;
  P1DIR |= BIT6;
  P1DIR &= ~BIT0;
  P1REN |= BIT0;
  P1OUT &= ~(BIT0 | BIT6);

  while(1)
  {
    if(P1IN & BIT0)
    {
      P1OUT ^= BIT6;
      delay_ms(1000);
      led_flag = 1;
    }
    else
    {
      if(led_flag)
      {
        P1OUT &= ~BIT6;
        led_flag = 0;
      }
    }
  }
}