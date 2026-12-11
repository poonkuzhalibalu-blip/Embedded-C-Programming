#include <reg51.h>

void delay(void)
{
    unsigned int i, j;
    for(i = 0; i < 200; i++)
        for(j = 0; j < 1275; j++);
}

void main(void)
{
    unsigned char code seg[] = {
        /* 0 - 9 */
        0x3F,  // 0
        0x06,  // 1
        0x5B,  // 2
        0x4F,  // 3
        0x66,  // 4
        0x6D,  // 5
        0x7D,  // 6
        0x07,  // 7
        0x7F,  // 8
        0x6F,  // 9

        /* A - Z */
        0x77,  // A
        0x7C,  // b
        0x39,  // C
        0x5E,  // d
        0x79,  // E
        0x71,  // F
        0x3D,  // G
        0x76,  // H
        0x06,  // I
        0x1E,  // J
        0x75,  // K
        0x38,  // L
        0x37,  // M
        0x54,  // n
        0x3F,  // O
        0x73,  // P
        0x67,  // q
        0x50,  // r
        0x6D,  // S
        0x78,  // t
        0x3E,  // U
        0x1C,  // V
        0x7E,  // W
        0x76,  // X
        0x6E,  // Y
        0x5B   // Z
    };

    unsigned char i;

    while(1)
    {
        for(i = 0; i < 36; i++)
        {
            P1 = seg[i];
            delay();
        }
    }
}