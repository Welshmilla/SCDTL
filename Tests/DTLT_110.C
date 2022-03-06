/* dtlt_110.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of average execution speed of five functions for Gregorian 
   Easter:
   
   1. easter_gregorian ()
   2. easter_oudin ()
   3. easter_gregorian_meeus ()
   4. easter_gregorian_obeirne_1 () 
   5. easter_gregorian_obeirne_2 ().

*/

#include <stdio.h>
#include <time.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void main (void)
{ 
   char *msg1 = "Test 31184 years - A.D. 1583 to 32766.";
   double diff;
   int year;
   struct DATE_INFO date;
   time_t start_time, end_time;

   printf ("1. Test 'easter_gregorian ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       date = easter_gregorian (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("2. Test 'easter_oudin ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       date = easter_oudin (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("3. Test 'easter_gregorian_meeus ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       date = easter_gregorian_meeus (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);

   printf ("4. Test 'easter_gregorian_obeirne_1 ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       date = easter_gregorian_obeirne_1 (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);

   printf ("5. Test 'easter_gregorian_obeirne_2 ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       date = easter_gregorian_obeirne_2 (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("End of speed test of Gregorian Easter functions.\n");
       
   return;  
}
