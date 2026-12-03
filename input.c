#include <stdio.h>

int main()
{
    // Integer and float constants
    int num = 10;
    float value = 25.5;

    // Binary, octal and hexadecimal
    int binary_num = 0b101;
    int octal_num = 077;
    int hex_num = 0X12f;

    // Character and string literals
    char ch = 'A';
    printf("Hello World");

    // Operators
    if (num >= 10)
    {
        num++;
        num = num + 20;
    }

    /* Multi-line comment
       Testing comment handling */

    return 0;
}