/* dtlt_001.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'date_to_JD0' function.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int d;
   double jd;
   struct DATE_INFO date;
   struct DATE_INFO *date_ptr;
   
   date_ptr = &date;
      
   printf ("\nTest of date_to_JD0 function.\n\n");
   printf ("1. Test of Gregorian-Julian calendar interface.\n\n");
   printf ("Calendar date      Julian Day\n");
   printf ("----------------   ----------\n\n");

   date.month = 10;
   date.year = 1582;
   
   for (d = 1; d < 32; d++)
       {
       date.day = d;
       jd = date_to_JD0 (date_ptr);
       printf ("October %2d, 1582   %10.2lf\n", d, jd);
       }
       
   printf ("\n\n2. Test of beginning of Julian Day sequence.\n\n");
   printf ("Year    Month   Day   Julian Day\n");
   printf ("-----   -----   ---   ----------\n\n");

   date.month = 12;
   date.year = -4713;
   
   for (d = 25; d < 32; d++)
       {
       date.day = d;
       jd = date_to_JD0 (date_ptr);
       printf ("%5d   %2d   %2d       %5.2lf\n", 
               date.year, date.month, d, jd);
       }
   
   date.month = 1;
   date.year = -4712;
       
   for (d = 1; d < 10; d++)
       {
       date.day = d;
       jd = date_to_JD0 (date_ptr);
       printf ("%5d   %2d   %2d       %5.2lf\n", 
               date.year, date.month, d, jd);
       }        
       
   printf ("\n\nEnd of test of date_to_JD0 function.\n");
       
   return;  
}
