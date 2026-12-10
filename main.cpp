#define F_CPU 1000000UL

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    int COUNT = 0;

    DDRA |= (1 << PA0);
    DDRA |= (1 << PA1);
    DDRA |= (1 << PA2);
    DDRA |= (1 << PA3);

    DDRB |= (1 << PB0);
    DDRB |= (1 << PB1);

    DDRD &= ~(1 << PD0);
    DDRD &= ~(1 << PD1);

    
    PORTD &= ~(1 << PD0);
    PORTD &= ~(1 << PD1);

    while (1)
    {
        
        if (PIND & (1 << PD0))
        {
            _delay_ms(20);

            if (PIND & (1 << PD0))
            {
                if (COUNT < 9)
                {
                    COUNT++;
                }

                while (PIND & (1 << PD0));

                _delay_ms(20);
            }
        }

        
        if (PIND & (1 << PD1))
        {
            _delay_ms(20);

            if (PIND & (1 << PD1))
            {
                if (COUNT > 0)
                {
                    COUNT--;
                }

                while (PIND & (1 << PD1));

                _delay_ms(20);
            }
        }

        
        PORTA = COUNT;

        
        if (COUNT == 9)
        {
            PORTB |= (1 << PB1);
            PORTB &= ~(1 << PB0);
        }
        else
        {
            PORTB |= (1 << PB0);
            PORTB &= ~(1 << PB1);
        }
    }

    return 0;
}
