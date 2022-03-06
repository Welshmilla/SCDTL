/* dtlt_158.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the routines which inter-convert decimal hours and
   24-hour clock time formats.
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   struct TIME_INFO time, time2;
   double td, increment;
   long il;
   
   printf ("Test 1. Convert time to hours decimal - integer hours.\n\n");
   printf (" Input        Hours      Output\n");
   printf ("Hr Mn Sc     Decimal    Hr Mn Sc\n");
   printf ("-- -- --   ----------   -- -- --\n\n");
   
   time.minutes = 0;
   time.seconds = 0;
   
   for (time.hours = 0; time.hours < 24; time.hours++)
       {
       td = time_to_hours_decimal (&time);
       time2 = hours_decimal_to_time (td);
       printf ("%2d %2d %2d   %10.6lf   %2d %2d %2d\n", 
               time.hours, time.minutes, time.seconds, td,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\nTest 2. Convert time to hours decimal - integer minutes.\n\n");
   printf (" Input        Hours      Output\n");
   printf ("Hr Mn Sc     Decimal    Hr Mn Sc\n");
   printf ("-- -- --   ----------   -- -- --\n\n");
   
   time.hours = 1;
   time.seconds = 0;
   
   for (time.minutes = 0; time.minutes < 60; time.minutes++)
       {
       td = time_to_hours_decimal (&time);
       time2 = hours_decimal_to_time (td);
       printf ("%2d %2d %2d   %10.6lf   %2d %2d %2d\n", 
               time.hours, time.minutes, time.seconds, td,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\nTest 3. Convert time to hours decimal - integer seconds.\n\n");
   printf (" Input        Hours      Output\n");
   printf ("Hr Mn Sc     Decimal    Hr Mn Sc\n");
   printf ("-- -- --   ----------   -- -- --\n\n");
   
   time.hours = 23;
   time.minutes = 59;
   
   for (time.seconds = 0; time.seconds < 60; time.seconds++)
       {
       td = time_to_hours_decimal (&time);
       time2 = hours_decimal_to_time (td);
       printf ("%2d %2d %2d   %10.6lf   %2d %2d %2d\n", 
               time.hours, time.minutes, time.seconds, td,
               time2.hours, time2.minutes, time2.seconds);
       }
       
/* 
   One second is 1/3600 = 0.000278 decimal hours. A value smaller than 
   this represents a fractional second. A series of decimal hour values, 
   incremented by 0.0001 decimal hours, returns a series of 24-hour 
   clock times in which groups of 2 to 3 values are identical.
*/
   
   printf ("\nTest 4. Convert hours decimal - increments of 0.0001 .\n\n");
   printf ("  Hours       Output\n");
   printf (" Decimal     Hr Mn Sc\n");
   printf ("----------   -- -- --\n\n");
   
   for (il = 0L; il < 51L; il++)
       {
       increment = (double) il / 10000.0;
       td = 23.0 + increment;
       time = hours_decimal_to_time (td);
       printf ("%10.6lf   %2d %2d %2d\n", 
               td, time.hours, time.minutes, time.seconds);
       }    

   printf ("\nEnd of time and decimal hour conversion tests.\n");
   
   return;
}
