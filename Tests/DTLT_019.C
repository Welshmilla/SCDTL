/* dtlt_019.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for selected 'movable feast' template functions.

   The test year is 1995.   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void aux_print_1 (struct DATE_INFO *date, char *name);
void aux_print_2 (void);

struct DATE_INFO collop_monday (int year);
struct DATE_INFO shrove_tuesday (int year);
struct DATE_INFO ash_wednesday (int year);
struct DATE_INFO chalk_sunday (int year);
struct DATE_INFO palm_sunday (int year);
struct DATE_INFO maundy_thursday (int year);
struct DATE_INFO good_friday (int year);
struct DATE_INFO hock_monday (int year);
struct DATE_INFO rousa (int year);
struct DATE_INFO repotine (int year);
struct DATE_INFO ascension (int year);
struct DATE_INFO pentecost (int year);
struct DATE_INFO whitmundy (int year);
struct DATE_INFO trinity (int year);
struct DATE_INFO corpus_christi (int year);
struct DATE_INFO hurling_silver_ball (int year);
struct DATE_INFO thanksgiving (int year);
struct DATE_INFO christ_the_king_catholic (int year);
struct DATE_INFO blue_fish_nets (int year);
struct DATE_INFO advent (int year);
struct DATE_INFO holy_family (int year);
struct DATE_INFO tutti_men (int year);
struct DATE_INFO fixed_easter (int year);
struct DATE_INFO kinderzeche (int year);
struct DATE_INFO sinterklass (int year);

void main (void)
{
   struct DATE_INFO date;
   
   printf ("1. Test of selected Easter cycle dates for 1995.\n\n");
   aux_print_2 ();

   date = collop_monday (1995);
   aux_print_1 (&date, "Collop Monday");
   
   date = shrove_tuesday (1995);
   aux_print_1 (&date, "Shrove Tuesday");
   
   date = ash_wednesday (1995);
   aux_print_1 (&date, "Ash Wednesday");
   
   date = chalk_sunday (1995);
   aux_print_1 (&date, "Chalk Sunday");
   
   date = palm_sunday (1995);
   aux_print_1 (&date, "Palm Sunday");
   
   date = maundy_thursday (1995);
   aux_print_1 (&date, "Maundy Thursday");
   
   date = good_friday (1995);
   aux_print_1 (&date, "Good Friday");

   date = easter (1995);
   aux_print_1 (&date, "Easter");

   date = hock_monday (1995);
   aux_print_1 (&date, "Hock Monday");

   date = rousa (1995);
   aux_print_1 (&date, "Rousa");

   date = repotine (1995);
   aux_print_1 (&date, "Repotine");

   date = ascension (1995);
   aux_print_1 (&date, "Ascension");

   date = pentecost (1995);
   aux_print_1 (&date, "Pentecost");

   date = whitmundy (1995);
   aux_print_1 (&date, "Whitmundy");

   date = trinity (1995);
   aux_print_1 (&date, "Trinity");

   date = corpus_christi (1995);
   aux_print_1 (&date, "Corpus Christi");

   printf ("\n2. Test of selected Nth-DOW rule dates for 1995.\n\n");
   aux_print_2 ();

   date = hurling_silver_ball (1995);
   aux_print_1 (&date, "Hurling Silver Ball");

   date = thanksgiving (1995);
   aux_print_1 (&date, "Thanksgiving");
   
   printf ("\n3. Test of selected last-DOW rule dates for 1995.\n\n");
   aux_print_2 ();

   date = christ_the_king_catholic (1995);
   aux_print_1 (&date, "Christ King RC");

   date = blue_fish_nets (1995);
   aux_print_1 (&date, "Blue Fish Nets");   

   printf ("\n4. Test of closest-DOW rule date for 1995.\n\n");
   aux_print_2 ();   

   date = advent (1995);
   aux_print_1 (&date, "Advent");

   printf ("\n5. Test of selected Nth-DOW-after rule dates for 1995.\n\n");
   aux_print_2 ();

   date = holy_family (1995);
   aux_print_1 (&date, "Holy Family");
   
   date = tutti_men (1995);
   aux_print_1 (&date, "Tutti Men");

   date = fixed_easter (1995);
   aux_print_1 (&date, "Fixed Easter");

   printf ("\n6. Test of selected Nth-DOW-before rule dates for 1995.\n\n");
   aux_print_2 ();

   date = kinderzeche (1995);
   aux_print_1 (&date, "Kinderzeche");

   date = sinterklass (1995);
   aux_print_1 (&date, "Sinterklass");

   printf ("\nEnd of test of movable feast days.\n");
       
   return;  
}

void aux_print_1 (struct DATE_INFO *date, char *name)
{
   char buff [81];
   double jd;
   int index;

   jd = date_to_JD0 (date);
   index = day_of_week_index_JD0 (jd);
   format_date_military (date, buff);
   printf ("%20s   %11s   %9s\n", name, buff, day_of_week_name (index));

   return;
}

void aux_print_2 (void)
{
   printf ("Feast Name             Date - 1995   Day of Week\n");
   printf ("--------------------   -----------   -----------\n\n");
   
   return;
}

/* Easter cycle date routines */

struct DATE_INFO collop_monday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (48, &date_1);
   
   return (date_2);
}

struct DATE_INFO shrove_tuesday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (47, &date_1);
   
   return (date_2);
}   

struct DATE_INFO ash_wednesday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (46, &date_1);
   
   return (date_2);
}

struct DATE_INFO chalk_sunday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (42, &date_1);
   
   return (date_2);
}   
   
struct DATE_INFO palm_sunday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (7, &date_1);
   
   return (date_2);
}
   
struct DATE_INFO maundy_thursday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (3, &date_1);
   
   return (date_2);
}
   
struct DATE_INFO good_friday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_before_date (2, &date_1);
   
   return (date_2);
}
   
struct DATE_INFO hock_monday (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (8, &date_1);
   
   return (date_2);
}

struct DATE_INFO rousa (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (24, &date_1);
   
   return (date_2);
}

struct DATE_INFO repotine (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (27, &date_1);
   
   return (date_2);
}

struct DATE_INFO ascension (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (39, &date_1);
   
   return (date_2);
}

struct DATE_INFO pentecost (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (49, &date_1);
   
   return (date_2);
}

struct DATE_INFO whitmundy (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (50, &date_1);
   
   return (date_2);
}

struct DATE_INFO trinity (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (56, &date_1);
   
   return (date_2);
}

struct DATE_INFO corpus_christi (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = date_N_days_after_date (60, &date_1);
   
   return (date_2);
}

/* Nth DOW routines */

/* Huling the Silver Ball - first Monday in February */

struct DATE_INFO hurling_silver_ball (int year)
{
   struct DATE_INFO date;
   
   date = Nth_DOW_of_month (1, DOW_MONDAY, MONTH_FEBRUARY, year);
   
   return (date);
}

/* Thanksgiving - fourth Thursday in November */

struct DATE_INFO thanksgiving (int year)
{
   struct DATE_INFO date;
   
   date = Nth_DOW_of_month (4, DOW_THURSDAY, MONTH_NOVEMBER, year);
   
   return (date);
}

/* Last DOW and last-DOW-but-one routines */

/* Feast of Christ the King, Roman Catholic - last Sunday in October */

struct DATE_INFO christ_the_king_catholic (int year)
{
   int n;
   struct DATE_INFO date;
   
   n = number_of_DOWs_in_month (DOW_SUNDAY, MONTH_OCTOBER, year);
   date = Nth_DOW_of_month (n, DOW_SUNDAY, MONTH_OCTOBER, year);
   
   return (date);
}

/* Festival of the Blue Fishing Nets - last Sunday but one in August */

struct DATE_INFO blue_fish_nets (int year)
{
   int n;
   struct DATE_INFO date;
   
   n = number_of_DOWs_in_month (DOW_SUNDAY, MONTH_AUGUST, year);
   n--;
   date = Nth_DOW_of_month (n, DOW_SUNDAY, MONTH_AUGUST, year);
   
   return (date);
}

/* Closest DOW routine */

/* Advent - Sunday closest to Saint Andrew's Day (30 November) */

struct DATE_INFO advent (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = make_date (year, MONTH_NOVEMBER, 30);
   date_2 = DOW_closest_to_date (DOW_SUNDAY, &date_1);
   
   return (date_2);
}

/* Nth DOW after date routines */

/* Feast of the Holy Family - the Sunday after Epiphany */

struct DATE_INFO holy_family (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = make_date (year, MONTH_JANUARY, 6);
   date_2 = Nth_DOW_after_date (1, DOW_SUNDAY, &date_1);
   
   if ( (date_2.year == date_1.year) && 
        (date_2.month == date_1.month) &&
        (date_2.day == date_1.day) )
        date_2 = Nth_DOW_after_date (2, DOW_SUNDAY, &date_1);
        
   return (date_2);
}

/* Appearance of the Tutti-men - second Tuesday after Easter */

struct DATE_INFO tutti_men (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = easter (year);
   date_2 = Nth_DOW_after_date (2, DOW_TUESDAY, &date_1);
   
   return (date_2);
}

/* Fixed Easter - first Sunday after second Saturday in April */

struct DATE_INFO fixed_easter (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = Nth_DOW_of_month (2, DOW_SATURDAY, MONTH_APRIL, year);
   date_2 = Nth_DOW_after_date (1, DOW_SUNDAY, &date_1);
   
   return (date_2);
}

/* Nth DOW before date routines */

/* Kinderzeche - the (first) Saturday before the third Monday in July */

struct DATE_INFO kinderzeche (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = Nth_DOW_of_month (3, DOW_MONDAY, MONTH_JULY, year);
   date_2 = Nth_DOW_before_date (1, DOW_SATURDAY, &date_1);
   
   return (date_2);
}

/* Appearance of Sinterklass - the Saturday before Saint Nicholas's Day */

struct DATE_INFO sinterklass (int year)
{
   struct DATE_INFO date_1, date_2;
   
   date_1 = make_date (year, MONTH_DECEMBER, 6);
   date_2 = Nth_DOW_before_date (1, DOW_SATURDAY, &date_1);
   
   return (date_2);
}
