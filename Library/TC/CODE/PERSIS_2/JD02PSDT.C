/* jd02psdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
    
   Converts a Julian Day number to an equivalent date in the Persian 
   Solar calendar.
   
   INPUTS:
   1. jd0, type double, the Julian Day number of the day to be converted
      to a corresponding date in the Persian Solar calendar.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      in the Persian Solar calendar corresponding to the Julian Day number
      input.
      
   NOTES:
   1. This routine uses an auxiliary routine, 'jd02psdt_aux ()', for the
      bulk of the date calculation.

   2. This routine returns a date of {0, 0, 0} for 'jd0' values less than
      1948321, the epoch of the Persian Solar calendar; and values greater
      than 13916210, the Julian Day number of the last day in the year with
      the largest permissible value, 32767.
      
   3. The 'tab1' array contains the Julian Day numbers corresponding to
      the Persian Solar dates in the array 'tab2'. The routine operates 
      by finding the smallest 'tab1' entry which exceeds 'jd0', and using
      that entry and the corresponding 'tab2' entry in the auxiliary
      routine. 
      
   4. Because the leap year rule is complex, no mathematical formula for
      converting Julian Day numbers to Persian Solar dates has been found 
      to date. This conversion uses a 'summation of days' algorithm, which
      establishes a known base date, and sums the number of days between
      the base date and the given date, by looping through all intervening
      years and adding the days for each year to the sum. As a consequence 
      of this technique, the amount of time required to perform a conversion 
      is variable. In a graph of conversion time (Y) versus date (X), the
      figure would be a sawtooth function, with maxima at years evenly 
      divisible by 1000. Conversion time can be reduced by reducing the
      interval between base dates. This technique cannot be used to reduce
      conversion time arbitrarily, because the additional time required to
      perform table manipulation for the increased number of entries would 
      offset the time savings gained in the conversion, at some point.
*/

#include "scdtl_2.h"
#include "persis_2.h"

struct DATE_INFO JD0_to_persis_date (double jd0)
{
   int i, stop;
   long jdl, days;
   long tab1 [34] = {1948321L,  2313198L,  2678440L,  3043682L,  3408924L, 
                     3774166L,  4139409L,  4504651L,  4869893L,  5235135L, 
                     5600377L,  5965620L,  6330862L,  6696104L,  7061346L, 
                     7426588L,  7791830L,  8157073L,  8522315L,  8887557L,
                     9252799L,  9618041L,  9983284L, 10348526L, 10713768L, 
                    11079010L, 11444252L, 11809495L, 12174737L, 12539979L, 
                    12905221L, 13270463L, 13635705L, 13916210L};
   struct DATE_INFO date, base;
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
   struct DATE_INFO jd02psdt_aux (struct DATE_INFO *date1, long days);

   jdl = (long) jd0;
   date = make_date (0, 0, 0);
   
   if (jdl < tab1 [0])
      return (date);
      
   if (jdl > tab1 [33])
      return (date);
      
   if (jdl == tab1 [33])
      return (tab2 [33]);
      
   i = 0;
   stop = 0;
   
   while (stop == 0)
         {
         if (jdl < tab1 [i + 1])
            stop = 1;
         else
            i++;   
         }
          
   jdl = tab1 [i];
   base = tab2 [i];
   days = (long) jd0 - jdl;
   date = jd02psdt_aux (&base, days);
   
   return (date);
}

/* 
   This function is an auxiliary for 'JD0_to_persis_date ()'. It calculates 
   a new date, date2 = (date1 + days), where the sum is constrained to be 
   less than one of the table entries in the calling routine. Variable 
   'rem' is the number of days left in the year. Variable 'doy' is the 
   number of the day within the year.
   
   This routine is based upon part of the original date calculation engine 
   for the Persian Solar calendar, written by Mr. Hamed Eshraghian. 
*/

struct DATE_INFO jd02psdt_aux (struct DATE_INFO *date1, long days)
{
   int rem, doy;
   long count;
   struct DATE_INFO date2;

   date2.year = date1->year;
   date2.month = date1->month;
   date2.day = date1->day;

   doy = persis_day_number (&date2);
   count = days;

   while (count != 0L)
         {
         rem = 365 + persis_leap_year (date2.year) - doy; 

         if (count <= rem)
            {
            date2 = day_number_to_persis_date 
                    (date2.year, (doy + (int) count));
            count = 0L;
            }
         else
            {
            count -= rem + 1;
            date2.year++;
            date2.month = 1;
            date2.day = 1;
            doy = 1;
            }
         }

   return (date2);
}
