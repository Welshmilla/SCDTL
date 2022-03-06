/* dtlt_181.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the 'Goddess Lunar Calendar' (GLC).

   This is an exhaustive test of the first 32767 years, using the 
   round-trip scheme of converting the Julian Day number (JD#) to 
   its equivalent date in the GLC, then converting the date back 
   to a JD# and checking for a discrepancy between the two JD#'s. 
   NOTE that this test does NOT ensure correct conversion, but it 
   does ensure CONSISTENT conversion in both directions, while 
   primary control over the JD# ensures that the sequence is one-up.
   
   WARNING: This test involves about 24 million JD#'s, so the run time 
   is much longer than for most DTLT series tests. 
   
   Refer to test program DTLT_180.C for more documentation on the GLC
   calendar, and the bulk of the GLC calendar tests. This test is an
   additional test, separated from DTLT_180 due to its run length.
*/

#include <stdio.h>
#include "dateinfo.h"
#include "glc_2.h"

void main (void)
{
   char *msg1 = "Exhaustive test of Goddess Lunar Calendar conversions.";
   char *msg2 = "\n1. Test of JD# / GLC date conversion.";
   char *msg3 = "Test of JD# 237819 through 24429276.";
   char *msg4 = "- Input  -   Goddess Lunar  Date   - Output -";
   char *msg5 = "   JD0       Year    Month   Day      JD0       Difference";
   char *msg6 = "----------   -----   -----   ---   ----------   ----------";
   double md, md2, diff1, diff2;
   FILE *stream;
   long mdl, error;
   struct DATE_INFO date;

   stream = fopen ("DTLT_181.TXT", "w");
   
   fprintf (stream, "%s\n", msg1);
   fprintf (stream, "%s\n", msg2);
   fprintf (stream, "%s\n", msg3);
   fprintf (stream, "%s\n", msg4);
   fprintf (stream, "%s\n", msg5);
   fprintf (stream, "%s\n\n", msg6);
     
   diff1 = 0.0;
   diff2 = 0.0;
   error = 0L;
     
   for (mdl = 237819L; mdl < 24429277L; mdl++)
       {
       md = (double) mdl;
       date = JD0_to_glc_date (md);
       md2 = glc_date_to_JD0 (&date);
       diff1 = md - md2;
       
       if (diff1 != diff2)
          {
          fprintf (stream, "%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
                   md, date.year, date.month, date.day, md2, diff1);
          fclose (stream);
          stream = fopen ("DTLT_181.TXT", "a");
          diff2 = diff1;
          }
          
       if (diff1 != 0.0)
          error++;
       
       if (mdl % 10000L == 1L)
          printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf   %8ld\n", 
                  md, date.year, date.month, date.day, md2, diff1, error);
       }

   fprintf (stream, "\nTotal errors : %ld\n", error);
   fprintf (stream, "\nEnd of GLC calendar round-trip conversion test.");

   fclose (stream);
          
   printf ("\nTotal errors : %ld\n", error);

   printf ("\nEnd of GLC calendar round-trip conversion test.\n");
 
   return;        
}
