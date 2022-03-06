/* dtlt_112.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of average execution speed of three functions for Gregorian 
   epact:
   
   1. epact_gregorian ()
   2. epact_gregorian_obeirne_1 () 
   3. epact_gregorian_obeirne_2 ().

*/

#include <stdio.h>
#include <time.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void main (void)
{ 
   char *msg1 = "Test 31184 years - A.D. 1583 to 32766.";
   double diff;
   int year, epact;
   time_t start_time, end_time;

   printf ("1. Test 'epact_gregorian ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       epact = epact_gregorian (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("2. Test 'epact_gregorian_obeirne_1 ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       epact = epact_gregorian_obeirne_1 (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);
   
   printf ("3. Test 'epact_gregorian_obeirne_2 ()' routine.\n");
   printf ("%s\n", msg1);
   start_time = time (NULL);
      
   for (year = 1583; year < 32766; year++)
       epact = epact_gregorian_obeirne_2 (year);

   end_time = time (NULL);
   diff = difftime (end_time, start_time);
   printf ("Elapsed time :  %lf seconds.\n\n", diff);

   printf ("End of speed test of Gregorian epact functions.\n");
       
   return;  
}
