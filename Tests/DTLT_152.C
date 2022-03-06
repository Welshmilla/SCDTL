/* dtlt_152.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Tests of the Persian Solar calendar Julian Day conversion routines,
   characterizing the variation in conversion time with date.

   This program demonstrates, in a rough way, the variability of the
   conversion time for the JD#/date inter-conversion routines. The 
   results should be viewed qualitatively, not quantitatively. The 
   actual values for the elapsed times are not as important as the fact 
   that there is an approximate 10X variation, which describes a rough
   'sawtooth' function (graphing conversion time on a Y-axis versus
   date on an X-axis), with local minima at years evenly divisible by
   1000. The values should not be considered to be accurate measures 
   of the conversion times for several reasons:
   
   1. Elapsed times obtained vary with machine. Faster machines will
      accumulate a larger number of counts, and may give somewhat
      better resolution.
   
   2. Elapsed times include overhead from the calling logic and 
      incrementing logic within the loops. These additional amounts
      of time are approximately the same for each date, and contribute
      approximately equally, so their effect on the qualitative results
      is not as objectionable as the effect on the quantitative results.
      
   3. Elapsed time values represent a rough division of an incompletely
      controlled value, somewhere around 1.0, by a loop count. 

   The opportunity afforded by the 'summation of days' method in these
   conversion routines is to study the variation in conversion time. 
   While most conversion routines display variation, it is both more 
   regular and more noticeable in these routines, and can be studied 
   more profitably as a feature of this calendar.

   The 'difftime ()' function is used for this program, since it is 
   defined in ANSI C.
   
   The original code for the Persian Solar calendar was supplied by
   Mr. Hamed Eshraghian. It has been modified for consistency with
   the general SCDTL system.

*/

#include <stdio.h>
#include <time.h>
#include "scdtl_2.h"
#include "persis_2.h" 

void main (void)
{
   double jd, elapsed;
   int year;
   long count;
   time_t t1, t2;
   struct DATE_INFO date;
      
   printf ("Tests of Persian Solar calendar conversion routine timing.\n");
   printf ("\n1. Persian Solar to Julian Day.\n");
   printf ("-Persian Solar-                Conversion time\n");
   printf ("Year  Month Day   Julian Day      (seconds)   \n");
   printf ("----- ----- ---   ----------   ---------------\n\n");

   for (year = 1; year < 2002; year += 50)
       {
       date = make_date (year, 1, 1);
       elapsed = 0.0;
       count = 0L;
       t1 = time (NULL);

/* 
   The loop keeps looking at its watch until at least one full second
   has elapsed, clicking over the loop counter on each pass. When the
   elapsed time is finally greater than 1.0 (the actual value depends 
   on machine speed, the number of bits used for representing 'type
   double', etc.), the elapsed time is divided by the number of counts
   to obtain a rough measure of the loop time, and hence, a rough
   relative measure of the conversion time.
*/
   
       while (elapsed < 1.0)
             {
             jd = persis_date_to_JD0 (&date);
             t2 = time (NULL);
             elapsed = difftime (t2, t1);
             count++;
             }
       
       elapsed /= (double) count;      
       printf ("%5d %5d %3d   %10.1lf   %10.7lf\n", 
               date.year, date.month, date.day, jd, elapsed);
       }

   printf ("\n2. Julian Day to Persian Solar.\n");
   printf ("             -Persian Solar-   Conversion time\n");
   printf ("Julian Day   Year  Month Day      (seconds)   \n");
   printf ("----------   ----- ----- ---   ---------------\n\n");

   for (year = 1; year < 2002; year += 50)
       {
       date = make_date (year, 1, 1);
       jd = persis_date_to_JD0 (&date);
       elapsed = 0.0;
       count = 0L;
       t1 = time (NULL);

/* 
   The timing loop again, same game in the other conversion direction.
*/
   
       while (elapsed < 1.0)
             {
             date = JD0_to_persis_date (jd);
             t2 = time (NULL);
             elapsed = difftime (t2, t1);
             count++;
             }
       
       elapsed /= (double) count;      
       printf ("%10.1lf   %5d %5d %3d   %10.7lf\n", 
               jd, date.year, date.month, date.day, elapsed);
       }

   printf ("\nEnd of Persian Solar calendar timing tests.\n");

   return;
}
