/* dtlt_014.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'easter ()' function and the two general template functions 
   for generating dates for days of observance in the Easter cycle. 
   
   This test generates a table of dates of Ash Wednesday and Easter Sunday 
   for the years 1901 to 2100, which may be checked against the printed 
   table in the 'World Almanac and Book of Facts 1993', page 722.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

struct DATE_INFO ash_wednesday_1 (int year);
struct DATE_INFO ash_wednesday_2 (int year);

void main (void)
{
   int year;
   char buff1 [81], buff2 [81], buff3 [81];
   struct DATE_INFO date1, date2, date3;
   
   printf ("1. Table of dates of Ash Wednesday and Easter Sunday\n");
   printf ("For the Years A.D. 1901 to A.D. 2100\n");
   printf ("       --Method 1---   --Method 2---\n");
   printf ("Year   Ash Wednesday   Ash Wednesday   Easter Sunday\n");
   printf ("----   -------------   -------------   -------------\n\n");
   
   for (year = 1901; year < 2101; year++)
       {
       date1 = ash_wednesday_1 (year);
       date2 = ash_wednesday_2 (year);
       date3 = easter (year);
       format_date_military (&date1, buff1);
       format_date_military (&date2, buff2);
       format_date_military (&date3, buff3);
       printf ("%4d   %13s   %13s   %13s\n", year, buff1, buff2, buff3);
       }
       
   return;    
}

struct DATE_INFO ash_wednesday_1 (int year)
{
   double jd;
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   jd = date_to_JD0 (&date_1);
   jd -= 46.0;
   date_2 = JD0_to_date (jd);
   
   return (date_2);
}

struct DATE_INFO ash_wednesday_2 (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (46, &date_1);
   
   return (date_2);
}
