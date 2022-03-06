/* dtlt_178.c
     
   +-------------------------------------------+ 
   |   Copyright (C) 1995 by Lance W. Latham.  | 
   |         All rights reserved.              | 
   +-------------------------------------------+
     
   Program tests the 'age_in_years ()' function.
*/
     
#include <stdio.h>
#include <stdlib.h>
#include "scdtl_2.h"
     
int age_in_years (struct DATE_INFO *date1, struct DATE_INFO *date2);
     
void main (void)
{
   void print_util_0 (void);
   void print_util_1 (int y1, int m1, int d1, int y2, int m2, int d2); 
   void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2); 
   void print_util_3 (void);
     
   printf ("Test of 'age_in_years ()' function.\n\n"); 
   printf ("Test 1. Yearly increments.\n"); 
   print_util_0 ();
   print_util_1 (1980, 9, 22, 1978, 9, 22); 
   print_util_1 (1980, 9, 22, 1979, 9, 22); 
   print_util_1 (1980, 9, 22, 1980, 9, 22); 
   print_util_1 (1980, 9, 22, 1981, 9, 22); 
   print_util_1 (1980, 9, 22, 1982, 9, 22); 
   print_util_1 (1980, 9, 22, 1983, 9, 22);
     
   printf ("\nTest 2a. Calendar year boundary - negative age.\n"); 
   print_util_0 ();
   print_util_1 (1980, 1, 1, 1970, 12, 31); 
   print_util_1 (1980, 1, 1, 1971, 1, 1); 
   print_util_1 (1980, 1, 1, 1971, 1, 2);
     
   printf ("\nTest 2b. Calendar year boundary - positive age.\n"); 
   print_util_0 ();
   print_util_1 (1980, 1, 1, 1990, 12, 31); 
   print_util_1 (1980, 1, 1, 1991, 1, 1); 
   print_util_1 (1980, 1, 1, 1991, 1, 2);
     
   printf ("\nTest 3. Feb-Mar boundary, common year, common year.\n"); 
   print_util_0 ();
   print_util_1 (1900, 2, 28, 1950, 2, 27); 
   print_util_1 (1900, 2, 28, 1950, 2, 28); 
   print_util_1 (1900, 2, 28, 1950, 3, 1);
     
   printf ("\nTest 4. Feb-Mar boundary, common year, leap year.\n"); 
   print_util_0 ();
   print_util_1 (1803, 2, 28, 1852, 2, 27); 
   print_util_1 (1803, 2, 28, 1852, 2, 28); 
   print_util_1 (1803, 2, 28, 1852, 2, 29); 
   print_util_1 (1803, 2, 28, 1852, 3, 1);
     
   printf ("\nTest 5. Feb-Mar boundary, leap year, common year.\n"); 
   print_util_0 ();
   print_util_1 (1904, 2, 29, 1971, 2, 27); 
   print_util_1 (1904, 2, 29, 1971, 2, 28); 
   print_util_1 (1904, 2, 29, 1971, 3, 1);
     
   printf ("\nTest 6. Feb-Mar boundary, leap year, leap year.\n"); 
   print_util_0 ();
   print_util_1 (1776, 2, 29, 1992, 2, 27); 
   print_util_1 (1776, 2, 29, 1992, 2, 28); 
   print_util_1 (1776, 2, 29, 1992, 2, 29); 
   print_util_1 (1776, 2, 29, 1992, 3, 1);
     
   printf ("\nTest 7. Positive and negative years.\n"); 
   print_util_0 ();
   print_util_1 (1900, 1, 1, 2000, 1, 1); 
   print_util_1 (1900, 1, 1, -100, 1, 1); 
   print_util_1 (-200, 1, 1, 100, 1, 1); 
   print_util_1 (-400, 1, 1, -100, 1, 1);
     
   printf ("\nTest 8. Invalid dates.\n"); 
   print_util_3 ();
   print_util_2 (1900, 13, 1, 2000, 13, 1); 
   print_util_2 (1900, 1, 42, 2000, 1, 42);
     
   printf ("\nTest 9. Integer overflow.\n"); 
   print_util_3 ();
   print_util_2 (-12767, 1, 1, 19999, 1, 1); 
   print_util_2 (-12767, 1, 1, 20000, 1, 1); 
   print_util_2 (-12767, 1, 1, 20001, 1, 1);
     
   printf ("\nEnd of tests of 'age_in_years ()' function.\n");
     
   return;
}
     
void print_util_0 (void)
{
   printf ("Birth Date    Date Today     Age\n"); 
   printf ("-----------   -----------   -----\n\n");
     
   return;
}
     
void print_util_1 (int y1, int m1, int d1, int y2, int m2, int d2) 
{
   int age;
   struct DATE_INFO bday, today;
     
   bday = make_date (y1, m1, d1);
   today = make_date (y2, m2, d2);
     
   age = age_in_years (&bday, &today);
     
   printf ("%02d %3s %4d   %02d %3s %4d   %5d\n",
           d1, month_name_military (m1), y1, 
           d2, month_name_military (m2), y2, age);
     
   return;        
}
     
void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2) 
{
   int age;
   struct DATE_INFO bday, today;
     
   bday = make_date (y1, m1, d1);
   today = make_date (y2, m2, d2);
     
   age = age_in_years (&bday, &today);
     
   printf ("%02d %02d %6d   %02d %02d %6d   %6d\n",
           d1, m1, y1, d2, m2, y2, age);
     
   return;        
}
     
void print_util_3 (void)
{
   printf (" Birth Date     Date Today\n");
   printf ("dd mm yyyyyy   dd mm yyyyyy    Age\n"); 
   printf ("------------   ------------   ------\n\n");
     
   return;
}
     
/* ageinyrs.c
     
   +-------------------------------------------+ 
   |   Copyright (C) 1995 by Lance W. Latham.  | 
   |         All rights reserved.              | 
   +-------------------------------------------+
     
   Routine calculates the age of a person in years, given the birth 
   date, as of a second date.
     
   INPUTS:
   1. date1, pointer to a DATE_INFO structure containing the first
      date, typically a birthdate.
   2. date2, pointer to a DATE_INFO structure containing the second
      date, typically an anniversary date or current date.
     
   OUTPUTS:
   1. Returned by routine, the age in years, by the usual rules
      regarding the observance of birthdates in the 'Western' calendar.
     
   NOTES:
   1. The routine does not validate the inputs.
   2. The special case of 'date1' on 29 February in a leap year is 
      handled correctly. If 'date2' falls in a leap year, then the 
      anniversary date is regarded as 29 February. If 'date2' occurs 
      in a common year, the anniversary date is regarded as 28 February.
   3. The age is computed as 'unit years completed'. I.e., a person 
      is considered to be 0 years old until the anniversary date of 
      his first birth date. The age of children less than one year 
      of age is typically quoted in terms of units of months.
   4. The routine assumes that 'date2' occurs later than 'date1'.
      If this convention is not observed, the routine returns age in 
      terms of negative years, which respect a sort of backward age 
      count. No validation is performed for this situation, and no 
      warning is issued.
   5. The intended application of this routine is for relatively
      modern dates. The routine may be used with negative year 
      numbers, using the astronomical convention. In this case, 
      the routine may generate an overflow into negative numbers 
      if the difference is taken between a positive and a negative 
      year. No warning is issued in this case.
   6. This routine is expressly limited to dates in the 'Western' 
      (Julian and Gregorian) calendar.
*/
     
#include "scdtl_2.h"
     
int age_in_years (struct DATE_INFO *date1, struct DATE_INFO *date2) 
{
   int age;
   int y1, m1, d1, y2, m2, d2;
     
   y1 = date1->year;
   m1 = date1->month;
   d1 = date1->day;
   y2 = date2->year;
   m2 = date2->month;
   d2 = date2->day;
     
   age = (y2 - y1);
     
   if ((m1 == 2) && (d1 == 29) && (!gregorian_leap_year (y2)))
      d1 = 28;
     
   if (m2 == m1)
      {
      if (d2 < d1)
         age--;
      }
   else
      {
      if (m2 < m1)
         age--;
      }
     
   return (age);      
}
