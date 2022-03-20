/* dtlt_143.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Test of a sample application for day-of-observance functions for
   the mythical country of Upper Slobovia. Any resemblance to any
   actual country, living or dead, is entirely coincidental. The test
   demonstrates a method for dealing with the general problem of date
   overlap.

   There are two programs in this test. The first is this one, which 
   produces an unsorted data file of dates, DTLT_143.UST. The second 
   program, DTLT_144.C, reads a file, DTLT_143.SRT, which is assumed to 
   have been sorted by an external sort into ascending order by Julian 
   Day number, and produces a printed report by year.

   Here follows a list of holidays observed in Upper Slobovia, along
   with the rules for their observance. The list is given in alphabetical
   order by name of day, since the rules prevent systematic ordering by
   date:

   1. All Sole's Day. The Sunday closest to July 31. Slobovians wear 
      shoes on this day.
                      
   2. Antieaster. 180 days after Easter. Upper Slobovia is officially 
      an atheist state, and celebrates a cycle of dates, beginning with 
      Antilent and lasting until Antipentecost. The antimass is obligatory, 
      and features the famous 'Flatus Irae'.
                      
   3. Defenestration of Snozbury. The first Monday in August. Word of the 
      events in Prague finally reached Slobovia in 1862, whereupon several 
      Hussite janitors locked a supervisor in a first-floor closet with an 
      open window for five hours. 
      
   4. Eustace Phenetherbikan's Birthday. The 4th of August, but only in
      years which end in '3'. Eustace is often referred to as the 'Father 
      of Slobovia', but there is no actual record of child support payments.
      
   5. Flea Day. The 17th of September. The national insect is honored.
   
   6. Income Tax Day. The 25th of April. Slobovians who earned money during
      the previous year send it to the government on this day. Slobovians 
      who resided abroad during the year, and who derived more than half, 
      but less than three-quarters, of their income from agricultural sources
      may be entitled to file form YUPNDIRS, but see the instructions on 
      pages 541-657 for details.
      
   7. Wash Day. The fourth Tuesday in April. Slobovians wash clothes on 
      this day. Some minority sects also wash themselves. This day was
      originally celebrated on February 29 in the Julian calendar, but 
      the switch to the Gregorian calendar proved to be too confusing.
      
   8. The Zorch of Zipp.  The third Wednesday in September. The town of 
      Zipp celebrates a festival annually. The term 'zorch' refers to an 
      ancient Slobovian folk custom, and has no available English 
      translation. Lucky tourists may be able to schedule both this 
      festival and the Flea Fest in neighboring Nichevo on their trip.
      
   Note that the days of the week are given in English. The Slobovian
   names, and their English equivalents, are:
   
   English         Slobovian
   ----------      -----------
   Sunday          Dokk
   Monday          Sniezi
   Tuesday         Grumpi
   Wednesday       Sliepi
   Thursday        Dopi
   Friday          Baschfell
   Saturday        Hapi
   
*/
   
#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

/* 
   Function prototypes, normally supplied in a header file 
   for a given application.
*/

struct DATE_INFO all_sole_day (int year);
struct DATE_INFO anti_easter (int year);
struct DATE_INFO defenestration (int year);
struct DATE_INFO eustace (int year);
struct DATE_INFO flea_day (int year);
struct DATE_INFO income_tax (int year);
struct DATE_INFO washing_day (int year);
struct DATE_INFO zipp_zorch (int year);
void holiday_slobovia (int year);
void output_date (char *name, struct DATE_INFO *date);

FILE *stream;

void main (void)
{
   char *filename = "DTLT_143.UST";
   int year;
   
   stream = fopen (filename, "wt");

   if (stream == NULL)
      printf ("Cannot open file %s for text write. Abort.\n", filename);
   else
   {
      for (year = 1990; year < 2001; year++)
         holiday_slobovia(year);

      fclose(stream);
   }

   return;
}

void output_date (char *name, struct DATE_INFO *date)
{
   double jd;
   long jdl;
   
   jd = date_to_JD0 (date);
   jdl = (long) jd;
   fprintf (stream, "%10ld %4d %10s %2d %20s\n",
            jdl, date->year, month_name (date->month), date->day, name);

   return;        
}

void holiday_slobovia (int year)
{
   int y1;
   struct DATE_INFO date;
   
   date = all_sole_day (year);
   output_date ("All[Sole's[Day[[[[[[", &date);

   date = anti_easter (year);   
   output_date ("Antieaster[[[[[[[[[[", &date);

   date = defenestration (year);   
   output_date ("Defenestration[[[[[[", &date);

   y1 = year - ((year / 10) * 10);
   
   if (y1 == 3)
      {
      date = eustace (year);   
      output_date ("E.P.'s[Birthday[[[[[", &date);
      }
      
   date = flea_day (year);   
   output_date ("Flea[Day[[[[[[[[[[[[", &date);

   date = income_tax (year);   
   output_date ("Income[Tax[Day[[[[[[", &date);

   date = washing_day (year);   
   output_date ("Washing[Day[[[[[[[[[", &date);

   date = zipp_zorch (year);   
   output_date ("Zorch[of[Zipp[[[[[[[", &date);

   return;
}

struct DATE_INFO all_sole_day (int year)
{
   struct DATE_INFO date1, date2;

   date1 = make_date (year, MONTH_JULY, 31);
   date2 = DOW_closest_to_date (DOW_SUNDAY, &date1);

   return (date2);
}

struct DATE_INFO anti_easter (int year)
{
   struct DATE_INFO date1, date2;

   date1 = easter (year);
   date2 = date_N_days_after_date (180, &date1);

   return (date2);
}

struct DATE_INFO defenestration (int year)
{
   struct DATE_INFO date;

   date = Nth_DOW_of_month (1, DOW_MONDAY, MONTH_AUGUST, year);

   return (date);
}

struct DATE_INFO eustace (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_AUGUST, 4);

   return (date);
}

struct DATE_INFO flea_day (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_SEPTEMBER, 17);

   return (date);
}

struct DATE_INFO income_tax (int year)
{
   struct DATE_INFO date;

   date = make_date (year, MONTH_APRIL, 25);

   return (date);
}

struct DATE_INFO washing_day (int year)
{
   struct DATE_INFO date;

   date = Nth_DOW_of_month (4, DOW_TUESDAY, MONTH_APRIL, year);

   return (date);
}

struct DATE_INFO zipp_zorch (int year)
{
   struct DATE_INFO date;

   date = Nth_DOW_of_month (3, DOW_WEDNESDAY, MONTH_SEPTEMBER, year);

   return (date);
}
