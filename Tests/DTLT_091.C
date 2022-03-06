/* dtlt_091.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test the 'arabic_to_roman ()' numeral conversion routine.
*/

#include <stdio.h>
#include "scdtl_2.h"

void print_1 (int n, char *buff);

void main (void)
{
   char buff [81];
   int n;
   
   printf ("Test of conversion of Arabic to Roman numerals.\n");
   printf ("1. Test of various sample years.\n");
   printf ("Arabic         Roman\n");
   printf ("------   --------------------\n\n");

   print_1 (1884, buff);
   print_1 (1995, buff);
   print_1 (0, buff);
   print_1 (1, buff);
   print_1 (32766, buff);
   print_1 (8888, buff);
   print_1 (1000, buff);
   print_1 (10000, buff);
   print_1 (-73, buff);
   print_1 (101, buff);
   print_1 (1009, buff);   /* a tip of the hat to Donald E. Knuth */

   for (n = 4090; n < 4111; n++)
       print_1 (n, buff);

   printf ("\nEnd of Arabic to Roman conversion test.\n");
   
   return;   
}

/* Auxiliary print routine for main */

void print_1 (int n, char *buff)
{
   arabic_to_roman (n, buff);
   printf ("%6d   %20s\n", n, buff);
   
   return;
}
