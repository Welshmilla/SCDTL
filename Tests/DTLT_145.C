/* dtlt_145.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the Jewish calendar 'bar_mitzvah ()' function.
   
   Rules are those given in "The Comprehensive Hebrew Calendar", 
   Arthur Spier, Behrman House, Inc., New York, 1952, pages 4 - 7.

   The years used for testing are selected sample years of the 14
   'types' of year, or 'Kebioth'. This test selects each one of the
   Kebioth, and tests the function for each month of each selected 
   year, for days 1, 15 and the last day of the month. This last case 
   exercises the exception logic for Heshvan, Kislev and Adar I.
   Two additional test cases from Spier are also examined.
   
   The kebioth are:
   
   Year   Type  Common/leap  Regular/defective/excessive
   ----   ----  -----------  ---------------------------
   
   5726    1    Common       Defective
   5737    2    Common       Defective
   5735    3    Common       Regular
   5728    4    Common       Regular
   5729    5    Common       Excessive
   5734    6    Common       Excessive
   5723    7    Common       Excessive
   
   5722    8    Leap         Defective
   5714    9    Leap         Defective
   5730    10   Leap         Defective
   5738    11   Leap         Regular
   5725    12   Leap         Excessive
   5727    13   Leap         Excessive
   5736    14   Leap         Excessive
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

struct DATE_INFO bar_mitzvah (struct DATE_INFO *birthday);
void print_util (int o_yr, int mo, int da);

void main (void)
{
   double jd;
   int i, year, month;
   int tab1 [7] = {5726, 5737, 5735, 5728, 5729, 5734, 5723};
   int tab2 [7] = {5722, 5714, 5730, 5738, 5725, 5727, 5736};
   struct DATE_INFO date1, date2;

   printf ("\nTest of Jewish calendar bar mitzvah function.\n\n");
   printf ("              Original                  ");
   printf ("                Bar\n");
   printf ("------------- Birthday --------------   ");
   printf ("------------- Mitzvah  --------------\n");
   printf ("----  Jewish ----  ---- Western -----   ");
   printf ("----  Jewish ----  ---- Western -----\n");
   printf ("Year   Month  Day  Year  Month    Day   ");
   printf ("Year   Month  Day  Year  Month    Day\n");
   printf ("---- -------- ---  ---- --------- ---   ");
   printf ("---- -------- ---  ---- --------- ---\n\n");
   
/* Common years */
   
   for (i = 0; i < 7; i++)
       {
       year = tab1 [i];
       
       for (month = 1; month < 13; month++)
           {
           print_util (year, month, 1);
           print_util (year, month, 15);
           print_util (year, month, jewish_days_in_month (year, month));
           }
       }
       
/* Leap years */
   
   for (i = 0; i < 7; i++)
       {
       year = tab2 [i];
       
       for (month = 1; month < 14; month++)
           {
           print_util (year, month, 1);
           print_util (year, month, 15);
           print_util (year, month, jewish_days_in_month (year, month));
           }
       }       
          
/* 
   Spier test cases, page 5.
   
   Case 1. 4 August 1945 = 25 Ab 5705. 25 Ab 5718 = 11 August 1958.
           Following Sabbath = 30 Ab 5718 = 16 August 1958.
           
   Case 2. Birthday 1 is 6 March 1943, bar mitzvah on 17 March 1956.
           Birthday 2 is 8 March 1943, bar mitzvah on 18 February 1956.        
*/

   date1 = make_date (1945, MONTH_AUGUST, 4);
   jd = date_to_JD0 (&date1);
   date2 = JD0_to_jewish_date (jd);
   print_util (date2.year, date2.month, date2.day);
        
   date1 = make_date (1943, MONTH_MARCH, 6);
   jd = date_to_JD0 (&date1);
   date2 = JD0_to_jewish_date (jd);
   print_util (date2.year, date2.month, date2.day);
   
   date1 = make_date (1943, MONTH_MARCH, 8);
   jd = date_to_JD0 (&date1);
   date2 = JD0_to_jewish_date (jd);
   print_util (date2.year, date2.month, date2.day);
                  
   printf ("\nEnd of Jewish bar mitzvah function test.\n");
          
   return;
}

void print_util (int o_yr, int mo, int da)
{
   double jd;
   struct DATE_INFO orig, barm, west1, west2;
   
   orig = make_date (o_yr, mo, da);
   jd = jewish_date_to_JD0 (&orig);
   west1 = JD0_to_date (jd);
   
   barm = bar_mitzvah (&orig);
   jd = jewish_date_to_JD0 (&barm);
   west2 = JD0_to_date (jd);
   
   printf ("%4d %8s %3d  %4d %9s %3d   %4d %8s %3d  %4d %9s %3d\n",
           orig.year, jewish_month_name (orig.year, orig.month), orig.day,
           west1.year, month_name (west1.month), west1.day,
           barm.year, jewish_month_name (barm.year, barm.month), barm.day,
           west2.year, month_name (west2.month), west2.day);
           
   return;           
}
