/* dtlt_111.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of average execution speed of two functions for Julian 
   Easter:
   
   1. easter_julian ()
   2. easter_julian_meeus ()

*/

#include <stdio.h>
#include <time.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void main (void)
{ 
   char *msg1 = "Test 1582 years - A.D. 1 to 1582.";
   double diff;
   int year;
   struct DATE_INFO date;
   time_t start_time, end_time;

   printf ("1. Test 'easter_julian ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1; year < 1583; year++)
       date = easter_julian (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("2. Test 'easter_julian_meeus ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1; year < 1583; year++)
       date = easter_julian_meeus (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("End of speed test of Julian Easter functions.\n");
       
   return;  
}
