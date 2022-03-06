/* dtlt_023.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for Julian Day number conversion routines and the Julian 
   and Gregorian date validation functions at the date boundary between 
   the two systems, in October of 1582.
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   double jd;
   int val_j, val_g;
   struct DATE_INFO date;
   
   printf ("Test of validation functions for days in October 1582.\n\n");
   printf ("------- Date ------   Juln.   Greg.\n");
   printf ("Year    Month   Day   Valid   Valid   Julian Day\n");
   printf ("-----   -----   ---   -----   -----   ----------\n\n");
   
   date.year = 1582;
   date.month = 10;
   
   for (date.day = 1; date.day < 32; date.day++)
       {
       jd = date_to_JD0 (&date);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d      %2d    %1d       %1d     %10.1lf\n", 
               date.year, date.month, date.day, val_j, val_g, jd);
       }
       
   printf ("\n\nEnd of date validation test for October 1582.\n");
   
   return;       
}
