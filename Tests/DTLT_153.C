/* dtlt_153.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Tests of the Persian Solar calendar Julian Day conversion routines,
   characterizing the variation in conversion time with date.

   This test is similar to DTLT_152.C in the sense that it attempts 
   to measure the conversion time of the Persian Solar calendar
   JD#/date converison routines. The method employed in this program
   is different, however. 
   
   This program uses the 'clock ()' function, and looks at the processor
   time required for one conversion. This test therefore is a more
   direct look. It is also more likely to give useless results, since 
   the time resolution of the processor, in terms of CLOCKS_PER_SEC,
   is critical to this test. The 'grain' of the measurement is the 
   reciprocal of that macro value. Any conversion which runs in less time
   is invisible. The actual speed of the processor used to run this test,
   is, therefore, a real issue. Run on a 4.77 MHz PC/XT, this test reports
   values in the range of 0 to 7 clock ticks for single conversions. These
   values are consistent with those reported by DTLT_152.C. Run on a faster
   processor, all values are zero, simply because the processor completes
   the conversion in less time than one clock tick. The DTLT_152.C test
   is independent of processor speed (within some broad limits) and should
   be considered to be more portable than this test.

   The original code for the Persian Solar calendar was supplied by
   Mr. Hamed Eshraghian. It has been modified for consistency with
   the general SCDTL system.

   WARNING: This test uses the 'clock ()' function. This function 
   returns a number which is the best approximation of a given
   implementation to the processor time used by this program since 
   an era which is related to the invocation of this program, but 
   is actually defined by the implementor. In other words, the value
   returned by 'clock ()' is subject to considerable variation,
   which depends largely upon the writer of the compiler.

   The type 'clock_t' is implementor-dependent, and need only be
   an 'arithmetic type'. In some implementations, the processor time
   may not be available, or its value cannot be represented. In this
   case, the 'clock ()' function should return (clock_t) -1, that is,
   the value of '-1', type cast to 'clock_t'. Since 'clock_t' must be
   an arithmetic type, it is possible to perform arithmetic with it.
   Since the choice of the exact type is left to the implementor, it 
   would be wiser not to assume anything about the type. Type casts 
   are a good idea in this situation.
   
*/

#include <stdio.h>
#include <time.h>
#include "scdtl_2.h"
#include "persis_2.h" 

void main (void)
{
   double jd, ticks, seconds;
   int year;
   clock_t t1, t2;
   struct DATE_INFO date;
      
   printf ("Tests of Persian Solar calendar conversion routine timing.\n");

   printf ("\n1. Check implementation values.\n");   
   printf ("The value of CLOCKS_PER_SEC for this system : %ld\n",
           CLOCKS_PER_SEC);
   printf ("The processor time from 'clock ()' is ");
   
   t1 = clock ();
   
   if (t1 == (clock_t) -1)
      printf ("NOT available. Test results are INVALID.\n\n");
   else
      printf ("available.\n");
              
   printf ("\n2. Persian Solar to Julian Day.\n");
   printf ("-Persian Solar-                --  Conversion time ---\n");
   printf ("Year  Month Day   Julian Day     (ticks)    (seconds)\n");
   printf ("----- ----- ---   ----------   ----------   ----------\n\n");

   for (year = 1; year < 2002; year += 50)
       {
       date = make_date (year, 1, 1);
       t1 = clock ();
       jd = persis_date_to_JD0 (&date);
       t2 = clock ();
       ticks = (double) (t2 - t1);  
       seconds = ticks / CLOCKS_PER_SEC;
       printf ("%5d %5d %3d   %10.1lf   %10.7lf   %10.7lf\n", 
               date.year, date.month, date.day, jd, ticks, seconds);
       }

   printf ("\n3. Julian Day to Persian Solar.\n");
   printf ("             -Persian Solar-   -- Conversion time ---\n");
   printf ("Julian Day   Year  Month Day    (ticks)    (seconds)   \n");
   printf ("----------   ----- ----- ---   ---------   ----------\n\n");

   for (year = 1; year < 2002; year += 50)
       {
       date = make_date (year, 1, 1);
       jd = persis_date_to_JD0 (&date);
       t1 = clock ();
       date = JD0_to_persis_date (jd);
       t2 = clock ();
       ticks = (double) (t2 - t1);
       seconds = ticks / CLOCKS_PER_SEC;
       printf ("%10.1lf   %5d %5d %3d   %10.7lf   %10.7lf\n", 
               jd, date.year, date.month, date.day, ticks, seconds);
       }

   printf ("\nEnd of Persian Solar calendar timing tests.\n");

   return;
}
