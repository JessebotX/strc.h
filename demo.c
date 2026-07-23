#define STRC_IMPL
#include "strc.h"

#include <stdio.h>

int main(void)
{
   String s = string_from_bytes("Hello, world!");
   printf("%.*s\n", STRC_FMT_ARG(s));

   return 0;
}
