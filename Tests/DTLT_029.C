/* dtlt_029.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of conversions for dates in the Jewish calendar to and from the 
   Julian Day number.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.

   This test duplicates the information on pages 14-215, for the date
   of Rosh Hashanah, and the corresponding date in the Western calendar
   for the years A.M. 5660 to 5670, or A.D. 1899 to 2000.   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   double jd;
   struct DATE_INFO jewish_date, western_date;
   
   printf ("Test of Rosh Hashanah for A.M. 5660 - 5760.\n\n");
   printf ("A.M.                 Western\n");
   printf ("Year   Julian Day   Year Mn Da\n");
   printf ("----   ----------   ---- -- --\n\n");
   
   jewish_date.month = 1;
   jewish_date.day = 1;
   
   for (jewish_date.year = 5660; jewish_date.year < 5761; jewish_date.year++)
       {
       jd = jewish_date_to_JD0 (&jewish_date);
       western_date = JD0_to_date (jd);
       printf ("%4d   %10.1lf   %4d %2d %2d\n",
               jewish_date.year, jd, western_date.year, 
               western_date.month, western_date.day);
       }

   printf ("\nEnd of Jewish calendar Julian Day conversion tests.\n");
   
   return;
}
