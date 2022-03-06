/* dtlt_028.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of month name and days-in-month functions for Jewish calendar.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.
   
*/

#include <stdio.h>
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   int am, length, month, last_month;
   
   printf ("Tests of Jewish calendar month name and length functions.\n\n");
   
   printf ("\n1. Test of Jewish month names and month lengths.\n\n");
   printf ("A.M. Year   Month   Month Name   Days in Month\n");
   printf ("---------   -----   ----------   -------------\n\n");
   
   for (am = 5701; am < 5720; am++)
       {
       if (jewish_leap_year (am))
          last_month = 14;
       else
          last_month = 13;
             
       for (month = 1; month < last_month; month++)
           {
           length = jewish_days_in_month (am, month);
           printf ("   %4d       %2d    %10s       %2d\n",
                   am, month, jewish_month_name (am, month), length);
           }
           
       printf ("\n");    
       }
         
   printf ("\nEnd of Jewish calendar tests.\n");
   
   return;
}
