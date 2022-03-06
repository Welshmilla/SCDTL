
/* dtlt_167.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the Jalali calendar.

   This is an exhaustive test of the first 32767 years, using the 
   round-trip scheme of converting the Julian Day number (JD#) to its 
   equivalent date in the Jalali calendar, then converting the date 
   back to a JD# and checking for a discrepancy between the two JD#'s. 
   NOTE that this test does NOT ensure correct conversion, but it 
   does ensure CONSISTENT conversion in both directions, while 
   primary control over the JD# ensures that the sequence is one-up.
   
   WARNING: This test involves about 12 million JD#'s, so the run time 
   is much longer than for most DTLT series tests. 
   
   Refer to test program DTLT_166.C for more documentation on the Jalali
   calendar, and the bulk of the Jalali calendar tests. This test is an
   additional test, separated from DTLT_166 due to its run length.
   
   The first date representable in the Jalali calendar is 1/1/1 in YMD 
   format, or JD# 1948320 (18 March 622 A.D.). The last date representable 
   in the Jalali calendar is 32767/12/29, in YMD format, which is JD# 
   13916218. The year of the equivalent Gregorian date exceeds INT_MAX.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jalali_2.h"

void main (void)
{
   char *msg1 = "Exhaustive test of Jalali calendar conversions.";
   char *msg2 = "\n1. Test of JD# / Jalali date conversion.";
   char *msg3 = "Test of JD# 1948320 through 13916218.";
   char *msg4 = "- Input  -   -- Jalali Date ---    - Output -";
   char *msg5 = "   JD0       Year    Month   Day      JD0       Difference";
   char *msg6 = "----------   -----   -----   ---   ----------   ----------";
   double jd, jd2, diff1, diff2;
   FILE *stream;
   long jdl, error, x;
   struct DATE_INFO date;

   stream = fopen ("DTLT_167.TXT", "w");
   
   fprintf (stream, "%s\n", msg1);
   fprintf (stream, "%s\n", msg2);
   fprintf (stream, "%s\n", msg3);
   fprintf (stream, "%s\n", msg4);
   fprintf (stream, "%s\n", msg5);
   fprintf (stream, "%s\n\n", msg6);
     
   diff1 = 0.0;
   diff2 = 0.0;
   error = 0L;
     
   for (jdl = 1948320L; jdl < 13916219L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_jalali_date (jd);
       jd2 = jalali_date_to_JD0 (&date);
       diff1 = jd - jd2;
       
       if (diff1 != diff2)
          {
          fprintf (stream, "%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
                   jd, date.year, date.month, date.day, jd2, diff1);
          fclose (stream);
          stream = fopen ("DTLT_167.TXT", "a");
          diff2 = diff1;
          }
          
       if (diff1 != 0.0)
          error++;
       
       x = long_mod (jd, 10000L);
       
       if (x == 1L)
          printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf   %8ld\n", 
                  jd, date.year, date.month, date.day, jd2, diff1, error);
       }

   fprintf (stream, "\nTotal errors : %ld\n", error);
   fprintf (stream, "\nEnd of Jalali calendar round-trip conversion test.");

   fclose (stream);
          
   printf ("\nTotal errors : %ld\n", error);

   printf ("\nEnd of Jalali calendar round-trip conversion test.\n");
 
   return;        
}
