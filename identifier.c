
#include "header.h"

/* C Keywords */
static const char *keywords[32] =
{
    "int", "float", "char", "double", "signed", "unsigned",
    "long", "short", "volatile", "const", "for", "while",
    "do", "break", "goto", "continue", "if", "else",
    "switch", "case", "default", "auto", "static",
    "register", "extern", "struct", "union", "enum",
    "typedef", "void", "return", "sizeof"
};

/* Keyword or Identifier */
void identifier_keyword(const char *str)
{
    if (keyword(str))
        printf("%-22s : %s\n", "Keyword", str);
    else
        printf("%-22s : %s\n", "Identifier", str);
}

/* Check C Keyword */
int keyword(const char *str)
{
    for (int i = 0; i < 32; i++)
    {
        if (strcmp(keywords[i], str) == 0)
            return 1;
    }

    return 0;
}

/* Check Hexadecimal Number */
int hexadecimal(const char *str)
{
    if (str[0] != '0' ||
        (str[1] != 'x' && str[1] != 'X') ||
        str[2] == '\0')
        return 1;

    for (int i = 2; str[i] != '\0'; i++)
    {
        if (!isxdigit((unsigned char)str[i]))
            return 1;
    }

    return 0;
}

/* Check Binary Number */
int binary(const char *str)
{
    if (str[0] != '0' ||
        (str[1] != 'b' && str[1] != 'B') ||
        str[2] == '\0')
        return 1;

    for (int i = 2; str[i] != '\0'; i++)
    {
        if (str[i] != '0' && str[i] != '1')
            return 1;
    }

    return 0;
}

/* Check Octal Number */
int octal(const char *str)
{
    if (str[0] != '0' || str[1] == '\0')
        return 1;

    for (int i = 1; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '7')
            return 1;
    }

    return 0;
}
