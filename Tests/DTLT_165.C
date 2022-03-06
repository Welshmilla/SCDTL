/* dtlt_165.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Test of the 'rule_8870 ()' function for determining a birth date
   from a death date and historical age.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

struct DATE_INFO rule_8870 (struct DATE_INFO *d, struct DATE_INFO *a);

void print_util_1 (int dy, int dm, int dd, int ay, int am, int ad);
void print_util_2 (int dy, int dm, int dd, int ay, int am, int ad);

void main (void)
{
   printf ("Tests of '8870' rule for determining birth dates.\n");
   printf ("Test 1. Correct calculations.\n");
   printf ("Death Date       Age      Birth Date\n");
   printf ("Year Mo Da   Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --   ---- -- --\n\n");

   print_util_1 (1818,  8, 11, 84, 10, 22);
   print_util_1 (1879,  5, 19, 84, 5, 0);
   print_util_1 (1900,  1,  1, 99, 1, 1);
   print_util_1 (1809, 12, 22, 63, 6, 5);
   
   printf ("\nTest 2. Incorrect calculations - uniform month.\n");
   printf ("Death Date       Age      Birth Date\n");
   printf ("Year Mo Da   Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --   ---- -- --\n\n");

   print_util_1 (1800, 8, 1, 0, 0, 2);
   print_util_1 (1904, 3, 1, 0, 0, 1);
   print_util_1 (1903, 3, 1, 0, 0, 1);
   
   printf ("\nTest 3. Test of zero in age units.\n");
   printf ("Death Date       Age      Birth Date\n");
   printf ("Year Mo Da   Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --   ---- -- --\n\n");

   print_util_1 (1800, 1, 1, 1, 1, 0);
   print_util_1 (1800, 1, 1, 1, 0, 1);
   print_util_1 (1800, 1, 1, 0, 1, 1);
   print_util_1 (1800, 1, 1, 0, 0, 1);
   print_util_1 (1800, 1, 1, 0, 1, 0);
   print_util_1 (1800, 1, 1, 1, 0, 0);
   print_util_1 (1800, 1, 1, 0, 0, 0); 

   printf ("\nTest 4. Test of un-normalized age units.\n");
   printf ("Death Date       Age        Birth Date\n");
   printf ("Year Mo Da   Year Mo  Da    Year Mo Da\n");
   printf ("---- -- --   ---- --- ---   ---- -- --\n\n");

   print_util_2 (1800, 1, 1, 0, 0, 100);
   print_util_2 (1800, 1, 1, 0, 0, 360);
   print_util_2 (1800, 1, 1, 0, 0, 365);
   print_util_2 (1800, 1, 1, 0, 0, 366);
   print_util_2 (1800, 1, 1, 0, 36, 0);
   print_util_2 (1800, 1, 1, 200, 0, 0);
   
   printf ("\nTest 5. Test of negative age units.\n");
   printf ("Death Date       Age      Birth Date\n");
   printf ("Year Mo Da   Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --   ---- -- --\n\n");

   print_util_1 (1700, 1, 1, 0, 0, -1);
   print_util_1 (1700, 1, 1, 0, -1, 0);
   print_util_1 (1700, 1, 1, -1, 0, 0);
   
   printf ("\nEnd of 'rule_8870 ()' function tests.\n");
   
   return;   
}

void print_util_1 (int dy, int dm, int dd, int ay, int am, int ad)
{
   struct DATE_INFO birth, death, age;
 
   death = make_date (dy, dm, dd);
   age = make_date (ay, am, ad);  
 
   birth = rule_8870 (&death, &age);
   printf ("%4d %2d %2d   %4d %2d %2d   %4d %2d %2d\n",
           death.year, death.month, death.day, 
           age.year, age.month, age.day, 
           birth.year, birth.month, birth.day);

   return;           
}

void print_util_2 (int dy, int dm, int dd, int ay, int am, int ad)
{
   struct DATE_INFO birth, death, age;
 
   death = make_date (dy, dm, dd);
   age = make_date (ay, am, ad);  
 
   birth = rule_8870 (&death, &age);
   printf ("%4d %2d %2d   %4d %3d %3d   %4d %2d %2d\n",
           death.year, death.month, death.day, 
           age.year, age.month, age.day, 
           birth.year, birth.month, birth.day);

   return;           
}

/* rule8870.c

   Routine implements the '8870' rule often used by genealogists
   to calculate a date of birth from a date of death and an age
   given in years, months and days.
   
   INPUTS:
   1. d, a pointer to a DATE_INFO structure containing the date of 
      death.
   2. a, a pointer to a DATE_INFO containing the age in years, months
      and days. The age is assumed to be a period of elapsed time, not
      a date.
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the 
      birth date calculated from the death date and age by the formula.
   NOTES:
   1. The basic information for this routine comes from Toke Norby
      of Aarhus, Denmark, who retrieved information regarding the
      '8870' formula from a Web page attributed to one J. P. Terry.
      According to Mr. Norby, the information about the formula is 
      no longer available on the Terry page (as of June 1997).
      
   2. The rule derives its name from the value of '8870' which is
      subtracted from a death date. The formula is a 'rule-of-thumb'
      for manual calculation, often used by genealogists. 
      
   3. The value of the 'magic number' of 8870 is derived by noting that
      88 = (100 - 12), and 70 = (100 - 30). In effect, the '88' adjusts
      the year value by 'carrying' 12 month units to 1 year unit. The
      '70' likewise adjusts the month value. The year is adjusted 
      correctly, since there are always 12 months in one (Gregorian) 
      year. The month may not be adjusted correctly, since the '70' 
      value in effect assumes a uniform 30-day month.

   4. In manual practice, subtraction of 8870 may be skipped in some
      cases. In such cases, however, the result requires normalization,
      and if 8870 is subtracted, the result is correct (by the rule)
      when normalized. Since normalization is required anyway, this 
      routine always performs the subtraction and the normalization.
      
   5. There are several sources of potential error in the practical
      application of this routine.
      
      5.1. The rule for counting age may be 'inclusive', rather than
           counting 'completed' age. That is, a person may be considered 
           to be 1 day old on his birthday, not 0 days old. A 1-day 
           discrepancy will result if this assumption is applied 
           by the person originally calculating the age, and not 
           observed by the person restoring the calculation later.
           
      5.2. The formula assumes a uniform 30-day month. This assumption
           can easily lead to error. Example: death date 1 August 1800,
           at age 2 days. 18000801 - 2 = 18000799, and the subtraction
           18000799 - 8870 = 17991929, which requires normalization to
           18000729 by subtracting 12 months and adding 1 year. The date
           of 29 July, however, is incorrect, since 2 days of age should
           produce 30 July. The result is incorrect because July has 31
           days, not the 30 assumed by the formula. Dates involving months 
           with 31 days can be in error by one day. Dates involving 
           February can be in error by 1 day (in leap years) or 2 days
           (in common years). 

           The routine attempts to normalize invalid dates produced
           by the formula, but the formula itself creates the errors. 
           
           Example: death date 1 March 1903, age 1 day. Hence,
           19030301 - 1 = 19030300, 19030300 - 8870 = 19021430. The
           routine first normalizes this result to year 1903, month 2, 
           day 30, then normalizes the result to year 1903, month 3,
           day 2. The ludicrous result is a birth date which follows
           the date of death. The error stems from the rule's assumption
           of a uniform 30-day month.
           
      5.3. The formula does not recognize the Julian-Gregorian boundary.
           Hence, in its most common application area, the formula will
           produce dates which require additional adjustment from 'New
           Style' to 'Old Style'.
           
   6. The input 'a' uses the DATE_INFO structure to contain a period
      of elapsed time (the 'age'), NOT a date. Any of the units may
      have the value of zero. Negative values for any of the units 
      may produce unpredictable results. The units are not required to
      be normalized, but unnormalized inputs may produce unexpected
      results. I.e., an age of 0 years, 0 months, 107 days will not
      be rejected as an invalid input.

   7. This routine performs the following validations:
   
      7.1. The input 'd' must be a valid Gregorian or Julian date.
      7.2. None of the year, month or day units of the input 'a' 
           may contain negative values.
           
      Invalid inputs cause the routine to return a date structure 
      consisting of zeroes for each unit {0, 0, 0}.
*/

#include "scdtl_2.h"

struct DATE_INFO rule_8870 (struct DATE_INFO *d, struct DATE_INFO *a)
{
   int ay, am, ad;
   long bl, al, dl;
   struct DATE_INFO bd;

   bd = make_date (0, 0, 0);
   
   if ((!valid_date_gregorian (d)) && (!valid_date_julian (d)))
      return (bd);
   
   ay = a->year;
   am = a->month;
   ad = a->day;
   
   if ((ay < 0) || (am < 0) || (ad < 0))
      return (bd);
   
   dl = (long) d->year * 10000L;
   dl += (long) d->month * 100L;
   dl += (long) d->day;
   
   al = (long) ay * 10000L;
   al += (long) am * 100L;
   al += (long) ad;
   
   bl = dl - al;
   bl -= 8870L;
   
   bd.year = (int) (bl / 10000L);
   bl = bl % 10000L;
   bd.month = (int) (bl / 100L);
   bd.day = (int) (bl % 100L);

   while (bd.month > 12)
         {
         bd.month -= 12;
         bd.year++;
         }
   
   while (bd.day > days_in_month_for_year (bd.year, bd.month))
         {
         bd.day -= days_in_month_for_year (bd.year, bd.month);
         bd.month++;
         }
   
   while (bd.month > 12)
         {
         bd.month -= 12;
         bd.year++;
         }      
 
   return (bd);  
}
