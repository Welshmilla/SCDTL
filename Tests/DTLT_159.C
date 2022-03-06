/* dtlt_159.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines certain 'magic numbers' which are the number of days which
   separate some cycles in the Gregorian calendar.

   A given month and day date can occur on the same day of the week (DOW)
   in two different years, provided that certain conditions exist. 
   
   1. The number of days which separate the two dates must be evenly 
      divisible by 7, in order for the dates to occur on the same DOW.
      
   2. The dates must be separated by a number of days, 'n', which 
      represents an integral number of years between the two dates, so
      that the two dates occur on the same day and month.

   E.g., a 'source date', 1827 JAN 01, occurs on a Monday. The 'target 
   date', 50 years later, 1877 JAN 01, also occurs on a Monday. The 2 
   dates are separated by 18263 days, one of the 'magic numbers'. 
   
   The relation between the position of a leap day in the source sequence 
   and the position of a leap day in the target sequence defines a particular
   'magic number'. 
   
   E.g., the case of 18263 days defines (12 * 1461) + 731 days, which is 
   12 complete 'quad' units (1 quad = 365 + 365 + 365 + 366 days), plus
   one complete common year and one complete leap year (365 + 366 = 731).
   
   Two dates which can occur on the same month and day can only be separated
   by 0, 365, 366, 730, 731, 1095 or 1096 days, plus some multiple of 
   complete quads (1461 days). Within one century, this multiple is 
   restricted to the range of 0 to 24. The case of 0 is the degenerate
   situation in which a date is, by definition, equal to itself.

   Dates which fulfill these criteria occur in cycles separated by one quad
   in both source and target streams. E.g., the source date 1827 JAN 01 has
   a corresponding target date, 1877 JAN 01, 50 years later. But so does the
   day of JAN 01 in the years 1831, 1835, 1839, etc. This cycle exists for
   the period of time during which the particular conditions of the leap days
   permit it. In the source sequence, the necessary conditon is created in
   the year 1800, when, by the 100-year leap rule, 1800 is not a leap year.
   It is likewise terminated when the year 1900 in the target sequence is not
   a leap year. Intercalation creates or destroys a particular cycle, and
   failure to intercalate can also create or destroy a given cycle.
   
   Note that Test 4 involves multiple date conversions for about 18,000
   dates, and may take several minutes to run on slower machines.
*/

#include <stdio.h>
#include "scdtl_2.h"

/* 
   A structure specific to this program, used for moving information in
   Test 4.
*/
   
struct MATCH_INFO
{
   long jdl;
   double jd1;
   struct DATE_INFO date1;
   int index1;
   int valid1;
   double jd2;
   struct DATE_INFO date2;
   int index2;
   int valid2;
   int match;
};

struct MATCH_INFO  get_match_info (long jdl);
void print_info (struct MATCH_INFO *m);

void main (void)
{
   char buff1 [15], buff2 [15];
   int i, i1, i2, state;
   double jd1, jd2;
   long q, n, c, jdl, jdl_beg, jdl_end;
   long tab [7] = {0L, 365L, 366L, 730L, 731L, 1095L, 1096L};
   struct DATE_INFO date1, date2;
   struct MATCH_INFO m, mp;

   printf ("Some Gregorian calendar cycles.\n\n");   
   printf ("Test 1. Determine the magic numbers within one century.\n\n");
   printf ("Elapsed      Day      Magic\n");
   printf (" Quads    Remainder   Number\n");
   printf ("-------   ---------   ------\n\n");
   
   for (q = 0L; q < 25L; q++)
       {
       n = 1461L * q;
       
       for (i = 0; i < 7; i++)
           {
           c = n + tab [i];
           
           if ( (c % 7) == 0L)
              printf ("%7ld   %9ld   %6ld\n", q, tab [i], c);
           }
       }

   printf ("\nTest 2. Birth and death of one 50-year cycle, by years.\n");
   printf ("-------Source----------   ---------Target--------    DOW \n");
   printf ("    Date         DOW          Date         DOW      Match\n");
   printf ("-----------   ---------   -----------   ---------   -----\n\n");
   
   date1 = make_date (0, 1, 1);
   date2 = make_date (0, 1, 1);
   
   for (date1.year = 1799; date1.year < 1852; date1.year += 4)
       {
       jd1 = date_to_JD0 (&date1);
       i1 = day_of_week_index_JD0 (jd1);
       format_date_military (&date1, buff1);
       date2.year = date1.year + 50;
       jd2 = date_to_JD0 (&date2);
       i2 = day_of_week_index_JD0 (jd2);
       format_date_military (&date2, buff2);
       printf ("%11s   %9s   %11s   %9s", buff1, day_of_week_name (i1), 
               buff2, day_of_week_name (i2));
               
       if (i1 == i2)
          printf ("    Yes\n");
       else
          printf ("    No\n");   
       }
       
   printf ("\nTest 3. Same cycle, showing day difference.\n");
   printf ("----Source-------   -----Target------       Day\n");
   printf ("    Date      DOW      Date       DOW   Difference\n");
   printf ("-----------   ---   -----------   ---   ----------\n\n");
   
   date1 = make_date (0, 1, 1);
   date2 = make_date (0, 1, 1);
   
   for (date1.year = 1799; date1.year < 1852; date1.year += 4)
       {
       jd1 = date_to_JD0 (&date1);
       i1 = day_of_week_index_JD0 (jd1);
       format_date_military (&date1, buff1);
       date2.year = date1.year + 50;
       jd2 = date_to_JD0 (&date2);
       i2 = day_of_week_index_JD0 (jd2);
       format_date_military (&date2, buff2);
       printf ("%11s   %3s   %11s   %3s   %10.1lf\n", 
               buff1, day_of_week_abbreviation (i1), 
               buff2, day_of_week_abbreviation (i2), (jd2 - jd1));
       }
       
   printf ("\nTest 4. Same cycle, showing dates when match begins/ends.\n");
   printf ("------ DOWs Match -------   --- DOWs Do Not Match ---\n");
   printf ("Source Date   Target Date   Source Date   Target Date\n");
   printf ("-----------   -----------   -----------   -----------\n\n");
   
   date1 = make_date (1799, 1, 1);
   jd1 = date_to_JD0 (&date1);
   jdl_beg = (long) jd1;
   
   date1 = make_date (1852, 1, 1);
   jd1 = date_to_JD0 (&date1);
   jdl_end = (long) jd1;

   state = 0;             /* initial state */
      
   for (jdl = jdl_beg; jdl < jdl_end; jdl++)
       {
       m = get_match_info (jdl);

       switch (state)
              {
              case 0:
                   if (!m.match)
                      {
                      state = 1;
                      print_info (&m);
                      }
                   else
                      {
                      state = 2;
                      print_info (&m);
                      }
                      
                   break;
                   
              case 1:
                   if (m.match)
                      {
                      mp = get_match_info (jdl - 1L);
                      print_info (&mp);
                      print_info (&m); 
                      state = 2;     
                      }
                                      
                   break;
      
              case 2:
                   if (!m.match)
                      {
                      mp = get_match_info (jdl - 1L);
                      print_info (&mp);
                      print_info (&m);
                      state = 1;
                      }
                         
                   break;        
              }
       }    

   m = get_match_info (jdl_end - 1L);
   print_info (&m);
   
   printf ("\n\nEnd of Gregorian calendar cycle tests.\n");
   
   return;
}

/* 
   Auxiliary routine for Test 4. Accepts a JD# as a type long source date, 
   calculates the corresponding target date 50 years after the given source 
   date and determines if the DOW of the source date matches the DOW of 
   the target date. 
*/
   
struct MATCH_INFO get_match_info (long jdl)
{
   struct MATCH_INFO m;

   m.jdl = jdl;
   m.jd1 = (double) m.jdl;
   m.date1 = JD0_to_date (m.jd1);
   m.index1 = day_of_week_index_JD0 (m.jd1);
   m.date2 = make_date ((m.date1.year + 50), m.date1.month, m.date1.day);
   m.jd2 = date_to_JD0 (&(m.date2));
   m.index2 = day_of_week_index_JD0 (m.jd2);
   
   if (m.index1 == m.index2)
      m.match = 1;
   else
      m.match = 0;

   if (valid_date_gregorian (&(m.date1)))
      m.valid1 = 1;
   else
      m.valid1 = 0;
      
   if (valid_date_gregorian (&(m.date2)))
      m.valid2 = 1;
   else
      m.valid2 = 0;   
      
   return (m);   
}

/* 
   Auxiliary print routine for Test 4. Accepts information on two dates
   and prints it in the proper matching or non-matching columns. 
*/   
   
void print_info (struct MATCH_INFO *m)
{
   char *invalid = "- INVALID -";
   char *blank = " ";
   char buff [15];

   if (!m->match)
      printf ("%11s   %11s   ", blank, blank);
   
   if (m->valid1)
      {
      format_date_military (&(m->date1), buff);
      printf ("%11s   ", buff);
      }
   else
      printf ("%11s   ", invalid);
      
   if (m->valid2)
      {
      format_date_military (&(m->date2), buff);
      printf ("%11s\n", buff);
      }
   else
      printf ("%11s\n", invalid);   
      
   return;
}
