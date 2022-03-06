/* dtlt_142.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Test of a sample application for day-of-observance functions for
   the Netherlands.

   The following list of holidays is used for the Netherlands:

   1. New Year         (1 January).
   2. Good Friday      (the Friday before Easter Sunday).
   3. Easter Monday    (the Monday after Easter Sunday).
   4. Queen's Birthday (30 April).
   5. Liberation Day   (5 May in years evenly divisible by 5).
   6. Ascension Day    (forty days after Easter Sunday).
   7. Whit-Monday      (the Monday after Whit-Sunday).
   8. Prinsjesdag      (third Tuesday in September).
   9. Christmas        (25 December).
   10. Boxing Day      (26 December).

   This list is the result of compiling several sources, including
   correspondence with Constance Veening.
   
*/
   
#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

/* 
   Function prototypes, normally supplied in a header file 
   for a given application.
*/

struct DATE_INFO new_year (int year);
struct DATE_INFO good_friday (int year);
struct DATE_INFO easter_monday (int year);
struct DATE_INFO queens_birthday (int year);
struct DATE_INFO liberation_day (int year);
struct DATE_INFO ascension_day (int year);
struct DATE_INFO whit_monday (int year);
struct DATE_INFO prinsjesdag (int year);
struct DATE_INFO christmas (int year);
struct DATE_INFO boxing_day (int year);
void holiday_netherlands (int year);

/* Prototypes of auxiliary print functions */

void print_year_header (int year);
void print_date (char *name, struct DATE_INFO *date);

void main (void)
{
   int year;
   
   printf ("Holidays in the Netherlands, A.D. 1995 - 2000\n");

   for (year = 1995; year < 2001; year++)
       {
       print_year_header (year);
       holiday_netherlands (year);
       }

   return;
}

void print_year_header (int year)
{
   printf ("\n           Year - %4d\n\n", year);
   printf ("      Name         Year     Month      Day\n");
   printf ("----------------   ----   ----------   ---\n\n");
   
   return;
}

void print_date (char *name, struct DATE_INFO *date)
{
   printf ("%16s   %4d   %10s   %3d\n", 
           name, date->year, month_name (date->month), date->day);
           
   return;        
}

void holiday_netherlands (int year)
{
   struct DATE_INFO date;
   
   date = new_year (year);
   print_date ("New Year", &date);

   date = good_friday (year);   
   print_date ("Good Friday", &date);

   date = easter_monday (year);   
   print_date ("Easter Monday", &date);

   date = queens_birthday (year);   
   print_date ("Queen's Birthday", &date);

   if ( (year % 5) == 0)
      {
      date = liberation_day (year);
      print_date ("Liberation Day", &date);
      }
      
   date = ascension_day (year);   
   print_date ("Ascension Day", &date);

   date = whit_monday (year);   
   print_date ("Whit Monday", &date);

   date = prinsjesdag (year);   
   print_date ("Prinsjesdag", &date);

   date = christmas (year);   
   print_date ("Christmas", &date);

   date = boxing_day (year);   
   print_date ("Boxing Day", &date);
   
   return;
}

struct DATE_INFO new_year (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_JANUARY, 1);

   return (date);
}

struct DATE_INFO good_friday (int year)
{
   struct DATE_INFO date1, date2;

   date1 = easter (year);
   date2 = date_N_days_before_date (2, &date1);

   return (date2);
}

struct DATE_INFO easter_monday (int year)
{
   struct DATE_INFO date1, date2;

   date1 = easter (year);
   date2 = date_N_days_after_date (1, &date1);

   return (date2);
}

struct DATE_INFO queens_birthday (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_APRIL, 30);

   return (date);
}

struct DATE_INFO liberation_day (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_MAY, 5);

   return (date);
}

struct DATE_INFO ascension_day (int year)
{
   struct DATE_INFO date1, date2;

   date1 = easter (year);
   date2 = date_N_days_after_date (39, &date1);

   return (date2);
}

struct DATE_INFO whit_monday (int year)
{
   struct DATE_INFO date1, date2;

   date1 = easter (year);
   date2 = date_N_days_after_date (50, &date1);

   return (date2);
}

struct DATE_INFO prinsjesdag (int year)
{
   struct DATE_INFO date;

   date = Nth_DOW_of_month (3, DOW_TUESDAY, MONTH_SEPTEMBER, 
                            year);

   return (date);
}

struct DATE_INFO christmas (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_DECEMBER, 25);

   return (date);
}

struct DATE_INFO boxing_day (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_DECEMBER, 26);

   return (date);
}
