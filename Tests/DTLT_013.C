/* dtlt_013.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Moladoth Tishri functions for the Jewish calendar.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.
   
*/

#include <stdio.h>
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   int am, yr;
   int total_common_years [19] = {0, 1, 2, 2, 3, 4, 4, 5, 5, 6, 
                                  7, 7, 8, 9, 9, 10, 11, 11, 12};
                                  
   int total_leap_years [19] = {0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 
                                3, 4, 4, 4, 5, 5, 5, 6, 6};
                                
   struct LUNATION tm, temp_12, temp_13, luna_12, luna_13;
   
   
   printf ("Tests of Jewish calendar functions.\n\n");
   
/* Duplicates table 17.I. in Spier, page 222. */

   printf ("1. Test of Moladoth Tishri of first year in each moon cycle\n");
   printf ("   of the twentieth century.\n\n");   
   printf ("A.M. Year  Weeks   Days   Hours   Halakim\n");
   printf ("---------  -----   ----   -----   -------\n\n");
   
   for (am = 5644; am < 5759; am += 19)
       {
       tm = molad_tishri (am);
       printf ("   %4d    %5d     %02d      %02d      %04d\n",
               am, tm.weeks, tm.days, tm.hours, tm.halakim); 
       }

/* Duplicates table 17.III in Spier, page 222. */
 
   printf ("\n2. Test of Supplements added to Molad Tishri of first\n");
   printf ("   year of any cycle.\n\n");
   printf ("Cycle Yr.  Weeks   Days   Hours   Halakim   Leap Year\n");
   printf ("---------  -----   ----   -----   -------   ---------\n\n");
   
   luna_12 = make_lunation (0, 4, 8, 876);
   luna_13 = make_lunation (0, 5, 21, 589);
   
   for (yr = 1; yr < 20; yr++)
       {
       temp_12 = multiply_lunation (total_common_years [yr - 1], &luna_12);
       temp_13 = multiply_lunation (total_leap_years [yr - 1], &luna_13);
       tm = add_lunations (&temp_12, &temp_13);
       printf ("   %4d    %5d     %02d      %02d      %04d      %d\n",
               yr, tm.weeks, tm.days, tm.hours, tm.halakim, 
               jewish_leap_year (yr)); 
       }

/* Duplicates table 17.II in Spier, page 222. */
   
   printf ("\n3. Test of Moladoth Tishri of all 19 years of the\n");
   printf ("   301st moon cycle.\n\n");
   printf ("A.M. Year  Weeks   Days   Hours   Halakim   Leap Year\n");
   printf ("---------  -----   ----   -----   -------   ---------\n\n");
   
   for (am = 5701; am < 5720; am++)
       {
       tm = molad_tishri (am);
       printf ("   %4d    %5d     %02d      %02d      %04d      %d\n",
               am, tm.weeks, tm.days, tm.hours, tm.halakim,
               jewish_leap_year (am)); 
       }

   printf ("\nEnd of Jewish calendar Moladoth Tishri tests.\n");
   
   return;
}
