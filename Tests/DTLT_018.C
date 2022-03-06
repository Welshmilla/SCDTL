/* dtlt_018.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'immovable feast' template function. This test
   is a sampling of largely ecclesiastical dates, and includes the
   routine for the 'movable' immovable feast of All Soul's Day.

   The test year is 1995. All dates can be verified with an almanac.   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void aux_print (struct DATE_INFO *date, char *name);
struct DATE_INFO circumcision (int year);
struct DATE_INFO epiphany (int year);
struct DATE_INFO candlemas (int year);
struct DATE_INFO saint_valentine (int year);
struct DATE_INFO saint_patrick (int year);
struct DATE_INFO anunciation (int year);
struct DATE_INFO april_fool (int year);
struct DATE_INFO may_day (int year);
struct DATE_INFO midsummer (int year);
struct DATE_INFO transfiguration (int year);
struct DATE_INFO assumption (int year);
struct DATE_INFO all_hallow_eve (int year);
struct DATE_INFO all_saint_day (int year);
struct DATE_INFO all_soul_day (int year);
struct DATE_INFO saint_martin (int year);
struct DATE_INFO present_virgin (int year);
struct DATE_INFO saint_nicholas (int year);
struct DATE_INFO christmas (int year);

void main (void)
{
   struct DATE_INFO date;
   
   printf ("\nTest of immovable feast days for 1995.\n\n");
   printf ("Feast Name             Date - 1995   Day of Week\n");
   printf ("--------------------   -----------   -----------\n\n");

   date = circumcision (1995);
   aux_print (&date, "Circumcision");
   
   date = epiphany (1995);
   aux_print (&date, "Epiphany");
   
   date = candlemas (1995);
   aux_print (&date, "Candlemas");
   
   date = saint_valentine (1995);
   aux_print (&date, "Saint Valentine");
   
   date = saint_patrick (1995);
   aux_print (&date, "Saint Patrick");
   
   date = anunciation (1995);
   aux_print (&date, "Anunciation");
   
   date = april_fool (1995);
   aux_print (&date, "April Fool");
   
   date = may_day (1995);
   aux_print (&date, "May Day");

   date = midsummer (1995);
   aux_print (&date, "Midsummer");

   date = transfiguration (1995);
   aux_print (&date, "Transfiguration");

   date = assumption (1995);
   aux_print (&date, "Assumption");

   date = all_hallow_eve (1995);
   aux_print (&date, "All Hallow Eve");

   date = all_saint_day (1995);
   aux_print (&date, "All Saint");

   date = all_soul_day (1995);
   aux_print (&date, "All Soul");

   date = saint_martin (1995);
   aux_print (&date, "Saint Martin");

   date = present_virgin (1995);
   aux_print (&date, "Present Virgin");

   date = saint_nicholas (1995);
   aux_print (&date, "Saint Nicholas");

   date = christmas (1995);
   aux_print (&date, "Christmas");

   printf ("\nEnd of test of immovable feast days.\n");
       
   return;  
}

void aux_print (struct DATE_INFO *date, char *name)
{
   char buff [81];
   int index;
   double jd;

   jd = date_to_JD0 (date);
   index = day_of_week_index_JD0 (jd);
   format_date_military (date, buff);
   printf ("%20s   %11s   %9s\n", name, buff, day_of_week_name (index));   
   
   return;
}

struct DATE_INFO circumcision (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_JANUARY, 1);
   
   return (date);
}

struct DATE_INFO epiphany (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_JANUARY, 6);
   
   return (date);
}

struct DATE_INFO candlemas (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_FEBRUARY, 2);
   
   return (date);
}

struct DATE_INFO saint_valentine (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_FEBRUARY, 14);
   
   return (date);
}

struct DATE_INFO saint_patrick (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_MARCH, 17);
   
   return (date);
}

struct DATE_INFO anunciation (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_MARCH, 25);
   
   return (date);
}

struct DATE_INFO april_fool (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_APRIL, 1);
   
   return (date);
}

struct DATE_INFO may_day (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_MAY, 1);
   
   return (date);
}

struct DATE_INFO midsummer (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_JUNE, 24);
   
   return (date);
}

struct DATE_INFO transfiguration (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_AUGUST, 6);
   
   return (date);
}

struct DATE_INFO assumption (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_AUGUST, 15);
   
   return (date);
}

struct DATE_INFO all_hallow_eve (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_OCTOBER, 31);
   
   return (date);
}

struct DATE_INFO all_saint_day (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_NOVEMBER, 1);
   
   return (date);
}

struct DATE_INFO all_soul_day (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_NOVEMBER, 2);
   
   if (is_day_of_week (&date, DOW_SUNDAY))
      date.day = 3;
      
   return (date);
}

struct DATE_INFO saint_martin (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_NOVEMBER, 11);
   
   return (date);
}

struct DATE_INFO present_virgin (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_NOVEMBER, 21);
   
   return (date);
}

struct DATE_INFO saint_nicholas (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_DECEMBER, 6);
   
   return (date);
}

struct DATE_INFO christmas (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_DECEMBER, 25);
   
   return (date);
}
