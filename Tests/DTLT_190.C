/* dtlt_190.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program demonstrates some applications using birth and death date 
   data.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scdtl_2.h"

struct DATE_INFO death_and_age_to_birth (struct DATE_INFO *d, 
                                         struct DATE_INFO *a);
struct DATE_INFO birth_and_age_to_death (struct DATE_INFO *b, 
                                         struct DATE_INFO *a);
struct DATE_INFO birth_and_death_to_age (struct DATE_INFO *b, 
                                         struct DATE_INFO *d);
struct DATE_INFO normalize_date (struct DATE_INFO *date);
void decompose_date (struct DATE_INFO *date, int *y, int *m, int *d);

/* 
   Grave marker data from selected graves, 'Der Stadt Friedhof' 
   cemetery, Fredericksburg, Texas, 19 July 1997.
*/

struct DATE_PAIR
{
   struct DATE_INFO birth;
   struct DATE_INFO death;
};
  
   struct DATE_PAIR tab1 [77] = {
   {{1823, 10, 26}, {1917, 11,  3}}, {{1838,  6,  8}, {1910, 10, 19}},
   {{1827,  7, 23}, {1896,  7, 19}}, {{1832,  9, 22}, {1919, 11, 28}},
   {{1814,  8, 17}, {1895, 12,  1}}, {{1819, 12, 19}, {1889,  7, 22}},
   {{1842,  3, 11}, {1887,  5, 31}}, {{1811,  8,  4}, {1882,  4, 26}},
   {{1862,  8,  6}, {1878, 10, 13}}, {{1803,  7, 25}, {1876,  3, 18}},
   {{1827, 12, 21}, {1887,  5, 17}}, {{1845, 10,  2}, {1885,  9,  1}},
   {{1816,  1, 14}, {1885,  8, 30}}, {{1819,  2, 28}, {1887,  2,  9}},
   {{1818,  9, 18}, {1882,  3, 27}}, {{1852, 10,  9}, {1889,  8, 17}},
   {{1826,  2,  5}, {1864,  3,  9}}, {{1805, 10,  8}, {1862,  4,  4}},
   {{1833,  3, 17}, {1863,  2, 14}}, {{1911,  9, 12}, {1921,  7, 24}},
   {{1920,  9, 19}, {1921, 12,  8}}, {{1924,  1, 25}, {1924,  1, 26}},
   {{1941,  8,  4}, {1941,  9,  3}}, {{1802,  8,  1}, {1878,  7,  7}},
   {{1918,  4, 30}, {1918,  5, 19}}, {{1917,  9, 14}, {1917, 11, 17}},
   {{1913, 10, 14}, {1919, 12, 22}}, {{1917, 10, 11}, {1917, 10, 26}},
   {{1918, 11,  9}, {1919,  4,  3}}, {{1918,  9, 19}, {1919,  2, 24}},
   {{1918,  7, 27}, {1918,  7, 27}}, {{1910,  2, 26}, {1918,  7,  6}},
   {{1928, 11, 11}, {1929,  3, 27}}, {{1930, 11, 25}, {1934, 11, 24}},
   {{1857,  9, 21}, {1948,  2,  6}}, {{1852,  2, 10}, {1926,  9, 22}},
   {{1920,  7,  3}, {1932,  6, 17}}, {{1844,  3, 26}, {1930,  5,  4}},
   {{1867,  1,  4}, {1926, 10,  4}}, {{1822,  3,  4}, {1896, 12, 10}},
   {{1808, 11,  2}, {1867, 12,  6}}, {{1816, 10,  4}, {1884,  5,  4}},
   {{1798,  9, 29}, {1884,  4, 23}}, {{1815,  5, 30}, {1884,  1, 22}},
   {{1829,  3,  4}, {1882,  7, 24}}, {{1817,  6, 30}, {1882,  6, 23}},
   {{1794, 10,  9}, {1861,  2, 13}}, {{1820,  2, 17}, {1878, 11, 20}},
   {{1804,  7, 12}, {1878, 12,  2}}, {{1816,  1, 13}, {1881,  3, 16}},
   {{1809,  1, 23}, {1881,  6, 18}}, {{1840,  5, 12}, {1881,  6, 21}},
   {{1796,  5, 16}, {1857,  7, 30}}, {{1886,  3,  1}, {1961,  8, 20}},
   {{1891,  6,  1}, {1974,  9, 16}}, {{1980,  4,  3}, {1983, 10,  9}},
   {{1982, 12, 28}, {1983, 10,  9}}, {{1900,  9, 27}, {1996,  7, 18}},
   {{1856,  8, 16}, {1939,  1,  5}}, {{1927,  4, 23}, {1938,  5, 19}},
   {{1883,  7, 24}, {1940,  6,  6}}, {{1879,  1,  8}, {1949, 10, 11}},
   {{1871,  3, 13}, {1940,  8, 18}}, {{1879,  5, 22}, {1967,  5,  4}},
   {{1861,  3, 18}, {1939,  3,  1}}, {{1876,  2, 23}, {1941,  3, 27}},
   {{1867,  1, 15}, {1941,  1,  4}}, {{1864,  7,  3}, {1939,  4, 20}},
   {{1864,  2,  2}, {1942, 10, 27}}, {{1920,  7, 13}, {1939,  3, 13}},
   {{1882,  9, 11}, {1939,  2, 23}}, {{1900,  6,  7}, {1938,  7, 15}},
   {{1855,  7,  8}, {1902,  7,  9}}, {{1866,  1, 24}, {1937, 10, 28}},
   {{1865,  2,  6}, {1945,  8, 16}}, {{1873,  9, 12}, {1937, 11, 29}},
   {{1879,  8, 26}, {1957,  6, 12}}};

void main (void)
{
   char *buff1 = "Birth Month ";
   double total;
   int i, j, age, age_index, x, y, num;
   int tab2 [50];
   int tab3 [12] [12];
   struct DATE_PAIR dp;
   struct DATE_INFO a;
   
   printf ("Demonstration of birth and death date applications.\n\n");
   
/* Test 1 looks at all data for all years, and builds a histogram,
   showing the distribution of age at death. Increments of 2 years
   are used to permit printing on a single page, to demonstrate
   data lumping, and compress the histogram for greater height.
   
   The first histogram shows certain classic characteristics, including
   initial 'infant mortality' and a clustering around the average age
   of death for those with 'normal' life spans.
*/
      
   printf ("Test 1. Histogram - age at death in 2-yr increments.\n\n");

   total = 0.0;
      
   for (i = 0; i < 50; i++)
       tab2 [i] = 0;
       
   for (i = 0; i < 77; i++)
       {
       dp = tab1 [i];
       a = birth_and_death_to_age (&(dp.birth), &(dp.death));
       age = a.year;
       total += (double) age;
       
       if (age < 0)
          age = 0;
          
       if (age > 100)
          age = 100;
          
       age_index = age / 2;
       tab2 [age_index]++;      
       }
   
   printf ("Age at    Number of\n");
   printf ("Death     Occurences\n");
   printf ("---------|------------------------------\n");
   
   for (i = 0; i < 50; i++)
       {
       printf ("%2d - %3d |", (2 * i), (2 * i + 1));
       
       for (j = 0; j < tab2 [i]; j++)
           printf ("X");
           
       printf ("\n");     
       }

   printf ("\nAverage age at death : %lf years.\n", (total / 77.0));
       
/* Test 2 looks at the years 1918 through 1920 only, and builds 
   another histogram. In this case, the test is concerned to
   explore the possibility of higher-than-average mortality among
   younger cohorts, as a consequence of the global influenza epidemic
   which occurred during those years. That particular outbreak was
   unusual in that the particular virus strain involved showed a
   preference for young adults, rather than the very young and very old,
   as is the usual case.
   
   The pandemic of 1918-1920 killed more people than the First World War,
   yet few people remember it, or know of it, and it receives comparatively
   little historical attention, compared to WWI. This is partly due to the 
   human desire to glorify human endeavor, and perhaps partly due to the 
   fact that the pandemic preferentially struck young adults who had not
   yet achieved any significant social standing in general, and were thus 
   more easily forgotten by survivors in later years.
   
   The histogram shows deaths among the very young and very old. In fact,
   many of the infant mortality deaths in this sample occurred during the
   target years, suggesting another mechanism may have been at work.
*/   
          
   printf ("\nTest 2. Histogram - age at death for 1918-1920.\n\n");
   
   for (i = 0; i < 50; i++)
       tab2 [i] = 0;
       
   for (i = 0; i < 77; i++)
       {
       dp = tab1 [i];
       
       if ((dp.death.year > 1917) && (dp.death.year < 1921))
          {
          a = birth_and_death_to_age (&(dp.birth), &(dp.death));
          age = a.year;
       
          if (age < 0)
             age = 0;
          
          if (age > 100)
             age = 100;
          
          age_index = age / 2;
          tab2 [age_index]++;
          }
       }
   
   printf ("Age at    Number of\n");
   printf ("Death     Occurences\n");
   printf ("---------|------------------------------\n");
   
   for (i = 0; i < 50; i++)
       {
       printf ("%02d - %3d |", (2 * i), (2 * i + 1));
       
       for (j = 0; j < tab2 [i]; j++)
           printf ("X");
           
       printf ("\n");     
       }    

/* 
   Test 3 does something a bit unusual, as an pedagogical exercise. This 
   test builds a scatter diagram, displaying the month of death as 
   the 'x' variable, and the month of birth as the 'y' variable. If the 
   two variables are correlated in some way, we would expect to see a 
   characteristic pattern. If people always died in the same month in 
   which they were born, for example, we would see a straight line, 
   running diagonally across the diagram from lower left to upper right.
   
   This particular diagram is very simple. The number of occurrences is
   indicated by ".." for 0, ".+" for 1, and ".*" for any number greater
   than 1.
   
*/

   printf ("\nTest 3. Scatter diagram - birth month vs death month.\n\n");
   printf ("                Month of Death\n");
   printf ("     01 02 03 04 05 06 07 08 09 10 11 12\n");

   for (i = 0; i < 12; i++)
       {
       for (j = 0; j < 12; j++)
           tab3 [i] [j] = 0;
       }
       
   for (i = 0; i < 77; i++)
       {
       dp = tab1 [i];
       x = dp.death.month;
       y = dp.birth.month;
       
       if (x < 1)
          x = 1;
          
       if (x > 12)
          x = 12;
          
       if (y < 1)
          y = 1;
          
       if (y > 12)
          y = 12;      
        
       tab3 [x - 1] [y - 1]++;      
       }

   for (j = 12; j > 0; j--)
       {
       printf ("%c %02d ", buff1 [12 - j], j);
       
       for (i = 1; i < 13; i++)
           {
           num = tab3 [i - 1] [j - 1];
           
           if (num == 0)
              printf (".. ");
           else
              {
              if (num == 1)
                 printf (".+ ");
              else
                 printf (".* ");   
              }   
           }
           
       printf ("\n");    
       }
   
   printf ("\nEnd of birth and death date application demonstration.\n");
   
   return;   
}

/* Auxiliary print functions */


/* dthag2br.c

   Routine calculates a birth date, given a date of death and an
   age stated in years, months and days.
   
   INPUTS:
   1. d, pointer to DATE_INFO structure containing the date of death.
   2. a, pointer to DATE_INFO structure used to represent the age
      at the date of death in year, months and days.
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the 
      calculated birth date.
   NOTES:
   1. Routine returns a date with all units set to zeroes for 
      invalid death dates, 'd', and for units of 'a' with negative
      values.
      
   2. This routine does NOT correctly handle dates which extend 
      across the Julian/Gregorian boundary.
      
   3. This routine does NOT perform 'New Style/Old Style' corrections.
      
   4. The input 'a' represents an AGE, which is a measure of elapsed 
      time, not a date. In particular, units of the age may be
      legitimately set to '0'. The DATE_INFO structure is used, in this 
      case, to represent quantities which do NOT form a date.
      
   5. For applications which process historical dates from sources such
      as headstones, death certificates, wills or testaments, etc.,
      there are several sources of potential discrepancy between the
      date returned by the routine and the recorded date:
      
      5.1. The convention for counting age may be 'inclusive', rather 
      than counting 'completed' age. That is, a person may be considered 
      to be 1 day old on his birthday, not 0 days old. A 1-day 
      discrepancy will result if this assumption is applied in the 
      original calculation.
           
      5.2. The routine does not correctly handle the Julian/Gregorian 
      calendar boundary in October 1582.

      5.3. The routine does not include code to adjust for other
      Julian/Gregorian changes, such as that observed for British 
      possessions in 1752. 
      
      5.4. The original calculation may contain errors, particularly
      in situations where burials were hasty, or occurred in remote 
      areas. Leap year days may not have been correctly considered.

      5.5. The procedure of performing arithmetic with dates makes
      the assumption that higher units contain a fixed number of lower
      units. This assumption is true for year-month conversions, but false
      for month-day conversions. As a consequence, the result obtained
      varies with the actual month for which a conversion is performed. 
      
   6. The birth and death dates are not, of course, restricted to
      use for actual human births and deaths. The dates may be 
      considered as 'start' and 'stop' dates for any process, while
      the 'age' may be considered to be 'elapsed time'.
*/

#include "scdtl_2.h"

struct DATE_INFO death_and_age_to_birth (struct DATE_INFO *d, 
                                         struct DATE_INFO *a)
{
   int dy, dm, dd, ay, am, ad;
   struct DATE_INFO b;

   b = make_date (0, 0, 0);

   if ((!valid_date_gregorian (d)) && (!valid_date_julian (d)))
      return (b);

   ay = a->year;
   
   decompose_date (a, &ay, &am, &ad);

   if ((ay < 0) || (am < 0) || (ad < 0))
      return (b);

   decompose_date (d, &dy, &dm, &dd);
   b = make_date ((dy - ay), (dm - am), (dd - ad));   
   b = normalize_date (&b);

   return (b);
}

/* brag2dth.c

   Routine calculates a death date, given a date of birth and an
   age stated in years, months and days.
   
   INPUTS:
   1. b, pointer to DATE_INFO structure containing the date of birth.
   2. a, pointer to DATE_INFO structure used to represent the age
      at the date of death in year, months and days.
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the 
      calculated death date.
   NOTES:
   1. Routine returns a date with all units set to zeroes for 
      invalid birth dates, 'b', and for units of 'a' with negative
      values.
      
   2. This routine does NOT correctly handle dates which extend 
      across the Julian/Gregorian boundary.
      
   3. This routine does NOT perform 'New Style/Old Style' corrections.
      
   4. The input 'a' represents an AGE, which is a measure of elapsed 
      time, not a date. In particular, units of the age may be
      legitimately set to '0'. The DATE_INFO structure is used, in this 
      case, to represent quantities which do NOT form a date.
      
   5. For applications which process historical dates from sources such
      as headstones, birth certificates, wills or testaments, etc.,
      there are several sources of potential discrepancy between the
      date returned by the routine and the recorded date:
      
      5.1. The convention for counting age may be 'inclusive', rather 
      than counting 'completed' age. That is, a person may be considered 
      to be 1 day old on his birthday, not 0 days old. A 1-day 
      discrepancy will result if this assumption is applied 
      by the person originally calculating the age, and not 
      observed by the person restoring the calculation later.
           
      5.2. The routine does not correctly handle the Julian/Gregorian 
      calendar boundary in October 1582.

      5.3. The routine does not include code to adjust for other
      Julian/Gregorian changes, such as that observed for British 
      possessions in 1752. 
      
      5.4. The original calculation may contain errors, particularly
      in situations where births occurred in remote areas, were recorded
      at a later date, were taken from other sources erroneously assumed
      to be correct, or modified at a later date.

      5.5. The procedure of performing arithmetic with dates makes
      the assumption that higher units contain a fixed number of lower
      units. This assumption is true for year-month conversions, but false
      for month-day conversions. As a consequence, the result obtained
      varies with the actual month for which a conversion is performed. 

   6. The birth and death dates are not, of course, restricted to
      use for actual human births and deaths. The dates may be 
      considered as 'start' and 'stop' dates for any process, while
      the 'age' may be considered to be 'elapsed time'.
*/

#include "scdtl_2.h"
                                         
struct DATE_INFO birth_and_age_to_death (struct DATE_INFO *b, 
                                         struct DATE_INFO *a)
{
   int ay, am, ad;
   struct DATE_INFO d;

   d = make_date (0, 0, 0);
   decompose_date (a, &ay, &am, &ad);
   
   if ((ay < 0) || (am < 0) || (ad < 0))
      return (d);

   if ((!valid_date_gregorian (b)) && (!valid_date_julian (b)))
      return (d);

   d = make_date ((b->year + ay), (b->month + am), (b->day + ad));
   d = normalize_date (&d);
   
   return (d);
}

/* brdth2ag.c

   Routine calculates an age in terms of years, months and days from
   a given birth date and a given death date. 
   
   INPUTS:
   1. b, pointer to DATE_INFO structure containing the date of birth.
   2. d, pointer to DATE_INFO structure containing the date of death.
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the 
      calculated age in years, months and days.
   NOTES:
   1. Routine returns an age with all units set to zeroes for 
      invalid birth dates 'b', invalid death dates 'd' and
      input combinations for which the date of death 'd' precedes
      the date of birth 'b'.
      
   2. This routine does NOT correctly handle dates which extend 
      across the Julian/Gregorian boundary.
      
   3. This routine does NOT perform 'New Style/Old Style' corrections.
      
   4. The output of this routine represents an AGE, which is a measure 
      of elapsed time, not a date. The DATE_INFO structure is used, 
      in this case, to represent quantities which do NOT form a date.
      
   5. For applications which process historical dates from sources such
      as headstones, birth or death certificates, wills or testaments, 
      etc., there are several sources of potential discrepancy between the
      age returned by the routine and a recorded age:
      
      5.1. The convention for counting age may be 'inclusive', rather 
      than counting 'completed' age. That is, a person may be considered 
      to be 1 day old on his birthday, not 0 days old. A discrepancy of
      one day will result if this assumption is applied in the original
      calculation.
           
      5.2. The routine does not correctly handle the Julian/Gregorian 
      calendar boundary in October 1582.

      5.3. The routine does not include code to adjust for other
      Julian/Gregorian changes, such as that observed for British 
      possessions in 1752. 
      
      5.4. The original calculation may contain errors, particularly
      in situations where births or deaths occurred in remote areas, 
      were recorded at a much later date, were taken from other sources 
      erroneously assumed to be correct, or modified at a later date.

   6. The birth and death dates are not, of course, restricted to
      use for actual human births and deaths. The dates may be 
      considered as 'start' and 'stop' dates for any process, while
      'age' may be considered to be 'elapsed time'.
*/

#include "scdtl_2.h"
#include "scdtl_5.h"
                                         
struct DATE_INFO birth_and_death_to_age (struct DATE_INFO *b, 
                                         struct DATE_INFO *d)
{
   int ay, am, ad, by, bm, bd, dy, dm, dd;
   struct DATE_INFO age;

   age = make_date (0, 0, 0);

   if ((!valid_date_gregorian (b)) && (!valid_date_julian (b)))
      return (age);
      
   if ((!valid_date_gregorian (d)) && (!valid_date_julian (d)))
      return (age);

   if (date_less (d, b))
      return (age);
      
   decompose_date (b, &by, &bm, &bd);
   decompose_date (d, &dy, &dm, &dd);
   
   ay = dy - by;
   
   if (dm > bm)
      {
      if (dd >= bd)
         {
         am = dm - bm;
         ad = dd - bd;
         }
      else
         {
         am = dm - bm - 1;
         
         if (dm == 1)
            ad = dd - bd + days_in_month_for_year (dy - 1, 12);
         else
            ad = dd - bd + days_in_month_for_year (dy, dm - 1);
         }   
      }
   else
      {
      if (dm == bm)
         {
         if (dd >= bd)
            {
            am = dm - bm;
            ad = dd - bd;
            }
         else
            {
            ay--;
            am = 11;
            
            if (dm == 1)
               ad = dd - bd + days_in_month_for_year (dy - 1, 12);
            else
               ad = dd - bd + days_in_month_for_year (dy, dm - 1);
            }
         }
      else
         {
         ay--;
         
         if (dd >= bd)
            {
            am = dm - bm + 12;
            ad = dd - bd;
            }
         else
            {
            am = dm - bm + 11;
            
            if (dm == 1)
               ad = dd - bd + days_in_month_for_year (dy - 1, 12);
            else
               ad = dd - bd + days_in_month_for_year (dy, dm - 1);   
            }   
         }   
      }   

   age = make_date (ay, am, ad);
         
   return (age);
}

/* Utility routine to normalize a date in the 'Western' calendar.

   The term 'normalization' in this context means adjusting the values
   of the units of year, month and day so that the value of the unit
   of 'month' lies in the range from 1 to 12, and the value of the unit
   of 'day' lies in the range from 1 to 'x', where 'x' is the maximum
   number of days contained in the month. The value of 'x' can therefore
   have the following values:
   
   1. '28' for February in a common year,
   2. '29' for February in a leap year,
   3. '30' for April, June, September and November,
   4. '31' for all other months.
   
   The convention is used that the '0th' day of a given month is the last
   day of the previous month. This is mathematically consistent with the
   conventional counting scheme used to enumerate months. Thus, 'July 0'
   is the date 'June 30'. Likewise, dates past 'x' are normalized to dates
   in the following month(s). Thus, 'January 43' is treated as an
   alternate way of designating 'February 12'.
   
   Months are adjusted in a similar way. Months greater than 12 are reduced
   to the range 1 through 12, and the year number is incremented. Months less
   than 1 are incremented by 12, by 'borrowing' a unit year.
   
   The mathematics of date addition and subtraction is complicated
   by the fact that the 'month' unit does not have a fixed number of days.
   While conversions between months and years always involve the relationship
   that 1 year = 12 months, there is no constant relationship governing the
   number of days in one month. Hence, conversion between month and day 
   actually depends upon WHICH month is involved in the conversion. For this
   reason, functions which perform date arithmetic using the units of 'month'
   and 'day' cannot return consistent results. 
*/

struct DATE_INFO normalize_date (struct DATE_INFO *date)
{
   int y, m, d;
   struct DATE_INFO norm;

   decompose_date (date, &y, &m, &d);

   while (m > 12)
         {
         m -= 12;
         y++;
         }
         
   while (m < 1)
         {
         m += 12;
         y--;
         }      
   
   while (d < 1)
         {
         m--;
         
         if (m < 1)
            {
            m += 12;
            y--;
            }
            
         d += days_in_month_for_year (y, m);   
         }
         
   while (d > days_in_month_for_year (y, m))
         {
         d -= days_in_month_for_year (y, m);
         m++;
         
         if (m > 12)
            {
            m -= 12;
            y++;
            }
         }
 
   norm = make_date (y, m, d);
   
   return (norm);  
}

/* Utility function which performs the reverse process of 'make_date ()',
   by returning the year, month and day from a DATE_INFO structure, as
   separate integer variables.
*/
   
void decompose_date (struct DATE_INFO *date, int *y, int *m, int *d)
{
   *y = date->year;
   *m = date->month;
   *d = date->day;
   
   return;
}
