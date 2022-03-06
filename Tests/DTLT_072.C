/* dtlt_072.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Gathers statistics on the 'iso_week_number' function suggested by 
   letters from Constance Veening and Joao de Magalhaes.

   For 400 years, from A.D. 1601 to A.D. 2000, the program calculates
   the week number for 01 January of the year, and accumulates the number
   of occurrences for weeks 1, 52, 53 and 'unknown' (none of the other 3).
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   int year, week;
   int total, s1, s52, s53, su;
   struct DATE_INFO date;

   printf ("Demo of ISO week number routine.\n");
   printf ("     Statistics on week number for 01 January for\n");
   printf ("     the dates A.D. 1601 to A.D. 2000.\n\n");

   total = 0;
   s1 = 0;
   s52 = 0;
   s53 = 0;
   su = 0;

   for (year = 1601; year < 2001; year++)
       {
       date = make_date (year, 1, 1);
       week = iso_week_number (&date);
       total++;
       
       if (week == 1)
          s1++;
       else
          {
          if (week == 52)
             s52++;
          else
             {
             if (week == 53)
                s53++;
             else
                su++;   
             }   
          }   
       }
   
   printf ("Number of years with 01 January in week.\n\n");
   printf ("Week 1  : %4d\n", s1);
   printf ("Week 52 : %4d\n", s52);
   printf ("Week 53 : %4d\n", s53);
   printf ("Unknown : %4d\n", su);
   printf ("          ----\n");
   printf ("Total   : %4d\n", total);           
              
   printf ("\nEnd of ISO week number statistics demo.\n");
   
   return;
}
