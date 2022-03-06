/* dtlt_156.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of drift in the position of Nisan 15 (Passover) in the Jewish 
   calendar, compared to the corresponding Western (proleptic Gregorian 
   or Julian) calendar dates.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.

   Tests 2 and 3 reproduce 'Table V' and 'Table W', respectively, from 
   Spier, page 228.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_6.h"
#include "jewish_2.h"

void main (void)
{
   double jd1, jd2, delta;
   struct DATE_INFO jwd, grd1, grd2;
   
   printf ("1. Test of Passover date for A.M. 1000 - 31000.\n\n");
   printf ("- Jewish --   -Gregorian-    Days after\n");
   printf ("Year  Mo Da   Year  Mo Da    21 March \n");
   printf ("----- -- --   ----- -- --   ----------\n\n");
   
   jwd.day = 15;
   grd2.month = 3;
   grd2.day = 21;
   
   for (jwd.year = 1000; jwd.year < 31001; jwd.year += 1000)
       {
       if (jewish_leap_year (jwd.year))
          jwd.month = 8;
       else
          jwd.month = 7;
             
       jd1 = jewish_date_to_JD0 (&jwd);
       grd1 = JD0_to_gregorian_proleptic (jd1);
       grd2.year = grd1.year;
       jd2 = gregorian_proleptic_to_JD0 (&grd2);
       delta = jd1 - jd2;
       printf ("%5d %2d %2d   %5d %2d %2d   %10.1lf\n",
               jwd.year, jwd.month, jwd.day, 
               grd1.year, grd1.month, grd1.day, delta);
       }

/* 'Table V', Spier, page 228 */

   printf ("\n2. Test Gregorian date of Passover, A.M. 5701-5719.\n");
   printf (" Year\n");
   printf ("of the   Civil   Hebrew    Date of\n");
   printf ("Cycle     Year    Year    Nisan 15\n");
   printf ("------   -----   ------   --------\n\n");
   
   jwd.day = 15;
   
   for (jwd.year = 5701; jwd.year < 5720; jwd.year++)
       {
       if (jewish_leap_year (jwd.year))
          jwd.month = 8;
       else
          jwd.month = 7;
             
       jd1 = jewish_date_to_JD0 (&jwd);
       grd1 = JD0_to_gregorian_proleptic (jd1);
       printf ("%4d ", (jwd.year - 5700));
       
       if (jewish_leap_year (jwd.year))
          printf ("*");
       else
          printf (" ");
             
       printf ("   %5d   %6d   %s %d\n", grd1.year, jwd.year,
               month_name (grd1.month), grd1.day);
       }
       
/* 'Table W', Spier, page 228 */

   printf ("\n3. Test Western date of Passover, A.M. 4694-4712.\n");
   printf ("                          Date of    Date of\n");
   printf (" Year                     Nisan 15   Nisan 15\n");
   printf ("of the   Civil   Hebrew   Julian     Gregorian\n");
   printf ("Cycle     Year    Year    Calendar   Calendar\n");
   printf ("------   -----   ------   --------   ---------\n\n");
   
   jwd.day = 15;
   
   for (jwd.year = 4694; jwd.year < 4713; jwd.year++)
       {
       if (jewish_leap_year (jwd.year))
          jwd.month = 8;
       else
          jwd.month = 7;
             
       jd1 = jewish_date_to_JD0 (&jwd);
       grd1 = JD0_to_gregorian_proleptic (jd1);
       grd2 = JD0_to_julian_proleptic (jd1);
       printf ("%4d ", (jwd.year - 4693));
       
       if (jewish_leap_year (jwd.year))
          printf ("*");
       else
          printf (" ");
             
       printf ("   %5d   %6d   %5s %2d   %5s %2d\n", 
               grd1.year, jwd.year, month_name (grd2.month), grd2.day,
               month_name (grd1.month), grd1.day);
       }    

   printf ("\nEnd of Jewish calendar Passover date tests.\n");
   
   return;
}
