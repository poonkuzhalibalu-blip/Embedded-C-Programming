#include <reg51.h>

/*================================================
              LCD CONNECTIONS
================================================*/

#define LCD_DATA P2

sbit RS = P3^7;
sbit RW = P3^6;
sbit EN = P3^5;


/*================================================
              KEYPAD CONNECTIONS

    Rows    : P1.0 - P1.3
    Columns : P0.0 - P0.3
================================================*/

#define ROW_PORT P1
#define COL_PORT P0


/*================================================
              KEYPAD MAP
================================================*/

char code keypad[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};


/*================================================
              FUNCTION DECLARATIONS
================================================*/

void delay(unsigned int ms);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char dat);
void lcd_str(char *str);
void lcd_init(void);
char keypad_scan(void);


/*================================================
                    MAIN
================================================*/

void main(void)
{
    char key;
    char op;

    unsigned char num1;
    unsigned char num2;

    unsigned int result;
    unsigned char result_digit;

    while(1)
    {
        /*----------------------------------------
              START NEW CALCULATION
        ----------------------------------------*/

        lcd_init();

        lcd_cmd(0x01);

        num1 = 0;
        num2 = 0;
        result = 0;
        op = 0;


        /*----------------------------------------
              ENTER FIRST OPERAND
        ----------------------------------------*/

        lcd_cmd(0x80);

        while(1)
        {
            key = keypad_scan();

            if(key >= '0' && key <= '9')
            {
                num1 = key - '0';

                lcd_data(key);

                delay(200);

                while(keypad_scan() != 0)
                {
                    delay(20);
                }

                break;
            }
        }


        /*----------------------------------------
              ENTER OPERATOR
        ----------------------------------------*/

        while(1)
        {
            key = keypad_scan();

            if(key == 'A')
            {
                op = '+';
                lcd_data('+');
                break;
            }

            else if(key == 'B')
            {
                op = '-';
                lcd_data('-');
                break;
            }

            else if(key == 'C')
            {
                op = '*';
                lcd_data('*');
                break;
            }

            else if(key == 'D')
            {
                op = '/';
                lcd_data('/');
                break;
            }
        }

        delay(200);

        while(keypad_scan() != 0)
        {
            delay(20);
        }


        /*----------------------------------------
              ENTER SECOND OPERAND
        ----------------------------------------*/

        while(1)
        {
            key = keypad_scan();

            if(key >= '0' && key <= '9')
            {
                num2 = key - '0';

                lcd_data(key);

                delay(200);

                while(keypad_scan() != 0)
                {
                    delay(20);
                }

                break;
            }
        }


        /*----------------------------------------
              CALCULATE RESULT
        ----------------------------------------*/

        if(op == '+')
        {
            result = num1 + num2;
        }

        else if(op == '-')
        {
            /*
              For single digit operands, result
              may be negative.
            */

            lcd_data('=');

            if(num1 >= num2)
            {
                result = num1 - num2;

                lcd_data(result + '0');
            }
            else
            {
                lcd_data('-');

                result = num2 - num1;

                lcd_data(result + '0');
            }
        }

        else if(op == '*')
        {
            result = num1 * num2;

            lcd_data('=');

            if(result >= 10)
            {
                lcd_data((result / 10) + '0');
                lcd_data((result % 10) + '0');
            }
            else
            {
                lcd_data(result + '0');
            }
        }

        else if(op == '/')
        {
            lcd_data('=');

            if(num2 == 0)
            {
                lcd_str("Error");
            }
            else
            {
                result = num1 / num2;

                lcd_data(result + '0');
            }
        }


        /*----------------------------------------
              ADDITION RESULT
        ----------------------------------------*/

        if(op == '+')
        {
            lcd_data('=');

            if(result >= 10)
            {
                lcd_data((result / 10) + '0');
                lcd_data((result % 10) + '0');
            }
            else
            {
                lcd_data(result + '0');
            }
        }


        /*----------------------------------------
              WAIT FOR E
              TO START NEW CALCULATION
        ----------------------------------------*/

        while(1)
        {
            key = keypad_scan();

            if(key == 'E')
            {
                delay(200);

                while(keypad_scan() != 0)
                {
                    delay(20);
                }

                break;
            }
        }
    }
}


/*================================================
                  DELAY
================================================*/

void delay(unsigned int ms)
{
    unsigned int i;
    unsigned int j;

    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 112; j++)
        {
            ;
        }
    }
}


/*================================================
                LCD COMMAND
================================================*/

void lcd_cmd(unsigned char cmd)
{
    LCD_DATA = cmd;

    RS = 0;
    RW = 0;

    EN = 1;
    delay(1);
    EN = 0;

    delay(2);
}


/*================================================
                  LCD DATA
================================================*/

void lcd_data(unsigned char dat)
{
    LCD_DATA = dat;

    RS = 1;
    RW = 0;

    EN = 1;
    delay(1);
    EN = 0;

    delay(2);
}


/*================================================
                 LCD STRING
================================================*/

void lcd_str(char *str)
{
    while(*str)
    {
        lcd_data(*str);
        str++;
    }
}


/*================================================
              LCD INITIALIZATION
================================================*/

void lcd_init(void)
{
    delay(20);

    /* 8-bit, 2-line, 5x7 */
    lcd_cmd(0x38);

    /* Display ON, cursor OFF */
    lcd_cmd(0x0C);

    /* Clear display */
    lcd_cmd(0x01);

    /* Cursor moves right */
    lcd_cmd(0x06);

    delay(10);
}


/*================================================
              KEYPAD SCANNING
================================================*/

char keypad_scan(void)
{
    unsigned char row;
    unsigned char col;

    for(row = 0; row < 4; row++)
    {
        /* All rows HIGH */
        ROW_PORT = 0xFF;

        /* Selected row LOW */
        ROW_PORT = ~(0x01 << row);

        /* Release column pins */
        COL_PORT = 0xFF;

        delay(1);

        /* Read columns */
        col = COL_PORT & 0x0F;

        if(col != 0x0F)
        {
            delay(20);

            col = COL_PORT & 0x0F;

            if(col != 0x0F)
            {
                if(col == 0x0E)
                    return keypad[row][0];

                else if(col == 0x0D)
                    return keypad[row][1];

                else if(col == 0x0B)
                    return keypad[row][2];

                else if(col == 0x07)
                    return keypad[row][3];
            }
        }
    }

    return 0;
}