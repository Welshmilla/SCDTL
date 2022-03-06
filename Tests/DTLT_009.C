/* dtlt_009.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'date N days before/after a date' functions.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int d;
   double difference;
   struct DATE_INFO d1;
   struct DATE_INFO d2;
   
   printf ("\nTest of date_N_days_after_date function.\n\n");
   printf ("1. Test of Gregorian-Julian calendar interface.\n\n");
   printf ("------ Date ------   Number    --- Date after ---\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 4;
   d1.month = 10;
   d1.year = 1582;

   for (d = -5; d < 6; d++)
       {
       difference = (double) d;
       d2 = date_N_days_after_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }
       
   printf ("\n2. Test of crossing Gregorian year boundary.\n\n");
   printf ("------ Date ------   Number    --- Date after ---\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 1;
   d1.month = 1;
   d1.year = 2000;

   for (d = -5; d < 6; d++)
       {
       difference = (double) d;
       d2 = date_N_days_after_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }
 
   printf ("\n3. Test of crossing B.C. - A.D. boundary.\n\n");
   printf ("------ Date ------   Number    --- Date after ---\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 1;
   d1.month = 1;
   d1.year = 1;

   for (d = -5; d < 6; d++)
       {
       difference = (double) d;
       d2 = date_N_days_after_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }
       
   printf ("\n4. Test of fractional N days.\n\n");
   printf ("------ Date ------   Number    --- Date after ---\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 1;
   d1.month = 1;
   d1.year = 1999;

   for (d = -17; d < 18; d++)
       {
       difference = ((double) d) / 10;
       d2 = date_N_days_after_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }    
       
   printf ("\nTest of date_N_days_before_date function.\n\n");
   printf ("1. Test of Gregorian-Julian calendar interface.\n\n");
   printf ("------ Date ------   Number    --- Date before --\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 4;
   d1.month = 10;
   d1.year = 1582;

   for (d = -5; d < 6; d++)
       {
       difference = (double) d;
       d2 = date_N_days_before_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }
       
   printf ("\n2. Test of crossing Gregorian year boundary.\n\n");
   printf ("------ Date ------   Number    --- Date before --\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 1;
   d1.month = 1;
   d1.year = 2000;

   for (d = -5; d < 6; d++)
       {
       difference = (double) d;
       d2 = date_N_days_before_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }
 
   printf ("\n3. Test of crossing B.C. - A.D. boundary.\n\n");
   printf ("------ Date ------   Number    --- Date before --\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 1;
   d1.month = 1;
   d1.year = 1;

   for (d = -5; d < 6; d++)
       {
       difference = (double) d;
       d2 = date_N_days_before_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }
       
   printf ("\n4. Test of fractional N days.\n\n");
   printf ("------ Date ------   Number    --- Date before --\n");
   printf ("Year   Month   Day   of days   Year   Month   Day\n");
   printf ("----   -----   ---   -------   ----   -----   ---\n\n");

   d1.day = 1;
   d1.month = 1;
   d1.year = 2000;

   for (d = -17; d < 18; d++)
       {
       difference = ((double) d) / 10;
       d2 = date_N_days_before_date (difference, &d1);
       printf ("%4d    %2d      %2d    %5.2lf    %4d    %2d      %2d\n",
               d1.year, d1.month, d1.day, difference, 
               d2.year, d2.month, d2.day
              ); 
       }      
       
   printf ("\nEnd of test of date N days before/after date functions.\n");
       
   return;  
}
