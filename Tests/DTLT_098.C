/* dtlt_098.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_duration_to_double ()' and 'iso_double_to_duration ()'
   functions.
*/

#include <stdio.h>
#include <limits.h>
#include "scdtl_2.h"
#include "iso_2.h"

void print_util_1 (void);
void print_util_2 (int y, int mo, int d, int h, int m, int s);

void main (void)
{
   double diff;
   int i;
   long diff_l;
   struct ISO_DURATION dur2;

   printf ("Test of ISO duration to/from double conversions.\n");
   printf ("1. Test variation of hours from 0 to 23.\n");
   print_util_1 ();

/* In terms of ISO duration, 2 years 9 months 10 days = 1000 days. */

   for (i = 0; i < 24; i++)
       print_util_2 (2, 9, 10, i, 0, 0);   

   printf ("\n2. Test variation of minutes from 0 to 59.\n");
   print_util_1 ();
   
   for (i = 0; i < 60; i++)
       print_util_2 (2, 9, 10, 23, i, 0);
          
   printf ("\n3. Test variation of seconds from 0 to 59.\n");
   print_util_1 ();
   
   for (i = 0; i < 60; i++)
       print_util_2 (2, 9, 10, 23, 59, i);
       
   printf ("\n4. Test negative duration values, hours from 0 to 23.\n");
   print_util_1 ();
   
   for (i = -23; i < 24; i++)
       print_util_2 (-2, -9, -10, i, -30, -50);

   printf ("\n5. Test negative double values, hours from 0 to 23.\n");
   printf ("                  -------Output------\n");
   printf ("                  ---ISO Duration----\n");
   printf ("--Difference---   Year Mo Da Hr Mn Sc\n");
   printf ("---------------   ---- -- -- -- -- --\n\n");
   
   for (diff_l = -55L; diff_l < 56L; diff_l += 11L)
       {
       diff = ((double) diff_l) / 10.0;
       dur2 = iso_double_to_duration (diff);
       printf ("%15.7lf   ", diff);        
       printf ("%4d %2d %2d %2d %2d %2d\n", 
               dur2.date.year, dur2.date.month, dur2.date.day,
               dur2.time.hours, dur2.time.minutes, dur2.time.seconds);        
       }

   printf ("\n6. Test maximum integer values for year.\n");
   print_util_1 ();
   print_util_2 (SHRT_MAX, 11, 29, 23, 59, 59);
   print_util_2 (SHRT_MAX, 11, 29, 24,  0,  0);
   print_util_2 (SHRT_MAX, 11, 29, 23, 59, 60);
   print_util_2 (SHRT_MAX, 11, 30,  0,  0,  0);
   print_util_2 (SHRT_MAX, 12,  0,  0,  0,  0);
              
   printf ("\nEnd of ISO duration to/from double conversions test.\n");
   
   return;
}

void print_util_1 (void)
{
   printf ("--------Input-----------                      ");
   printf ("--------Output------\n");
   printf ("------ISO Duration------                      ");
   printf ("----ISO Duration----\n");
   printf ("Year  Mo Da  Hr  Mn  Sc    ---Difference---   ");
   printf ("Year  Mo Da Hr Mn Sc\n");
   printf ("----- -- --- --- --- ---   ----------------   ");
   printf ("----- -- -- -- -- --\n\n");
   
   return;
}

void print_util_2 (int y, int mo, int d, int h, int m, int s)
{
   double diff;
   struct ISO_DURATION dur1, dur2;

   dur1.date.year = y;
   dur1.date.month = mo;
   dur1.date.day = d;
   dur1.time.hours = h;
   dur1.time.minutes = m;
   dur1.time.seconds = s;   

   diff = iso_duration_to_double (&dur1);
   dur2 = iso_double_to_duration (diff);
   printf ("%5d %2d %3d %3d %3d %3d   ", 
           dur1.date.year, dur1.date.month, dur1.date.day,
           dur1.time.hours, dur1.time.minutes, dur1.time.seconds);
   printf ("%16.7lf   ", diff);        
   printf ("%5d %2d %2d %2d %2d %2d\n", 
           dur2.date.year, dur2.date.month, dur2.date.day,
           dur2.time.hours, dur2.time.minutes, dur2.time.seconds);
           
   return;        
}
