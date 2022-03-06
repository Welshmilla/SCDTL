/* dtlt_103.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of the code for solving the general problem of the date
   on which the year in the Islamic calendar equals the year in
   the Gregorian calendar.
   
   Preliminary analysis shows that:
   
   1. The epoch of the Islamic calendar is 15 or 16 July 622 A.D.
   2. The Islamic calendar contains 354 days per year.
   3. The Gregorian calendar contains 365.2425 days per year.
   4. Therefore, the Islamic calendar is shorter than the Gregorian by
      11.2425 days.
   5. Therefore, the Islamic calendar gains a year every
      365.2425 / 11.2425 = 32.48765844 years.
   6. Therefore, to make up the initial 621 year differential will
      require 621 * 32.48765844 = 20174.83589 years.
   7. Therefore, we would expect the Islamic calendar year to catch
      the Gregorian calendar year about the year 621 + 20175 = 20796,
      as an initial ballpark guess. This will not be completely accurate,
      for two basic reasons:
      7.1. The Julian calendar was in operation for a portion of the
      interval, and this calendar used 365.25 days per year.
      7.2. The Islamic calendar actually contains a slightly larger
      number of days per year, on average, than indicated by (2) above.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "islam_2.h"

void main (void)
{
   double jd;
   int stop;
   long jdl;
   struct DATE_INFO idate, wdate;

   printf ("1. Test of initial analysis. Muharram 1 for A.H. 20786-20806\n");
   printf ("A.H.    --Western--\n");
   printf ("Year    Year  Mn Da\n");
   printf ("-----   ----- -- --\n\n");
   
   idate.month = 1;
   idate.day = 1;
   
   for (idate.year = 20786; idate.year < 20807; idate.year++)
       {
       jd = islamic_date_to_JD0 (&idate);
       wdate = JD0_to_date (jd);
       printf ("%5d   %5d %2d %2d\n",
               idate.year, wdate.year, wdate.month, wdate.day);
       }

/* 
   The last Islamic date in Test 1, 1 Muharram 20806, is equivalent 
   to 13 January 20808, which is about 2 years short. We know that
   about 33 years are required to make up a 1 year differential, so
   we start our scan at 33 years later, 20806 + 33 = 20839.
*/
       
   printf ("\n2. Test of next guess. Muharram 1 for A.H. 20839-20859\n");
   printf ("A.H.    --Western--\n");
   printf ("Year    Year  Mn Da\n");
   printf ("-----   ----- -- --\n\n");
   
   idate.month = 1;
   idate.day = 1;
   
   for (idate.year = 20839; idate.year < 20860; idate.year++)
       {
       jd = islamic_date_to_JD0 (&idate);
       wdate = JD0_to_date (jd);
       printf ("%5d   %5d %2d %2d\n",
               idate.year, wdate.year, wdate.month, wdate.day);
       }

/*
   We see in Test 2 the answer to our first question. 1 Muharram 20841
   in the Islamic calendar is 28 December 20841 in the Gregorian. This
   date is the first date on which the years in the two calendars are
   equivalent.
   
   Note that we were lucky. Either calendar can roll over to a new year
   and cause a year match. If the Gregorian calendar had been the one to
   roll over to a new year and cause the match, we would have needed 
   another test to determine the exact date, since we are tracking Islamic
   dates.
   
   Note that this equivalency lasts for only 4 days - 28, 29, 30 and 31
   December 20841 A.D. Then the Gregorian calendar rolls over to the year 
   20842 A.D., and the years are not equivalent again. The two calendars
   fall into a general synchronization of year numbers for about 33 years,
   then fall out of synchrony. We may expect the first occurrence of 
   desynchronization around the year 20841 + 33 = 20874, and exhaust all
   hope of year synchrony 33 years later, by 20874 + 33 = 20907.
*/

   printf ("\n3. Test of desynchrony. Muharram 1 for A.H. 20864-20884\n");
   printf ("A.H.    --Western--\n");
   printf ("Year    Year  Mn Da\n");
   printf ("-----   ----- -- --\n\n");
   
   idate.month = 1;
   idate.day = 1;
   
   for (idate.year = 20864; idate.year < 20884; idate.year++)
       {
       jd = islamic_date_to_JD0 (&idate);
       wdate = JD0_to_date (jd);
       printf ("%5d   %5d %2d %2d\n",
               idate.year, wdate.year, wdate.month, wdate.day);
       }

/*
   We see that 1 Muharram 20875 A. H. is 24 December 20874 A. D. This
   is the first instance of desynchrony, as predicted. This is not the
   end, but the beginning of the end. Eight days later, the Gregorian 
   calendar rolls over to a new year, and the two calendars again share
   the same year number. The passage of the years, however, reduces the
   period during which this synchrony of year numbers can operate, by
   about 11 days a year. Within 33 years, synchrony cannot occur at all.
   Thus, by the year 20874 + 33 = 20907, any year synchrony is impossible.
   
   The last test finds the LAST date on which the calendars share a
   common year number. It uses a different technique, identifying
   the Julian day number of 1 January 20908 A.D., a year which is past
   the 33-year limit, and then counting backwards in Julian Day numbers, 
   until an equivalent year is found. The first date encountered while 
   counting backwards is the last date encountered while counting forward.
   
   The date equivalence found is 20906-12-30 A.H. = 20906-1-10 A.D. This
   equivalence fits our prediction exactly.
*/

   printf ("\n4. Test for last equivalent year date.\n");
   printf ("--Islamic Date-   -Gregorian Date\n");
   printf ("Year  Month Day   Year  Month Day\n");
   printf ("----- ----- ---   ----- ----- ---\n\n");
      
   wdate.year = 20908;
   wdate.month = 1;
   wdate.day = 1;

   jd = date_to_JD0 (&wdate);
   stop = 0;
   
   while (!stop)
         {
         wdate = JD0_to_date (jd);
         idate = JD0_to_islamic_date (jd);
         
         if (idate.year == wdate.year)
            {
            printf ("%5d %5d %3d   %5d %5d %3d\n", 
                    idate.year, idate.month, idate.day,
                    wdate.year, wdate.month, wdate.day);
            stop = 1;
            }
         else
            {
            jdl = (long) jd;
            jdl--;
            jd = (double) jdl;
            }   
         }
   
   printf ("\nEnd of Islamic/Gregorian calendar year equivalence test.\n");
   
   return;
}
