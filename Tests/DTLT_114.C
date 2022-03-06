/* dtlt_114.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of a possible Martian calendar.

   This is an exhaustive test of the first 32767 years, using the 
   round-trip scheme of converting the Martian Day number (MD#, 
   analogous to the Julian Day number) to its equivalent date in the 
   Martian calendar, then converting the date back to a MD# and checking
   for a discrepancy between the two MD#'s. NOTE that this test does NOT
   ensure correct conversion, but it does ensure CONSISTENT conversion
   in both directions, while primary control over the MD# ensures that
   the sequence is one-up.
   
   WARNING: This test involves about 22 million MD#'s, so the run time 
   is much longer than for most DTLT series tests. 
   
   Refer to test program DTLT_113.C for more documentation on the Martian
   calendar, and the bulk of the Martian calendar tests. This test is an
   additional test, separated from DTLT_113 due to its run length.
*/

#include <stdio.h>
#include "mars_2.h"

void main (void)
{
   char *msg1 = "Exhaustive test of Martian calendar conversions.";
   char *msg2 = "\n1. Test of MD# / Martian date conversion.";
   char *msg3 = "Test of MD# 1 through 21908000.";
   char *msg4 = "- Input  -   -- Martian Date ---   - Output -";
   char *msg5 = "   MD0       Year    Month   Day      MD0       Difference";
   char *msg6 = "----------   -----   -----   ---   ----------   ----------";
   double md, md2, diff1, diff2;
   FILE *stream;
   long mdl, error, x;
   struct DATE_INFO date;

   stream = fopen ("DTLT_114.TXT", "w");
   
   fprintf (stream, "%s\n", msg1);
   fprintf (stream, "%s\n", msg2);
   fprintf (stream, "%s\n", msg3);
   fprintf (stream, "%s\n", msg4);
   fprintf (stream, "%s\n", msg5);
   fprintf (stream, "%s\n\n", msg6);
     
   diff1 = 0.0;
   diff2 = 0.0;
   error = 0L;
     
   for (mdl = 1L; mdl < 21908001L; mdl++)
       {
       md = (double) mdl;
       date = MD0_to_martian_date (md);
       md2 = martian_date_to_MD0 (&date);
       diff1 = md - md2;
       
       if (diff1 != diff2)
          {
          fprintf (stream, "%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
                   md, date.year, date.month, date.day, md2, diff1);
          fclose (stream);
          stream = fopen ("DTLT_114.TXT", "a");
          diff2 = diff1;
          }
          
       if (diff1 != 0.0)
          error++;
       
       x = long_mod (md, 10000L);
       
       if (x == 1L)
          printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf   %8ld\n", 
                  md, date.year, date.month, date.day, md2, diff1, error);
       }

   fprintf (stream, "\nTotal errors : %ld\n", error);
   fprintf (stream, "\nEnd of Martian calendar round-trip conversion test.");

   fclose (stream);
          
   printf ("\nTotal errors : %ld\n", error);

   printf ("\nEnd of Martian calendar round-trip conversion test.\n");
 
   return;        
}
