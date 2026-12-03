
#include "header.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Error: Missing input file.\n");
        printf("Usage: ./lexer <filename>\n");
        return 1;
    }

    if (read_fun(argv[1]) != 0)
    {
        printf("Error: Could not process file '%s'\n", argv[1]);
        return 1;
    }

    return 0;
}

