/* dtlt_157.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the routines which inter-convert the 12-hour clock and
   24-hour clock time formats.
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   struct TIME_INFO time;
   struct TIME_12 t12;
   
   printf ("Test 1. Convert 24-hour clock to 12-hour clock times.");
   printf ("\n\n");
   printf ("24-hour time      12-hour time\n");
   printf ("Hour Min Sec   Hour Min Sec AM/PM\n");
   printf ("---- --- ---   ---- --- --- -----\n\n");
   
   time.minutes = 0;
   time.seconds = 0;
   
   for (time.hours = 0; time.hours < 24; time.hours++)
       {
       t12 = time_24_to_12 (&time);
       printf ("%4d %3d %3d   %4d %3d %3d   %c\n", 
               time.hours, time.minutes, time.seconds,
               t12.hours, t12.minutes, t12.seconds, t12.ap);
       }

   printf ("\nTest 2. Convert 12-hour A.M. clock to 24-hour clock times.");
   printf ("\n\n");
   printf ("   12-hour time      24-hour time\n");
   printf ("Hour Min Sec AM/PM   Hour Min Sec\n");
   printf ("---- --- --- -----   ---- --- ---\n\n");

   t12.minutes = 0;
   t12.seconds = 0;
   t12.ap = 'A';
   
   for (t12.hours = 1; t12.hours < 13; t12.hours++)
       {
       time = time_12_to_24 (&t12);
       printf ("%4d %3d %3d   %c     %4d %3d %3d\n", 
               t12.hours, t12.minutes, t12.seconds, t12.ap,
               time.hours, time.minutes, time.seconds);
       }
       
   printf ("\nTest 3. Convert 12-hour P.M. clock to 24-hour clock times.");
   printf ("\n\n");
   printf ("   12-hour time      24-hour time\n");
   printf ("Hour Min Sec AM/PM   Hour Min Sec\n");
   printf ("---- --- --- -----   ---- --- ---\n\n");

   t12.minutes = 0;
   t12.seconds = 0;
   t12.ap = 'P';
   
   for (t12.hours = 1; t12.hours < 13; t12.hours++)
       {
       time = time_12_to_24 (&t12);
       printf ("%4d %3d %3d   %c     %4d %3d %3d\n", 
               t12.hours, t12.minutes, t12.seconds, t12.ap,
               time.hours, time.minutes, time.seconds);
       }       

   printf ("\nEnd of 12-hour and 24-hour clock conversion tests.\n");
   
   return;
}
