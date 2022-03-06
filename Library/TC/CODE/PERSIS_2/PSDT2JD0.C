/* psdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a date in the Persian Solar calendar to its equivalent
   Julian Day number.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the Persian Solar
      calendar date to be converted.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number corresponding
      to the input date.
      
   NOTES:
   1. This routine uses an auxiliary routine, 'psdt2jd0_aux ()', for the
      bulk of the date calculation.

   2. This routine returns a value of '0.0' for three cases:
   
      2.1. Dates prior to 1/1/1, the epoch of the Persian Solar 
           calendar.
      
      2.2. Dates after 32767/12/29, the last date permissible in the 
           Persian Solar calendar using a 16-bit integer.
      
      2.3. Dates which are structurally invalid, by the rules of the
           Persian Solar calendar.
      
   3. The 'tab1' array contains the Julian Day numbers corresponding to
      the Persian Solar dates in the array 'tab2'. The 'tab3' array is 
      simply a 'compressed' form of the dates in the array 'tab2', formed 
      as a type long:
   
      x = (year * 10000L) + (month * 100L) + day;
   
      This format is an arbitrary one, which allows the dates to be 
      compared numerically. The routine operates by finding the smallest 
      'tab3' entry which is greater than 'date', and using the prior 
      entry and its corresponding 'tab1' entry in the auxiliary routine. 
      Thus, the 'base' is always less than the 'date'.

   4. Because the leap year rule is complex, no mathematical formula for
      converting Persian Solar dates to Julian Day numbers has been found 
      to date. This conversion uses a 'summation of days' algorithm, which
      establishes a known base date, and sums the number of days between
      the base date and the given date, by looping through all intervening
      years and adding the days for each year to the sum. As a consequence 
      of this technique, the amount of time required to perform a conversion 
      is variable. In a graph of conversion time (Y) versus date (X), the
      figure would be a sawtooth function, with minima at years evenly 
      divisible by 1000. Conversion time can be reduced by reducing the
      interval between base dates. This technique cannot be used to reduce
      conversion time arbitrarily, because the additional time required to
      perform table manipulation for the increased number of entries would 
      offset the time savings gained in the conversion, at some point.
*/

#include "persis_2.h"

double persis_date_to_JD0 (struct DATE_INFO *date)
{
   int i, stop;
   double jd0;
   long cdl, jdl;
   struct DATE_INFO base;

   long tab1 [34] = {1948321L,  2313198L,  2678440L,  3043682L,  3408924L, 
                     3774166L,  4139409L,  4504651L,  4869893L,  5235135L, 
                     5600377L,  5965620L,  6330862L,  6696104L,  7061346L, 
                     7426588L,  7791830L,  8157073L,  8522315L,  8887557L,
                     9252799L,  9618041L,  9983284L, 10348526L, 10713768L, 
                    11079010L, 11444252L, 11809495L, 12174737L, 12539979L, 
                    12905221L, 13270463L, 13635705L, 13916210L};
                    
   long tab3 [34] = {    10101L,  10000101L,  
                      20000101L,  30000101L,  40000101L,  50000101L, 
                      60000101L,  70000101L,  80000101L,  90000101L, 
                     100000101L, 110000101L, 120000101L, 130000101L,
                     140000101L, 150000101L, 160000101L, 170000101L,
                     180000101L, 190000101L, 200000101L, 210000101L,
                     220000101L, 230000101L, 240000101L, 250000101L,
                     260000101L, 270000101L, 280000101L, 290000101L,
                     300000101L, 310000101L, 320000101L, 327671229L};
                     
   struct DATE_INFO tab2 [34] = { {    1, 1, 1}, { 1000, 1, 1}, { 2000, 1, 1},
                                  { 3000, 1, 1}, { 4000, 1, 1}, { 5000, 1, 1},
                                  { 6000, 1, 1}, { 7000, 1, 1}, { 8000, 1, 1},
                                  { 9000, 1, 1}, {10000, 1, 1}, {11000, 1, 1},
                                  {12000, 1, 1}, {13000, 1, 1}, {14000, 1, 1},
                                  {15000, 1, 1}, {16000, 1, 1}, {17000, 1, 1},
                                  {18000, 1, 1}, {19000, 1, 1}, {20000, 1, 1},
                                  {21000, 1, 1}, {22000, 1, 1}, {23000, 1, 1},
                                  {24000, 1, 1}, {25000, 1, 1}, {26000, 1, 1},
                                  {27000, 1, 1}, {28000, 1, 1}, {29000, 1, 1},
                                  {30000, 1, 1}, {31000, 1, 1}, {32000, 1, 1},
                                  {32767, 12, 29} };
   long psdt2jd0_aux (struct DATE_INFO *date1, struct DATE_INFO *date2);

   jd0 = 0.0;
   cdl = ((long) date->year * 10000L) + ((long) date->month * 100L) + 
         ((long) date->day);
   
   if (cdl < tab3 [0])
      return (jd0);
      
   if (cdl > tab3 [33])
      return (jd0);
      
   if (cdl == tab3 [33])
      return ( (double) (tab1 [33]));
      
   i = 0;
   stop = 0;
   
   while (stop == 0)
         {
         if (cdl < tab3 [i + 1])
            stop = 1;
         else
            i++;
         }
                  
   base = tab2 [i];
   jdl = tab1 [i] + psdt2jd0_aux (&base, date);
   jd0 = (double) jdl;
   
   return (jd0);
}

/* 
   This function is an auxiliary function of 'persis_date_to_JD0 ()'.
   It returns the number of days between the two Persian Solar input 
   dates, difference = (date2 - date1).  The calling routine constrains
   date1 to be prior to date2, so the difference is always positive.
   As it is written, this routine itself can correctly return negative
   differences for the reverse situation, but it is not called upon
   to do so.
   
   This routine returns '0L' if either input date is invalid.
   
   This routine is based upon the conversion code for date-to-Julian 
   Day numbers written by Mr. Hamed Eshraghian for the Persian Solar 
   calendar.
*/

long psdt2jd0_aux (struct DATE_INFO *date1, struct DATE_INFO *date2)
{
   int yr, y1, y2, leap1, leap2, doy1, doy2;
   long days;

   if (!valid_date_persis (date1))
      return (0L);
      
   if (!valid_date_persis (date2))
      return (0L);   
   
   y1 = date1->year;
   y2 = date2->year;
   leap1 = persis_leap_year (y1);
   leap2 = persis_leap_year (y2);
   doy1 = persis_day_number (date1);
   doy2 = persis_day_number (date2);
   days = 0L;

   if (y2 > y1)
      {
      for (yr = y1 + 1; yr < y2; yr++)
          days += 365 + persis_leap_year (yr);

      days += 365 + leap1 - doy1 + doy2;
      }
   else
      {
      if (y2 == y1)
         days = doy2 - doy1;
      else
         {
         for (yr = y2 + 1; yr < y1; yr++)
             days -= 365 + persis_leap_year (yr);

         days -= 365 + leap2 - doy2 + doy1;
         }
      }
      
   return (days);
}
