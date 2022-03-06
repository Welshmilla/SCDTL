/* dtlt_030.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of conversions for dates in the Jewish calendar to and from the 
   Julian Day number.

   References are to 'Elements of the Jewish and Muhammadan Calendars',
   Sherrard Beaumont Burnaby, London, George Bell & Sons, 1901.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   double jd;
   int length;
   struct DATE_INFO jewish_date, western_date;

/* This test repeats the dates given in Burnaby, pages 129-135. */
   
   printf ("Test of Rosh Hashanah for A.M. 5609 - 5663.\n\n");
   printf ("A.M.                 Western\n");
   printf ("Year   Julian Day   Year Mn Da   Length\n");
   printf ("----   ----------   ---- -- --   ------\n\n");
   
   jewish_date.month = 1;
   jewish_date.day = 1;
   
   for (jewish_date.year = 5609; jewish_date.year < 5664; jewish_date.year++)
       {
       jd = jewish_date_to_JD0 (&jewish_date);
       western_date = JD0_to_date (jd);
       length = length_of_year (jewish_date.year);
       printf ("%4d   %10.1lf   %4d %2d %2d   %6d\n",
               jewish_date.year, jd, western_date.year, 
               western_date.month, western_date.day, length);
       }

   printf ("\nEnd of Jewish calendar Julian Day conversion tests.\n");
   
   return;
}
