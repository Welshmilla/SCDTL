/* dtlt_079.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Baha'i faith calendar.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "bahai_2.h"

void print_util_1 (int y, int m, int d);
void print_util_2 (int year);
void print_util_3 (int year);

void main (void)
{
   int month, days, year, index, last;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Baha'i faith calendar functions.\n");
   printf ("\n1. Test of JD# / Baha'i date conversion.\n");
   printf ("- Input --   --  Baha'i  Date --   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 2394645L; jdl < 2395014L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_bahai_date (jd);
       jd2 = bahai_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
   
   printf ("\n");
       
   for (jdl = 2395740L; jdl < 2396110L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_bahai_date (jd);
       jd2 = bahai_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }    
       
   printf ("\n2. Test of Baha'i / JD# date conversion.\n");
   printf ("-Baha'i Date -                Gregorian Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");

   for (date.year = 1; date.year < 5; date.year += 3)
       {
       for (date.month = 1; date.month < 21; date.month++)
           {
           last = bahai_days_in_month (date.year, date.month);
       
           for (date.day = 1; date.day < (last + 1); date.day++)
               {
               jd = bahai_date_to_JD0 (&date);
               date2 = JD0_to_date (jd);
               printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
                       date.year, date.month, date.day, 
                       jd, date2.year, date2.month, date2.day);
               }    
           }
           
       printf ("\n");    
       }
       
   printf ("\n3. Test for Baha'i leap year.\n");
   printf ("-Baha'i Date -                Gregorian Date-\n");
   printf ("Year Month Day   Julian Day   Year  Month Day\n");
   printf ("---- ----- ---   ----------   ----- ----- ---\n\n");
   
   for (year = 1; year < 9; year++)
       print_util_2 (year);

   printf ("\n");
      
   for (year = 56; year < 957; year += 100)
       print_util_2 (year);
       
   printf ("\n4. Test of days in Baha'i month.\n");
   printf ("Common year, 1 B.E.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 22; month++)
       {
       days = bahai_days_in_month (1, month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\nLeap year, 4 B.E.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 22; month++)
       {
       days = bahai_days_in_month (4, month);
       printf ("%5d         %2d\n", month, days);
       }    
       
   printf ("\n5. Test of Baha'i month names.\n");
   printf ("Index    Month name\n");
   printf ("-----   ------------\n\n");
     
   for (month = -2; month < 22; month++)
       printf ("%5d   %12s\n", month, bahai_month_name (month));
       
   printf ("\n6. Test of date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   print_util_1 (0, 1, 1);
   print_util_1 (1, 1, 1);
   print_util_1 (1, 19, 4);
   print_util_1 (1, 19, 5);
   print_util_1 (4, 19, 4);
   print_util_1 (4, 19, 5);
   print_util_1 (4, 19, 6);
   
   for (year = 56; year < 957; year += 100)
       {
       print_util_1 (year, 19, 4);
       print_util_1 (year, 19, 5);
       }

   print_util_1 (30924, 15, 19);
   print_util_1 (30924, 16,  1);
   print_util_1 (30924, 16,  2);
   print_util_1 (30924, 17,  1);    
   print_util_1 (30925,  1,  1);    
       
   printf ("\n7. Test for Baha'i start of year.\n");
   printf ("-Baha'i Date -                Gregorian Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 157; date.year++)
       {
       jd = bahai_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %10.1lf  %4d %5d %3d\n",
               date.year, date.month, date.day, jd,
               date2.year, date2.month, date2.day);
       }
       
   printf ("\n8. Test for Gregorian start of year.\n");
   printf ("Gregorian Date                -Baha'i Date -\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1844; date.year < 2001; date.year++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_bahai_date (jd);
       printf ("%4d %5d %3d   %10.1lf  %4d %5d %3d\n",
               date.year, date.month, date.day, jd,
               date2.year, date2.month, date2.day);
       }
       
   printf ("\n9. Test for Baha'i day of week names.\n");
   printf ("         Baha'i    English \n");
   printf ("Index   DOW Name   DOW Name\n");
   printf ("-----   --------   ---------\n\n");
   
   for (index = -1; index < 8; index++)
       printf ("%5d   %8s   %9s\n", index, 
               bahai_day_of_week_name (index), 
               day_of_week_name (index));

   printf ("\n10. Test of Baha'i / Gregorian direct date conversion.\n");
   printf ("-Baha'i Date -   Gregorian Date\n");
   printf ("Year Month Day   Year Month Day\n");
   printf ("---- ----- ---   ---- ----- ---\n\n");

   for (date.year = 1; date.year < 5; date.year += 3)
       {
       for (date.month = 1; date.month < 21; date.month++)
           {
           last = bahai_days_in_month (date.year, date.month);
           
           for (date.day = 1; date.day < (last + 1); date.day++)
               {
               date2 = bahai_date_to_gregorian_date (&date);
               printf ("%4d %5d %3d   %4d %5d %3d\n", 
                       date.year, date.month, date.day, 
                       date2.year, date2.month, date2.day);
               }    
           }
           
       printf ("\n");    
       }
       
   printf ("11. Test of Gregorian / Baha'i direct date conversion.\n");
   printf ("Gregorian Date   - Baha'i Date-\n");
   printf ("Year Month Day   Year Month Day\n");
   printf ("---- ----- ---   ---- ----- ---\n\n");

   for (date.year = 1844; date.year < 1849; date.year += 4)
       {
       for (date.month = 1; date.month < 13; date.month++)
           {
           last = days_in_month (date.month);
           
           if (date.month == 2)
              {
              if (gregorian_leap_year (date.year))
                 last++;
              }
              
           for (date.day = 1; date.day < (last + 1); date.day++)
               {
               date2 = gregorian_date_to_bahai_date (&date);
               printf ("%4d %5d %3d   %4d %5d %3d\n", 
                       date.year, date.month, date.day, 
                       date2.year, date2.month, date2.day);
               }    
           }
           
       printf ("\n");    
       }

/* 
   Year types are based on the day of the week on which the first day of
   the Baha'i year (21 March, Gregorian) falls. Saturday is the first
   day of the Baha'i week. Common years are types 1 through 7, leap years
   are types 8 through 14, counting from Saturday to Friday.
   
   Sample years are:
   
   Common Years  Baha'i    Leap Years   Baha'i       21 March    
   Type  Year     Year     Type   Year   Year        occurs on  
   ----  ----     ----     ----   ----   ----        ---------   
                                                                
    1    1846      3         8    1863    20         Saturday    
    2    1852      9         9    1847     4         Sunday     
    3    1853     10        10    1859    16         Monday     
    4    1854     11        11    1871    28         Tuesday    
    5    1849      6        12    1855    12         Wednesday  
    6    1850      7        13    1867    24         Thursday    
    7    1845      2        14    1851     8         Friday     
    
*/ 
  
   printf ("\n12. Test of Baha'i year type.\n");
   printf ("Year   Type\n");
   printf ("----   ----\n\n");
   
   print_util_3 (3);
   print_util_3 (9);
   print_util_3 (10);
   print_util_3 (11);
   print_util_3 (6);
   print_util_3 (7);
   print_util_3 (2);
   print_util_3 (20);
   print_util_3 (4);
   print_util_3 (16);
   print_util_3 (28);
   print_util_3 (12);
   print_util_3 (24);
   print_util_3 (8);

   printf ("\nEnd of Baha'i faith calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_bahai (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

void print_util_2 (int year)
{
   double jd;
   struct DATE_INFO date, date2;
   
   date.year = year;
   date.month = 19;
   
   for (date.day = 1; date.day < 6; date.day++)
       {
       jd = bahai_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %10.1lf   %5d %5d %3d\n", 
               date.year, date.month, date.day, 
               jd, date2.year, date2.month, date2.day);
       }
       
   return;    
}

void print_util_3 (int year)
{
   printf ("%4d   %4d\n", year, bahai_year_type (year));
   
   return;
}
