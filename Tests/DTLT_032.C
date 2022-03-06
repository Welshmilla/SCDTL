/* dtlt_032.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of conversions for dates in the Jewish calendar to the 
   Julian Day number.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.

   This test duplicates the information on pages 14-215, for the 
   calendars for one example year for each of the 14 'types' of year
   (or 'Kebioth'), as listed in Spier, page 221. These are:
   
                  First day of           First Day of
   Year   Kebiya  Rosh Hashanah  Length    Passover
   ----   ------  -------------  ------  ------------
   5726     A     Monday         353     Tuesday
   5737     B     Sabbath        353     Sunday
   5735     C     Tuesday        354     Thursday
   5728     D     Thursday       354     Sabbath
   5729     E     Monday         355     Thursday
   5734     F     Thursday       355     Sunday
   5723     G     Sabbath        355     Tuesday
   
   5722     A'    Monday         383     Thursday
   5714     B'    Thursday       383     Sunday
   5730     C'    Sabbath        383     Tuesday
   5738     D'    Tuesday        384     Sabbath
   5725     E'    Monday         385     Sabbath
   5727     F'    Thursday       385     Tuesday
   5736     G'    Sabbath        385     Thursday
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

/* Code starts */

void print_util_1 (struct DATE_INFO *date);
void print_util_2 (int am);

void main (void)
{
   printf ("Test of complete calendars for the 14 Kebioth.\n");
   printf ("-- Jewish Date -   Western Date\n");
   printf ("Year -Month-- Da   Year Mo Da\n");
   printf ("---- -------- --   ---- -- --\n\n");

   print_util_2 (5726);
   print_util_2 (5737);
   print_util_2 (5735);
   print_util_2 (5728);
   print_util_2 (5729);
   print_util_2 (5734);
   print_util_2 (5723);
   print_util_2 (5722);
   print_util_2 (5714);
   print_util_2 (5730);
   print_util_2 (5738);
   print_util_2 (5725);
   print_util_2 (5727);
   print_util_2 (5736);

   printf ("\nEnd of 14 complete Jewish calendar tests.\n");
   
   return;
}

void print_util_2 (int am)
{
   int m, d, end_month, end_day;
   struct DATE_INFO date;
   
   if (jewish_leap_year (am))
      end_month = 14;
   else
      end_month = 13;
      
   for (m = 1; m < end_month; m++)
       {
       end_day = jewish_days_in_month (am, m) + 1;
       
       for (d = 1; d < end_day; d++)
           {
           date = make_date (am, m, d);
           print_util_1 (&date);
           }
       }
   
   printf ("\n");
   
   return;             
}

void print_util_1 (struct DATE_INFO *date)
{
   int y, m, d;
   double jd;
   struct DATE_INFO wdate;
   
   y = date->year;
   m = date->month;
   d = date->day;
   
   jd = jewish_date_to_JD0 (date);
   wdate = JD0_to_date (jd);
   
   printf ("%4d %8s %2d   %4d %2d %2d\n",
           y, jewish_month_name (y, m), d, 
           wdate.year, wdate.month, wdate.day);
           
   return;  
}
