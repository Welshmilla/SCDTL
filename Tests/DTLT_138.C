/* dtlt_138.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Round trip test of the Baha'i calendar. This program tests the
   Baha'i calendar date/JD conversion functions, by controlling
   the Julian Day number in a one-up sequential count, performing
   the JD-to-date and date-to-JD conversions and verifying that the
   result is the same as the original JD#, for each JD# over the
   Baha'i date range of (YMD) 1/01/01 to 30923/20/19.
   
   NOTE that 30924 B.E. is the largest possible value for the Baha'i
   year.
   
   NOTE that this test does NOT ensure correct conversion, but it does 
   ensure CONSISTENT conversion in both directions, while primary control 
   over the JD# ensures that the sequence is one-up.
   
   WARNING: This test involves several million JD#'s, so the run time 
   is much longer than for most DTLT series tests. 
   
   Refer to test program DTLT_079.C for more documentation on the Baha'i 
   calendar, and the bulk of the Baha'i calendar tests. This test is an 
   additional test, separated from DTLT_079 due to its run length.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "bahai_2.h"

void main (void)
{
   char *msg1 = "Exhaustive test of Baha'i calendar conversions.";
   char *msg2 = "1. Test of JD# / Baha'i date conversion.";
   char *msg3 = "Range information:";
   char *msg4 = "- Input  -   --- Baha'i Date ---   - Output -";
   char *msg5 = "   JD0       Year    Month   Day      JD0       Difference";
   char *msg6 = "----------   -----   -----   ---   ----------   ----------";
   char *msg7 = "Total errors :";
   char *msg8 = "End of Baha'i calendar round-trip conversion test.";
   char *file = "DTLT_138.TXT";
   double jd, jd2, diff1, diff2;
   FILE *stream;
   long jdl, error, x, beg, end;
   struct DATE_INFO date, beg_date, end_date;

   beg_date.year = 1;
   beg_date.month = 1;
   beg_date.day = 1;
   
   end_date.year = 30923;
   end_date.month = 20;
   end_date.day = 19;
   
   beg = (long) (bahai_date_to_JD0 (&beg_date));
   end = (long) (bahai_date_to_JD0 (&end_date));
   
   stream = fopen (file, "w");
   
   fprintf (stream, "%s\n", msg1);
   fprintf (stream, "%s\n", msg2);
   fprintf (stream, "%s\n", msg3);
   fprintf (stream, "Begin date Year %5d Month %2d Day %2d  JD# %10ld\n",
                     beg_date.year, beg_date.month, beg_date.day, beg);
   fprintf (stream, "End   date Year %5d Month %2d Day %2d  JD# %10ld\n\n",
                     end_date.year, end_date.month, end_date.day, end);
   fprintf (stream, "%s\n", msg4);
   fprintf (stream, "%s\n", msg5);
   fprintf (stream, "%s\n\n", msg6);
     
   diff1 = 0.0;
   diff2 = 0.0;
   error = 0L;
     
   for (jdl = beg; jdl <= end; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_bahai_date (jd);
       jd2 = bahai_date_to_JD0 (&date);
       diff1 = jd - jd2;
       
       if (diff1 != diff2)
          {
          fprintf (stream, "%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
                   jd, date.year, date.month, date.day, jd2, diff1);
          fclose (stream);
          stream = fopen (file, "a");
          diff2 = diff1;
          }
          
       if (diff1 != 0.0)
          error++;
       
       x = long_mod (jd, 10000L);
       
       if (x == 1L)
          printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf   %8ld\n", 
                  jd, date.year, date.month, date.day, jd2, diff1, error);
       }

   fprintf (stream, "\n%s %ld\n", msg7, error);
   fprintf (stream, "\n%s\n", msg8);

   fclose (stream);
          
   printf ("\n%s %ld\n", msg7, error);
   printf ("\n%s\n", msg8);
 
   return;        
}
