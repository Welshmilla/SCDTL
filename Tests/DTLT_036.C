/* dtlt_036.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of special date functions in the Jewish calendar. 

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
#include "jewish_3.h"

/* Code starts */

void print_util_2 (int am);
void print_util_1 (char *name, struct DATE_INFO *jdate);

void main (void)
{
   printf ("Test of special date functions for the 14 Kebioth.\n\n");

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

   printf ("\nEnd of special date function Jewish calendar tests.\n");
   
   return;
}

void print_util_2 (int am)
{
   struct DATE_INFO jdate;

   printf ("Year A.M. : %4d\n\n", am);
   
   jdate = rosh_hashanah_begin (am);
   print_util_1 ("Rosh Hashanah", &jdate);
   
   jdate = fast_of_gedaliah (am);
   print_util_1 ("Fast of Gedaliah", &jdate);
        
   jdate = yom_kippur (am);
   print_util_1 ("Yom Kippur", &jdate);        
           
   jdate = succoth_begin (am);
   print_util_1 ("Succoth", &jdate);        
           
   jdate = hoshana_rabba (am);
   print_util_1 ("Hoshana Rabba", &jdate);
   
   jdate = shemini_atzereth (am);
   print_util_1 ("Shemini Atzereth", &jdate);
   
   jdate = simhath_torah (am);
   print_util_1 ("Simhath Torah", &jdate);
   
   jdate = hanukah_begin (am);
   print_util_1 ("Hanukah (begin)", &jdate);
   
   jdate = hanukah_end (am);
   print_util_1 ("Hanukah (end)", &jdate);
   
   jdate = fast_of_tevet (am);
   print_util_1 ("Fast of Tevet", &jdate);
   
   jdate = hamishah_asar (am);
   print_util_1 ("Hamishah Asar", &jdate);
   
   jdate = fast_of_esther (am);
   print_util_1 ("Fast of Esther", &jdate);
   
   jdate = purim (am);
   print_util_1 ("Purim", &jdate);
   
   jdate = shushan_purim (am);
   print_util_1 ("Shushan Purim", &jdate);
   
   jdate = fast_of_first_born (am);
   print_util_1 ("Fast of First Born", &jdate);
   
   jdate = passover_begin (am);
   print_util_1 ("Passover (begin)", &jdate);
   
   jdate = passover_end (am);
   print_util_1 ("Passover (end)", &jdate);
   
   jdate = lag_baomer (am);
   print_util_1 ("Lag Baomer", &jdate);
   
   jdate = shavuoth (am);
   print_util_1 ("Shavuoth", &jdate);
   
   jdate = fast_of_tammuz (am);
   print_util_1 ("Fast of Tammuz", &jdate);
   
   jdate = fast_of_av (am);
   print_util_1 ("Fast of Av", &jdate);
   
   printf ("\n");
   
   return;             
}

void print_util_1 (char *name, struct DATE_INFO *jdate)
{
   double jd;
   struct DATE_INFO wdate;
   
   jd = jewish_date_to_JD0 (jdate);
   wdate = JD0_to_date (jd);
   printf ("%20s : %4d %8s %2d   %4d %10s %2d\n",
           name, jdate->year, 
           jewish_month_name (jdate->year, jdate->month),
           jdate->day, wdate.year, month_name (wdate.month), 
           wdate.day);
        
   return;  
}
