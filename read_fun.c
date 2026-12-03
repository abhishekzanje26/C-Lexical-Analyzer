
#include "header.h"

int line = 1;

int read_fun(const char *filename)
{
    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    char ch;
    char str[256];
    char bracket_stack[256];
    int top = -1;
    int i;

    while ((ch = fgetc(fptr)) != EOF)
    {
        /* Count lines */
        if (ch == '\n')
        {
            line++;
            continue;
        }

        /* Ignore spaces */
        if (isspace((unsigned char)ch))
            continue;

        /* Preprocessor directive */
        if (ch == '#')
        {
            while ((ch = fgetc(fptr)) != EOF && ch != '\n')
                ;

            if (ch == '\n')
                line++;

            continue;
        }

        /* Single line comment */
        if (ch == '/')
        {
            int next = fgetc(fptr);

            if (next == '/')
            {
                while ((ch = fgetc(fptr)) != EOF && ch != '\n')
                    ;

                if (ch == '\n')
                    line++;

                continue;
            }

            if (next == '*')
            {
                int prev = 0;
                int closed = 0;

                while ((ch = fgetc(fptr)) != EOF)
                {
                    if (ch == '\n')
                        line++;

                    if (prev == '*' && ch == '/')
                    {
                        closed = 1;
                        break;
                    }

                    prev = ch;
                }

                if (!closed)
                    printf("Line %d: Error - Unterminated comment\n", line);

                continue;
            }

            if (next != EOF)
                ungetc(next, fptr);

            printf("%-22s : /\n", "Operator");
            continue;
        }

        /* String literal */
        if (ch == '"')
        {
            i = 0;
            str[i++] = ch;
            int closed = 0;

            while ((ch = fgetc(fptr)) != EOF)
            {
                if (ch == '\n')
                    line++;

                if (ch == '\\')
                {
                    if (i < 254)
                        str[i++] = ch;

                    ch = fgetc(fptr);

                    if (ch == EOF)
                        break;

                    if (ch == '\n')
                        line++;

                    if (i < 254)
                        str[i++] = ch;

                    continue;
                }

                if (i < 254)
                    str[i++] = ch;

                if (ch == '"')
                {
                    closed = 1;
                    break;
                }

                if (ch == '\n')
                    break;
            }

            str[i] = '\0';

            if (closed)
                printf("%-22s : %s\n", "String Literal", str);
            else
                printf("Line %d: Error - Unterminated string\n", line);

            continue;
        }

        /* Character literal */
        if (ch == '\'')
        {
            i = 0;
            str[i++] = ch;
            int closed = 0;

            while ((ch = fgetc(fptr)) != EOF)
            {
                if (ch == '\\')
                {
                    if (i < 254)
                        str[i++] = ch;

                    ch = fgetc(fptr);

                    if (ch == EOF)
                        break;

                    if (i < 254)
                        str[i++] = ch;

                    continue;
                }

                if (i < 254)
                    str[i++] = ch;

                if (ch == '\'')
                {
                    closed = 1;
                    break;
                }

                if (ch == '\n')
                {
                    line++;
                    break;
                }
            }

            str[i] = '\0';

            if (closed)
                printf("%-22s : %s\n", "Character Constant", str);
            else
                printf("Line %d: Error - Unterminated character constant\n", line);

            continue;
        }

        /* Identifier or keyword */
        if (isalpha((unsigned char)ch) || ch == '_')
        {
            i = 0;
            str[i++] = ch;

            while ((ch = fgetc(fptr)) != EOF &&
                   (isalnum((unsigned char)ch) || ch == '_'))
            {
                if (i < 254)
                    str[i++] = ch;
            }

            str[i] = '\0';

            if (ch != EOF)
                ungetc(ch, fptr);

            identifier_keyword(str);
            continue;
        }

        /* Numeric constant */
        if (isdigit((unsigned char)ch))
        {
            i = 0;
            str[i++] = ch;
            int is_float = 0;

            while ((ch = fgetc(fptr)) != EOF &&
                   (isalnum((unsigned char)ch) || ch == '.'))
            {
                if (ch == '.')
                    is_float = 1;

                if (i < 254)
                    str[i++] = ch;
            }

            str[i] = '\0';

            if (ch != EOF)
                ungetc(ch, fptr);

            if (str[0] == '0' &&
                (str[1] == 'x' || str[1] == 'X'))
            {
                if (hexadecimal(str) == 0)
                    printf("%-22s : %s\n", "Hexadecimal Constant", str);
                else
                    printf("Line %d: Invalid hexadecimal constant: %s\n", line, str);
            }
            else if (str[0] == '0' &&
                     (str[1] == 'b' || str[1] == 'B'))
            {
                if (binary(str) == 0)
                    printf("%-22s : %s\n", "Binary Constant", str);
                else
                    printf("Line %d: Invalid binary constant: %s\n", line, str);
            }
            else if (is_float)
            {
                printf("%-22s : %s\n", "Float Constant", str);
            }
            else if (str[0] == '0' && str[1] != '\0')
            {
                if (octal(str) == 0)
                    printf("%-22s : %s\n", "Octal Constant", str);
                else
                    printf("Line %d: Invalid octal constant: %s\n", line, str);
            }
            else
            {
                printf("%-22s : %s\n", "Integer Constant", str);
            }

            continue;
        }

        /* Opening brackets */
        if (ch == '(' || ch == '{' || ch == '[')
        {
            if (top < 254)
                bracket_stack[++top] = ch;

            printf("%-22s : %c\n", "Special Character", ch);
            continue;
        }

        /* Closing brackets */
        if (ch == ')' || ch == '}' || ch == ']')
        {
            if (top < 0 ||
                !bracket_pair_matches(bracket_stack[top], ch))
            {
                printf("Line %d: Error - Unmatched bracket: %c\n", line, ch);
            }
            else
            {
                top--;
            }

            printf("%-22s : %c\n", "Special Character", ch);
            continue;
        }

        /* Operators */
        if (strchr("+-*%=!<> &|^~", ch) != NULL)
        {
            char op[3] = {ch, '\0', '\0'};
            int next = fgetc(fptr);

            if (next == '=' ||
                (next == ch && strchr("+-&|<>", ch) != NULL))
            {
                op[1] = next;

                if ((ch == '<' || ch == '>') && next == ch)
                {
                    int third = fgetc(fptr);

                    if (third == '=')
                        op[2] = '=';
                    else if (third != EOF)
                        ungetc(third, fptr);
                }
            }
            else if (next != EOF)
            {
                ungetc(next, fptr);
            }

            printf("%-22s : %s\n", "Operator", op);
            continue;
        }

        /* Other special characters */
        if (strchr(";,.:?", ch) != NULL)
        {
            printf("%-22s : %c\n", "Special Character", ch);
            continue;
        }

        printf("Line %d: Unknown character: %c\n", line, ch);
    }

    /* Check remaining brackets */
    if (top != -1)
        printf("Line %d: Error - Unclosed bracket: %c\n",
               line, bracket_stack[top]);

    fclose(fptr);
    return 0;
}

