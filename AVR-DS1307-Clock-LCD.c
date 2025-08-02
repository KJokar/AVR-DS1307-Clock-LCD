#include <mega32a.h>
#include <i2c.h>
#include <ds1307.h>
#include <alcd.h>
#include <stdio.h>
#include <interrupt.h>

unsigned char h, m, s;
unsigned char day, date, month, year;
char st[16];
char days_of_week[7][4] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

volatile unsigned char tick_100ms = 0;
volatile bit update_flag = 0;

interrupt [TIM1_COMPA] void timer1_compa_isr(void)
{
    tick_100ms++;
    if(tick_100ms >= 10)
    {
        tick_100ms = 0;
        update_flag = 1;
    }
}

void main(void)
{
    i2c_init();
    rtc_init(3,1,0);
    lcd_init(16);

    rtc_set_time(15,10,1);
    rtc_set_date(2, 2, 6, 25);

    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    OCR1A = 12499;
    TIMSK = (1 << OCIE1A);

    sei();

    while(1)
    {
        if(update_flag)
        {
            update_flag = 0;

            rtc_get_time(&h, &m, &s);
            rtc_get_date(&day, &date, &month, &year);

            lcd_clear();

            sprintf(st, "%02d:%02d:%02d", h, m, s);
            lcd_gotoxy(0,0);
            lcd_puts(st);

            sprintf(st, "%s %02d/%02d/%02d", days_of_week[day-1], date, month, year);
            lcd_gotoxy(0,1);
            lcd_puts(st);
        }
    }
}
