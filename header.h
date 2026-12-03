
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

/* Global line counter */
extern int line;

/* Function declarations */
int read_fun(const char *filename);

void identifier_keyword(const char *str);

int keyword(const char *str);
int hexadecimal(const char *str);
int binary(const char *str);
int octal(const char *str);

int bracket_pair_matches(char open, char close);

#endif
