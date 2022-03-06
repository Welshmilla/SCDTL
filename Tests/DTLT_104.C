/* dtlt_104.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'dominical_letter ()' function.
   
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void main (void)
{
   char dl [3];
   int y, year;
   int year_array_1 [14] = {1905, 1906, 1901, 1902, 1903, 1909, 1910,
                            1928, 1912, 1924, 1908, 1920, 1904, 1916};
   int year_array_2 [14] = {702, 703, 709, 710, 705, 706, 707,
                            708, 720, 704, 716, 728, 712, 724};

   printf ("1. Test of dominical letter routine - Gregorian dates.\n");
   printf ("Test of letter(s) for selected years.\n");
   printf ("Year          Dominical\n");
   printf ("Type   Year   Letter(s)\n");
   printf ("----   ----   ---------\n\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array_1 [y];
       strcpy (dl, dominical_letter (year));
       printf ("%4d   %4d   %2s\n", (y + 1), year, dl);
       }
       
   printf ("\n2. Test of dominical letter routine - Julian dates.\n");
   printf ("Test of letter(s) for selected years.\n");
   printf ("Year          Dominical\n");
   printf ("Type   Year   Letter(s)\n");
   printf ("----   ----   ---------\n\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array_2 [y];
       strcpy (dl, dominical_letter (year));
       printf ("%4d   %4d   %2s\n", (y + 1), year, dl);
       }

/*
   The Julian calendar repeats with a cycle of 28 years. Thus, years
   101, 129, 157 and 185 all have the same year type. Likewise, since
   25 * 28 = 700, the Julian calendar repeats at a 700-year interval,
   so years 100, 800 and 1500 have the same year type. We may use this
   information to check B.C. dates against almanac data by using the
   700-year offset. Year -100 has the same year type as year 600, since
   600 = 700 + (-100), and so on. The following test checks one cycle
   of 28 years, -100 to -72, and the start of the following cycle. These
   year types match those for the years A.D. 600 through 630.
*/
       
   printf ("\n3. Test of dominical letter routine - Julian B. C. dates.\n");
   printf ("Test of letter(s) for sequential years -100 to -70.\n");
   printf ("Year          Dominical\n");
   printf ("Type   Year   Letter(s)\n");
   printf ("----   ----   ---------\n\n");
   
   for (y = -100; y < -69; y++)
       {
       year = year_type (y);
       strcpy (dl, dominical_letter (y));
       printf ("%4d   %4d   %2s\n", y, year, dl);
       }    

   printf ("\nEnd of dominical letter routine test.\n");
   
   return;
}
