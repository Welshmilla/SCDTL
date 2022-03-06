/* dtlt_022.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for Julian Day number conversion routines and the Julian 
   and Gregorian date validation functions, showing the difference 
   between leap years according to the Julian calendar rule, and leap 
   years according to the Gregorian calendar rule. 
   
   That is, years evenly divisible by 4 and evenly divisible by 100 ARE
   leap years by the Julian rule, and are NOT leap years by the Gregorian 
   rule.
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   double jd;
   int y, val_j, val_g;
   struct DATE_INFO date;
   
   date.month = 2;
   date.day = 29;
   
   printf ("1.Test of date_to_JD0 function for years divisible by 100.\n\n");
   printf ("------- Date ------   Juln.   Greg.\n");
   printf ("Year    Month   Day   Valid   Valid\n");
   printf ("-----   -----   ---   -----   -----\n\n");
   
   for (y = -4800; y < 4801; y += 100)
       {
       date.year = y;
       jd = date_to_JD0 (&date);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d      %2d    %1d       %1d\n", 
               date.year, date.month, date.day, val_j, val_g);
       }
       
   printf ("\n2.Test of FEB-MAR boundary for years divisible by 100.\n\n");
   printf ("------- Date ------   Juln.   Greg.\n");
   printf ("Year    Month   Day   Valid   Valid   Julian Day\n");
   printf ("-----   -----   ---   -----   -----   ----------\n\n");
   
   for (y = -4800; y < 4801; y += 100)
       {
       date.month = 2;
       date.day = 29;
       date.year = y;
       jd = date_to_JD0 (&date);
       jd -= 1.0;
       date = JD0_to_date (jd);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d      %2d    %1d       %1d     %10.1lf\n", 
               date.year, date.month, date.day, val_j, val_g, jd);
               
       jd += 1.0;
       date = JD0_to_date (jd);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d      %2d    %1d       %1d     %10.1lf\n", 
               date.year, date.month, date.day, val_j, val_g, jd);
               
       jd += 1.0;
       date = JD0_to_date (jd);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d      %2d    %1d       %1d     %10.1lf\n\n", 
               date.year, date.month, date.day, val_j, val_g, jd);        
       }

   printf ("\n\nEnd of test years divisible by 100.\n");
   
   return;       
}
