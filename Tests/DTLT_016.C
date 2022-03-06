/* dtlt_016.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the experiment described in "Modern Probability Theory and
   Its Applications", by Emanuel Parzen, page 26, regarding the probability
   that the 13th of a month occurs on Friday.

   The results of this program exactly duplicate the results given in
   Parzen.
      
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int year, month, index, sum;
   int table [7];
   double jd;
   struct DATE_INFO date;

   for (index = 0; index < 7; index++)
       table [index] = 0;
    
   for (year = 1601; year < 2001; year++)
       {
       for (month = 1; month < 13; month++)
           {
           date = make_date (year, month, 13);
           jd = date_to_JD0 (&date);
           index = day_of_week_index_JD0 (jd);
           table [index]++;
           }
       }

   printf ("\nOccurrences of the 13th of the Month by Day of the Week\n");
   printf ("In the 400-year Period from A.D. 1601 to A.D. 2000\n\n");
   printf ("Index   Day of Week   Occurrences\n");
   printf ("-----   -----------   -----------\n\n");
   
   sum = 0;
 
   for (index = 0; index < 7; index++)
       {
       sum += table [index];
       printf ("  %d      %9s        %3d\n", 
               index, day_of_week_name (index), table [index]);
       }   
   
   printf ("\nSum : %4d\n", sum);
   
   return;
}
