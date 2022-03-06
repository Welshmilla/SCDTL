/* dtlt_007.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'time_to_DOS_time' and 'DOS_time_to_time' functions.
   
*/

#include <stdio.h>
#include "scdtl_3.h"

void main (void)
{
   int s;
   unsigned int time_compressed;
   struct TIME_INFO time_in;
   struct TIME_INFO time_out;
   
   printf ("\nTest of time_to_DOS_time and DOS_time_to_time functions.\n\n");
   printf ("------ Time ------    --- DOS time ----   - Converted time -\n");
   printf ("Hour   Mins    Sec    Decimal     Hex     Hour   Mins    Sec\n");
   printf ("----   -----   ---    -------   -------   ----   -----   ---\n\n");

   time_in.hours = 23;
   time_in.minutes = 59;
   
   for (s = 50; s < 60; s++)
       {
       time_in.seconds = s;
       time_compressed = time_to_DOS_time (&time_in);
       time_out = DOS_time_to_time (time_compressed);
       printf ("%2d      %2d      %2d   ", 
               time_in.hours, time_in.minutes, time_in.seconds);
       printf (" %5u       %4X     %2d      %2d     %2d\n",
               time_compressed, time_compressed, 
               time_out.hours, time_out.minutes, time_out.seconds);
       }
       
   time_in.hours = 0;
   time_in.minutes = 0;
   
   for (s = 0; s < 12; s++)
       {
       time_in.seconds = s;
       time_compressed = time_to_DOS_time (&time_in);
       time_out = DOS_time_to_time (time_compressed);
       printf ("%2d      %2d      %2d   ", 
               time_in.hours, time_in.minutes, time_in.seconds);
       printf (" %5u       %4X     %2d      %2d     %2d\n",
               time_compressed, time_compressed, 
               time_out.hours, time_out.minutes, time_out.seconds);
       }   
   
   printf ("\nEnd of test of DOS_time-time conversion functions.\n");
       
   return;  
}
