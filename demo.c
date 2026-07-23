#define STR11_IMPL
#include "str11.h"

#include <stdio.h>

int main(void)
{
   String s = string_from_bytes("Hello, world!");
   printf("%.*s\n", STR11_FMT_ARG(s));

   return 0;
}
