/* dtlt_179.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program tests the 'birth-age-death' (BAD) functions.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scdtl_2.h"
#include "scdtl_5.h"

struct DATE_INFO death_and_age_to_birth (struct DATE_INFO *d, 
                                         struct DATE_INFO *a);
struct DATE_INFO birth_and_age_to_death (struct DATE_INFO *b, 
                                         struct DATE_INFO *a);
struct DATE_INFO birth_and_death_to_age (struct DATE_INFO *b, 
                                         struct DATE_INFO *d);
struct DATE_INFO normalize_date (struct DATE_INFO *date);
void decompose_date (struct DATE_INFO *date, int *y, int *m, int *d);

void print_util_1 (int dy, int dm, int dd, int ay, int am, int ad);
void print_util_2 (int by, int bm, int bd, int ay, int am, int ad);
void print_util_3 (int by, int bm, int bd, int dy, int dm, int dd);
void print_util_4 (int by, int bm, int bd, int dy, int dm, int dd, 
                   int ay, int am, int ad);
void print_util_5 (int y, int m, int d);

void main (void)
{
   int i;
   
   printf ("Test of birth-age-death functions.\n\n");
   printf ("Test 1. Test of death_and_age_to_birth () function.\n");
   printf ("  Death Date            Age            Birth Date\n");
   printf ("Year Month Day   Years Months Days   Year Month Day\n");
   printf ("---- ----- ---   ----- ------ ----   ---- ----- ---\n\n");
   
   print_util_1 (1818, 8, 11, 84, 10, 22);
   print_util_1 (1879, 5, 19, 84, 5, 0);
   print_util_1 (1801, 1, 1, 0, 0, 365);
   print_util_1 (1803, 1, 1, 0, 36, 0);
   print_util_1 (1801, 1, 1, 1, 0, 0);
   print_util_1 (1800, 8, 1, 0, 0, 2);
   print_util_1 (1800, 3, 1, 0, 0, 1);
   print_util_1 (1801, 1, 1, 0, 0, 0);
   print_util_1 (1933, 10, 31, 0, 1, 0);

   printf ("\n");                            /* Invalid inputs */
   
   print_util_1 (1801, 1, 1, 0, 0, -1);
   print_util_1 (1801, 1, 1, 0, -1, 0);
   print_util_1 (1801, 1, 1, -1, 0, 0);
   print_util_1 (1800, 2, 29, 0, 0, 0);

   printf ("\n");                            /* Julian-Gregorian boundary */

   print_util_1 (1582, 10, 15, 0, 0, 0);
   print_util_1 (1582, 10, 15, 0, 0, 1);
   print_util_1 (1582, 10, 15, 0, 0, 2);
   print_util_1 (1582, 10, 31, 0, 1, 0);
   print_util_1 (1582, 12, 31, 0, 0, 77);
   print_util_1 (1582, 12, 31, 0, 0, 78);
   print_util_1 (1582, 12, 31, 0, 0, 79);
   print_util_1 (1583, 10, 15, 1, 0, 0);
   print_util_1 (1583, 10, 15, 1, 0, 1);
   print_util_1 (1583, 10, 15, 1, 0, 2);

   printf ("\nTest 2. Test of birth_and_age_to_death () function.\n");
   printf ("  Birth Date            Age            Death Date\n");
   printf ("Year Month Day   Years Months Days   Year Month Day\n");
   printf ("---- ----- ---   ----- ------ ----   ---- ----- ---\n\n");
   
   print_util_2 (1733, 9, 19, 84, 10, 22);
   print_util_2 (1794, 12, 19, 84, 5, 0);

   print_util_2 (1800, 1, 1, 0, 0, 365);
   print_util_2 (1800, 1, 1, 0, 36, 0);
   print_util_2 (1800, 1, 1, 1, 0, 0);
   print_util_2 (1800, 7, 30, 0, 0, 2);
   print_util_2 (1800, 2, 28, 0, 0, 1);
   print_util_2 (1800, 1, 1, 0, 0, 0);
   print_util_2 (1933, 9, 30, 0, 1, 0);
   print_util_2 (1933, 9, 30, 0, 1, 1);

   printf ("\nTest 3. Test of birth_and_death_to_age () function.\n");
   printf ("  Birth Date       Death Date             Age\n");
   printf ("Year Month Day   Year Month Day   Years Months Days\n");
   printf ("---- ----- ---   ---- ----- ---   ----- ------ ----\n\n");
   
   print_util_3 (1733, 9, 19, 1818, 8, 11);
   print_util_3 (1794, 12, 19, 1879, 5, 19);
   print_util_3 (1800, 1, 1, 1801, 1, 1);
   print_util_3 (1800, 7, 30, 1800, 8, 1);
   print_util_3 (1901, 12, 31, 1902, 1, 1);
   print_util_3 (1800, 1, 1, 1800, 1, 1);
   print_util_3 (1780, 6, 15, 1753, 12, 18);
   print_util_3 (1933, 9, 30, 1933, 10, 30);
   print_util_3 (1933, 9, 30, 1933, 10, 31);

   printf ("\nTest 4. Test of function result consistency.\n");
   printf ("  Birth Date       Death Date             Age\n");
   printf ("Year Month Day  Year Month Day  Years Months Days Dif Func \n");
   printf ("---- ----- ---  ---- ----- ---  ----- ------ ---- --- -----\n\n");
   
   print_util_4 (1733, 9, 19, 1818, 8, 11, 84, 10, 22);
   print_util_4 (1794, 12, 19, 1879, 5, 19, 84, 5, 0);
   print_util_4 (1933, 9, 30, 1933, 10, 30, 0, 1, 0);
   print_util_4 (1800, 7, 30, 1800, 8, 1, 0, 0, 2);
   print_util_4 (1582, 10, 4, 1582, 10, 15, 0, 0, 1);
   print_util_4 (1800, 2, 26, 1851, 1, 15, 50, 10, 17);
   
   printf ("\nTest 5. Test of 'normalize_date ()' function.\n");
   printf ("  Input Date     Normalized Date\n");
   printf ("Year Month Day   Year Month Day\n");
   printf ("---- ----- ---   ---- ----- ---\n\n");

   for (i = -25; i < 26; i++)
       print_util_5 (1800, i, 1);
       
   printf ("\n");
   
   for (i = -35; i < 36; i++)
       print_util_5 (1900, 1, i);
       
   printf ("\n");
   
   print_util_5 (0, 0, 0);
   print_util_5 (-1, -1, -1);         
   
   printf ("\nEnd of birth-age-death function tests.\n");
   
   return;   
}

/* Auxiliary print functions */

void print_util_1 (int dy, int dm, int dd, int ay, int am, int ad)
{
   struct DATE_INFO death, age, birth;
   
   death = make_date (dy, dm, dd);
   age = make_date (ay, am, ad);
   birth = death_and_age_to_birth (&death, &age);
   
   printf ("%4d %5d %3d   %5d %6d %4d   %4d %5d %3d\n",
           death.year, death.month, death.day, 
           age.year, age.month, age.day,
           birth.year, birth.month, birth.day);
           
   return;        
}

void print_util_2 (int by, int bm, int bd, int ay, int am, int ad)
{
   struct DATE_INFO death, age, birth;
   
   birth = make_date (by, bm, bd);
   age = make_date (ay, am, ad);
   death = birth_and_age_to_death (&birth, &age);
   
   printf ("%4d %5d %3d   %5d %6d %4d   %4d %5d %3d\n",
           birth.year, birth.month, birth.day, 
           age.year, age.month, age.day,
           death.year, death.month, death.day);
           
   return;        
}

void print_util_3 (int by, int bm, int bd, int dy, int dm, int dd)
{
   struct DATE_INFO death, age, birth;
   
   birth = make_date (by, bm, bd);
   death = make_date (dy, dm, dd);
   age = birth_and_death_to_age (&birth, &death);
   
   printf ("%4d %5d %3d   %4d %5d %3d   %5d %6d %4d\n",
           birth.year, birth.month, birth.day, 
           death.year, death.month, death.day,
           age.year, age.month, age.day);
           
   return;        
}

void print_util_4 (int by, int bm, int bd, int dy, int dm, int dd, 
                   int ay, int am, int ad)
{
   char buff1 [2];
   char buff2 [6];
   struct DATE_INFO birth, age, death, b, a, d;
   
   b = make_date (by, bm, bd);
   d = make_date (dy, dm, dd);
   a = make_date (ay, am, ad);
   
   death = birth_and_age_to_death (&b, &a);
   strcpy (buff2, "BA->D");
   
   if (date_equal (&death, &d))
      strcpy (buff1, "   ");
   else
      strcpy (buff1, " * ");
         
   printf ("%4d %5d %3d  %4d %5d %3d  %5d %6d %4d %3s %5s\n",
           b.year, b.month, b.day, death.year, death.month, death.day,
           a.year, a.month, a.day, buff1, buff2);
              
   birth = death_and_age_to_birth (&d, &a);
   strcpy (buff2, "DA->B");
   
   if (date_equal (&birth, &b))
      strcpy (buff1, "   ");
   else
      strcpy (buff1, " * ");
         
   printf ("%4d %5d %3d  %4d %5d %3d  %5d %6d %4d %3s %5s\n",
           birth.year, birth.month, birth.day, d.year, d.month, d.day,
           a.year, a.month, a.day, buff1, buff2);

   age = birth_and_death_to_age (&b, &d);
   strcpy (buff2, "BD->A");
   
   if (date_equal (&age, &a))
      strcpy (buff1, "   ");
   else
      strcpy (buff1, " * ");
         
   printf ("%4d %5d %3d  %4d %5d %3d  %5d %6d %4d %3s %5s\n\n",
           b.year, b.month, b.day, d.year, d.month, d.day,
           age.year, age.month, age.day, buff1, buff2);

   return;           
}

void print_util_5 (int y, int m, int d)
{
   struct DATE_INFO in, out;
   
   in = make_date (y, m, d);
   out = normalize_date (&in);
   printf ("%4d %5d %3d   %4d %5d %3d\n", 
           y, m, d, out.year, out.month, out.day);
   
   return;           
}                   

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
