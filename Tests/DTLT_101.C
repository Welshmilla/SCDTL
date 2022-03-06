/* dtlt_101.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Complete round trip test of every second in one day of the 
   'time_to_fraction ()' and 'fraction_to_time ()' functions.

   WARNING. This test examines all 86,400 seconds in one day. This test
   therefore requires more run time than most programs in the DTLT series.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

int time_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);

void main (void)
{
   double frac;
   int h, m, s, status;
   struct TIME_INFO time1, time2;
   
   printf ("\nTest of time_to_fraction and fraction_to_time functions.\n");
   printf ("\n1. Test exception report - input and output not equal.\n");
   printf ("--Input--                      -Output-\n");
   printf ("---Time--                      --Time--\n");
   printf (" Hr Mn Sc      Fraction        Hr Mn Sc\n");
   printf (" -- -- --   ----------------   -- -- --\n\n");

   for (h = 0; h < 24; h++)
       {
       for (m = 0; m < 60; m++)
           {
           for (s = 0; s < 60; s++)
               {
               time1 = make_time (h, m, s);
               frac = time_to_fraction (&time1);
               time2 = fraction_to_time (frac);
               status = time_equal (&time1, &time2);
               
               if (status == 0)
                  printf ("%2d %2d %2d   %16.13lf   %2d %2d %2d\n",
                          time1.hours, time1.minutes, time1.seconds,
                          frac,
                          time2.hours, time2.minutes, time2.seconds);
               }
           }
       }
       
   printf ("\nEnd of test of time_to_fraction and fraction_to_time.\n");
       
   return;  
}

/* time_eq.c

   Utility routine to determine the equality of two times.
   
   INPUTS:
   1. t1, pointer to TIME_INFO structure, containing the first time.
   2. t2, pointer to TIME_INFO structure, containing the second time.
   
   OUTPUTS:
   1. returned by routine, type int, an indicator whether the two times 
      are equal:
      
      0 = the two times ARE NOT equal.
      1 = the two times ARE     equal.
   
   NOTES:
   1. This routine does not validate the input times.

   2. There is no 'order' to the inputs. The routine only tests for 
      equality of the times.
*/

#include "timeinfo.h"

int time_equal (struct TIME_INFO *t1, struct TIME_INFO *t2)
{
   if (t1->hours != t2->hours)
      return (0);
      
   if (t1->minutes != t2->minutes)
      return (0);   
      
   if (t1->seconds != t2->seconds)
      return (0);
      
   return (1);
}
