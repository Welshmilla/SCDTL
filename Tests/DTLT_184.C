/* dtlt_184.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Some tests of the 'Pax' 13-month calendar.

   The 'Pax' calendar was proposed by James Colligan in 1930. It is
   nominally a 13-month calendar which avoids the 'missing day' 
   problem and preserves the 7-day weekly cycle.
   
   This feat is accomplished by incorporating a feature more commonly 
   associated with lunar or luni-solar calendars, namely the
   intercalation of extra months to achieve a desired average year
   length over time. Most 13-month calendars focus on the immediate
   'extra' day and the 'problem' of eliminating it within the frame work 
   of a single year. The 'Pax' calendar is a clever way of avoiding this
   myopia.
   
   The calendar as proposed is structured in the following way:
   
   1. The calendar consists of a 400-year cycle, beginning in A.D. 1928.
   2. Common years:
      2.1. Common years consist of 13 months, each of 28 days.
      2.2. The new month is called 'Columbus', and is inserted
           between November and December. Columbus is therefore
           the 12th month, and December is the 13th month.
      2.3. The total number of days in a common year is 13 * 28 = 364.     
   3. Leap years:
      3.1. Leap years consist of 14 months, 13 of which consist of 28
           days and 1 of which consists of 7 days.
      3.2. The 'leap month' is called 'Pax', and follows Columbus. 
           Columbus is therefore the 12th month, Pax is the 13th month
           and December is the 14th month.
      3.3. The total number of days in a leap year is 13 * 28 + 7 = 371.
   4. The leap year rule is a bit complex. A year is a leap year if:
      4.1. The last 2 digits of the year are evenly divisible by 6.
      4.2. The last 2 digits of the year are '99'.
      4.3. The last 2 digits of the year are '00' and the year is NOT
           evenly divisible by 400.
   5. The first DOW of every week, month and year is Sunday.
   6. The leap year rule produces 71 leap years and 329 common years. 
      The total number of days is therefore 71 * 371 + 329 * 364 = 146097.
      This total number of days is the same as the total in 400 years
      under the Gregorian calendar. Thus, the average day length is the
      same, or 146097 / 400 = 365.2425 days per year.
   7. The problems with this calendar are:
      7.1. It is not very accurate for a solar calendar. Common years are
           365.2422 - 364 = 1.2422 days too short, while leap years are
           365.2422 - 371 = -5.7578 days too long. The 'trick' of this 
           calendar is to accumulate the roughly 1.25 days per year 
           error for 6 years, until it can be corrected with a unit week 
           of 7 days. This stunt preserves the order of the week,
           but at the expense of short-term accuracy. The over-all average
           is good, but the error at any given time is fairly large. The
           'Pax' calendar spends a lot of its time being out-of-sync with
           the solar year.
      7.2. Calculation with this calendar is more complex than usual.
      7.3. The calendar is not extensible to prior dates.
      7.4. The calendar is not defined for dates after A.D. 2327. 
      7.5. The month notation for December is not constant. This effect
           could have been avoided by making 'Pax' epagomenal rather 
           than intercalary. 
      7.6. The month notation for December could have been preserved
           without change by making 'Columbus' epagomenal rather than
           intercalary.
      7.7. While 'Pax' (Latin, 'peace') is probably not offensive to
           anyone but professional arms dealers, the choice of 'Columbus'
           for a month name brands the calendar as American and restricts
           its potential acceptance by the global community.   
*/

#include <stdio.h>

int pax_leap_year (int year);

void main (void)
{
   const double a = 365.2422;
   int y, ycnt, t, m;
   long yl, yc, yt;
   double ye, diff, ce;
   int tab1c [13] = {28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28};
   int tab1l [14] = {28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 7, 28};
   char *tab2c [13] = {"January", "February", "March", "April", "May",
                       "June", "July", "August", "September", "October",
                       "November", "Columbus", "December"};
   char *tab2l [14] = {"January", "February", "March", "April", "May",
                       "June", "July", "August", "September", "October",
                       "November", "Columbus", "Pax", "December"};
   
   printf ("Tests of the 'Pax' 13-month calendar.\n");
   printf ("\nTest 1. Test average year length.\n");
   printf ("Leap    LY\n");
   printf ("Year   Nbr.\n");
   printf ("----   ----\n\n");
   
   ycnt = 0;
   
   for (y = 1928; y < 2328; y++)
       {
       if (pax_leap_year (y))
          {
          ycnt++;
          printf ("%4d   %4d\n", y, ycnt);
          }
       }
   
   yl = (long) ycnt * 371L;
   yc = ((long) (400 - ycnt)) * 364L;
   yt = yl + yc;
   ye = (double) yt / 400.0;
   
   printf ("\n");
   printf ("Number of leap years   : %3d at 371 days/year = %6ld days.\n",
           ycnt, yl);
   printf ("Number of common years : %3d at 364 days/year = %6ld days.\n",
           (400 - ycnt), yc);
   printf ("Total days = %6ld in 400 years = %10.5lf days/year.\n", 
           yt, ye);

   printf ("\nTest 2. Structure of common and leap years.\n");
   printf ("Common year.\n");
   printf ("        Days in                Cumulative\n");
   printf ("Month    Month    Month Name      Days\n");
   printf ("-----   -------   ----------   ----------\n\n");
   
   t = 0;

   for (m = 1; m < 14; m++)
       {
       t += tab1c [m - 1];
       printf ("%5d   %7d   %10s   %10d\n", 
               m, tab1c [m - 1], tab2c [m - 1], t);
       }
       
   printf ("\nLeap year.\n");
   printf ("        Days in                Cumulative\n");
   printf ("Month    Month    Month Name      Days\n");
   printf ("-----   -------   ----------   ----------\n\n");
   
   t = 0;

   for (m = 1; m < 15; m++)
       {
       t += tab1l [m - 1];
       printf ("%5d   %7d   %10s   %10d\n", 
               m, tab1l [m - 1], tab2l [m - 1], t);
       }    

   printf ("\nTest 3. Test error in year length.\n");
   printf ("       --- Year Length ---   Actual-Pax    Cumulative\n");
   printf ("Year    Actual      Pax      Difference      Error\n");
   printf ("----   --------   --------   ----------   ----------\n\n");

   ce = 0.0;
   
   for (y = 1928; y < 2029; y++)
       {
       if (pax_leap_year (y))
          ye = 371.0;
       else
          ye = 364.0;
          
       diff = a - ye;
       ce += diff;
       
       printf ("%4d   %8.4lf   %8.4lf   %10.4lf   %9.4lf\n",
               y, a, ye, diff, ce);      
       }   
   
   printf ("\nEnd of 'Pax' calendar tests.\n");
   
   return;
}

/* Routine returns '1' if a year is a leap year by the 'Pax' calendar
   rule, and '0' if the year is a common year.
*/   

int pax_leap_year (int year)
{
   int x2;
   
   x2 = year % 100;
   
   if ((x2 % 6 == 0) && (x2 != 0))
      return (1);
   else
      {
      if (x2 == 99)
         return (1);
      else
         {
         if (x2 == 0)
            {
            if (year % 400 != 0)
               return (1);
            }
         }   
      }
      
   return (0);      
}
