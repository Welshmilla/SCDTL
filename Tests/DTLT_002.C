/* dtlt_002.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'days_between_dates' function.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int d;
   double difference;
   struct DATE_INFO d1;
   struct DATE_INFO d2;
   
   printf ("\nTest of days_between_dates function.\n\n");
   printf ("1. Test of Gregorian-Julian calendar interface.\n\n");
   printf ("     Date 1             Date 2        Difference\n");
   printf ("----------------   ----------------   ----------\n\n");

   d2.day = 4;
   d2.month = 10;
   d2.year = 1582;

   d1.month = 10;
   d1.year = 1582;
   
   for (d = 1; d < 32; d++)
       {
       d1.day = d;
       difference = days_between_dates (&d1, &d2);
       printf ("October %2d, 1582   October  4, 1582     %5.2lf\n", 
               d, difference);
       }
       
   printf ("\n2. Test of crossing Gregorian year boundary.\n\n");

   printf ("      Date 1              Date 2        Difference\n");
   printf ("-----------------   -----------------   ----------\n\n");

   d2.day = 31;
   d2.month = 12;
   d2.year = 1999;

   d1.month = 12;
   d1.year = 1999;
   
   for (d = 25; d < 32; d++)
       {
       d1.day = d;
       difference = days_between_dates (&d1, &d2);
       printf ("December %2d, 1999   December 31, 1999     %5.2lf\n", 
               d, difference);
       }

   d1.month = 1;
   d1.year = 2000;
       
   for (d = 1; d < 10; d++)
       {
       d1.day = d;
       difference = days_between_dates (&d1, &d2);
       printf ("January  %2d, 2000   December 31, 1999     %5.2lf\n", 
               d, difference);
       }        
 
   printf ("\n3. Test of crossing B.C. - A.D. boundary.\n\n");

   printf ("      Date 1                Date 2          Difference\n");
   printf ("-------------------   -------------------   ----------\n\n");

   d2.day = 31;
   d2.month = 12;
   d2.year = 0;

   d1.month = 12;
   d1.year = 0;
   
   for (d = 25; d < 32; d++)
       {
       d1.day = d;
       difference = days_between_dates (&d1, &d2);
       printf ("December %2d, 1 B.C.   December 31, 1 B.C.     %5.2lf\n", 
               d, difference);
       }

   d1.month = 1;
   d1.year = 1;
       
   for (d = 1; d < 10; d++)
       {
       d1.day = d;
       difference = days_between_dates (&d1, &d2);
       printf ("January  %2d, A.D. 1   December 31, 1 B.C.     %5.2lf\n", 
               d, difference);
       }
       
   printf ("\n\nEnd of test of days_between_dates function.\n");
       
   return;  
}
