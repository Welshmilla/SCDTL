/* dtlt_106.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'golden_number ()' function.
   
*/

#include <stdio.h>
#include "scdtl_4.h"

void main (void)
{
   int year, g;

   printf ("1. Test of golden number routine - Gregorian dates.\n");
   printf ("Test for sequential years 1900 to 1940.\n");
   printf ("       Golden\n");
   printf ("Year   Number\n");
   printf ("----   ------\n\n");
   
   for (year = 1900; year < 1941; year++)
       {
       g = golden_number (year);
       printf ("%4d   %2d\n", year, g);
       }
       
   printf ("\n2. Test of golden number routine - Julian dates.\n");
   printf ("Test for sequential years 703 to 743.\n");
   printf ("       Golden\n");
   printf ("Year   Number\n");
   printf ("----   ------\n\n");
   
   for (year = 703; year < 744; year++)
       {
       g = golden_number (year);
       printf ("%4d   %2d\n", year, g);
       }

   printf ("\n3. Test of golden number routine across B.C. boundary.\n");
   printf ("Test for sequential years -25 to +25.\n");
   printf ("       Golden\n");
   printf ("Year   Number\n");
   printf ("----   ------\n\n");
   
   for (year = -25; year < 26; year++)
       {
       g = golden_number (year);
       printf ("%4d   %2d\n", year, g);
       }    

   printf ("\nEnd of golden number routine test.\n");
   
   return;
}
