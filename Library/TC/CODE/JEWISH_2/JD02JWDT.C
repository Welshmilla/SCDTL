/* jd02jwdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine accepts a Julian Day number, and returns the 
   corresponding date in the Jewish calendar system.
   
   INPUTS:
   1. jd, type double, the Julian Day number for which the
      corresponding date in the Jewish calendar system is desired.
      Valid values are jd >= 347998. This value corresponds to 
      A.M. 1 Tishri 1. Dates prior to this date are invalid.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      in the Jewish calendar system which corresponds to the Julian Day
      number input.
       
   NOTES:
   1. This routine actually consists of 4 routines. The routines used
      by the primary routine are auxiliary functions, but may also be
      used individually, if some simple re-writing is used.
      
   2. The base_year routine returns the year within a 19-year cycle
      which is the base year of the cycle. The year A.M. 5700, e.g.,
      is the base year for cycle '300', or the 301st cycle. A base
      year returns '0' when divided modulo 19. The single exception is
      year 1.

      The initial calculation of base_year is close to the actual figure, 
      but not exact. The base year routine, in effect, makes a best guess,
      and then does a backward check on the actual elapsed day count for
      its guess of the year. The value of 'n' is the value of an average
      synodic lunation, or 29.530594136 days. Because the DATE_INFO 
      structure does not preserve hours and halakim, the division of 
      total elapsed days by 'n' can be short of the correct value by a 
      small amount, which is enough to miss the cycle by 1.
   
      The test for (base_year < 1) fixes a problem which affects only
      one date in the entire calendar, namely jd = 347998, which is
      A.M. 1 Tishri 1. 
      
   3. The month and day routine calculates the month and day for a 
      Jewish date, given the Jewish year, and the Julian Day number 
      for the date.
   
      The routine works by setting up a table of days which have elapsed 
      prior to each month, for the given year. Then, the routine simply
      scans down the table, until it finds an element which is greater than
      the given JD#. This indicates that the date which corresponds to
      the JD# occurs in the previous month. Hence, the difference between
      the JD# and the elapsed number of days for that month is taken, and
      becomes the day of the date.
   
      E.g., assume jd = 200, and assume that the year is common and regular,
      and assume Rosh Hashanah for the year falls on JD# 100. The table is
      then set up as:
   
      Month name Month number  index   table [index]
      ---------- ------------  -----   -------------
                                 0         100  <- Tishri 1 value
      Tishri          1          1         130  <- plus length of Tishri
      Heshvan         2          2         159  <- plus length of Heshvan
      Kislev          3          3         189  <- plus length of Kislev
      Tevet           4          4         218  <- plus length of Tevet
      Shevat          5          5         248  <- plus length of Shevat
   
      etc.
   
      The entry for index 0 is the elapsed days for Rosh Hashanah, or the
      beginning of the year itself, and is the 'zero point' for the table.
   
      Once the table is built, the routine simply scans until it finds the 
      entry for which the given JD# is less than the table entry. In this
      case, 200 is less than 218, index 4. The month is therefore '4'. The 
      day is computed as 200 - 189 + 1 = 12, where 189 is the entry in 
      table [3], the elapsed days for the previous month.
      
   4. The routine intercepts values of jd < 347998.0, and sets them to
      that value, as the smallest valid value. No warning is issued
      in this case, and no other validation is performed.   
*/

#include "jewish_2.h"

struct DATE_INFO JD0_to_jewish_date (double jd)
{
   double jd_in;
   int base_year, year;
   struct DATE_INFO date;
   
   int JD0_to_base_year (double jd);
   int get_year_in_cycle (double jd, int base_year);
   struct DATE_INFO get_month_and_day (double jd, int year);

   jd_in = jd;
   
   if (jd_in < 347998.0)
      jd_in = 347998.0;
   
   base_year = JD0_to_base_year (jd_in);
   year = get_year_in_cycle (jd_in, base_year);
   date = get_month_and_day (jd_in, year);
   
   return (date);
}

int JD0_to_base_year (double jd)
{
   int base_year, stop;
   double jdd, n;
   long cycle, jdl, count;

   jdd = jd - 347996.0;
   n = ((((793.0 / 1080.0) + 12.0) / 24.0) + 29.0) * 235.0;
   cycle = (long) (jdd / n);
   base_year = (int) (cycle * 19L);

   if (base_year < 1)     
      base_year = 1;      

   jdl = (long) jd;
   stop = 0;
   
   while (stop == 0)
         {
         count = rosh_hashanah (base_year);
         
         if (count <= jdl)
            base_year += 19;
         else
            stop = 1;   
         }

   base_year -= 19;

   return (base_year);
}

int get_year_in_cycle (double jd, int base_year)
{
   int stop, year_in_cycle;
   long jd_mt, jd_in;
   
   jd_in = (long) jd;
   year_in_cycle = base_year; 
   stop = 0;

   while (stop == 0)
         {
         jd_mt = rosh_hashanah (year_in_cycle);
   
         if (jd_mt == jd_in)   /* Tishri 1 for year_in_cycle matches */
            stop = 1;
         else
            {
            if (jd_mt < jd_in)   /* not far enough, try next year */
               year_in_cycle++;
            else
               {
               year_in_cycle--;  /* too far, back up 1 year and stop */
               stop = 1;
               }   
            }
         }

   return (year_in_cycle);         
}

struct DATE_INFO get_month_and_day (double jd, int year)
{
   int stop, month, end_month;
   long day_count, sum, jdl;
   long tab [14];
   struct DATE_INFO date;
   
   date.year = year;

   day_count = rosh_hashanah (year);
   
   if (jewish_leap_year (year))
      end_month = 14;
   else
      end_month = 13;
   
   sum = day_count;   
   tab [0] = sum;
            
   for (month = 1; month < end_month; month++)
       {
       sum += jewish_days_in_month (year, month);
       tab [month] = sum;
       }
       
    month = 0;
    stop = 0;
    jdl = (long) jd;
    
    while (stop == 0)
          {
          month++;
          
          if (jdl < tab [month])
             {
             date.month = month;
             date.day = (int) (jdl - tab [month - 1] + 1);
             stop = 1;
             }
          }

   return (date);            
}
