
#include "header.h"

/* Check whether opening and closing brackets match */
int bracket_pair_matches(char open, char close)
{
    if (open == '(' && close == ')')
        return 1;

    if (open == '{' && close == '}')
        return 1;

    if (open == '[' && close == ']')
        return 1;

    return 0;
}
