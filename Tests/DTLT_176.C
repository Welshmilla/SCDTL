/* dtlt_176.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program tests the O. L. Harvey 'Scaliger Lunation' (SL) numbers for 
   Chinese New Year against published almanac date/times for new moons
   for recent years.
   
   Reference is O. L. Harvey, "Lunar Beads in a Chinese Necklace", 
   Chinese Culture, volume 23,  number 2, June 1982, pp 59-67.
   
   The Harvey paper essentially purports to reduce the tables published
   in "Chronological Tables of Chinese History", (Tung Tso-pin, Hong Kong
   University Press, 1960) to a more compact form which records the
   date of Chinese New Year for each year from -836 (837 B.C.) to 
   A.D. 2000. Harvey reduces the Julian Day number to an integer by
   the formula:
   
      SL# = INT (JD# / 29.530588)

   Harvey believes that the quotient of this simple division process
   merits the special moniker of 'Scaliger Lunation'. Harvey further states 
   (page 60) that, "The decimal fraction indicates the phase of the moon:
   if the decimal is 0.33 +/- .03 the date is new moon (if .83 +/- .03,
   full moon)." 
   
   There are two problems with Harvey's assumption that a fraction of 0.33
   is a reliable predictor of new moon. First, it is not true. Second, the
   error of 0.03 must be applied to the SL# when the JD# is 'reconstructed'.
   An error of 0.03 in the SL# means an error of 29.530588 * 0.03 days, or
   0.885918 days in the JD# reconstructed. This error is large enough to
   pitch the resulting JD# into either the previous calendar day or the 
   following calendar day, so the SL#, by throwing away the fraction, has
   an accuracy of a three-day range. This is adequate for an approximate
   prediction, but not adequate to reconstruct the JD# accurately.
   
   There is a substantial amount of variation in the time between two 
   lunations, so a given new moon date can NOT be predicted by this means.  
   It IS possible to use the quotient as a rough GUESS at a date, since 
   the relationship holds ON AVERAGE, even though it does NOT necessarily 
   hold in a given particular case.
   
   The Harvey numbers are somewhat in advance of the GMT date/times
   for new moons available in almanacs. This test program suggests that 
   the Harvey data is about 0.46 days, or about 11 hours, in advance of 
   GMT. It is likely that the Harvey figures represent new moon dates as
   observed in eastern China, which would be about 8 hours (not 11) in 
   advance of GMT.
*/

#include <stdio.h>
#include "scdtl_2.h"

struct HMS_INFO
{
   int neg_sign;
   long hours;
   int minutes;
   int seconds;
};

struct HMS_INFO make_HMS (int neg_sign, long hours, int minutes, int seconds);
double HMS_to_decimal_days (struct HMS_INFO *hms);
double ut_to_local_civil_JD
       (double utjd, int hours, int minutes, int east_longitude, 
       int advanced_time);

void main (void)
{

/* 1941, 1975 and 1990 through 1997 */

   double sln [10] = {82288.0, 82709.0, 82894.0, 82907.0, 82919.0, 
                      82931.0, 82944.0, 82956.0, 82969.0, 82981.0};
   double jdh [10], jda [10];                   
   double jd, frac, jd2, diff, sum;
   int i;
   struct DATE_INFO date, date2;
   struct TIME_INFO time, time2;
   
/* Date part (GMT) of almanac date/times for new moons */
   
   struct DATE_INFO adate [10] = {{1941, 1, 27}, {1975, 2, 11}, 
                                  {1990, 1, 26}, {1991, 2, 14},
                                  {1992, 2, 3}, {1993, 1, 22},
                                  {1994, 2, 10}, {1995, 1, 30},
                                  {1996, 2, 18}, {1997, 2, 7}};
                                  
/* Time part (GMT) of almanac date/times for new moons */
                                  
   struct TIME_INFO atime [10] = {{11,3,0}, {5, 17, 0},
                                  {19, 20, 0}, {17, 32, 0},
                                  {19, 0, 0}, {18, 27, 0},
                                  {14, 30, 0}, {22, 48, 0},
                                  {23, 30, 0}, {15, 7, 0}};
                                  
   printf ("Chinese New Year - Historical Data\n\n");
   printf ("Test 1. Selected reconstructed dates from Harvey.\n"); 
   printf ("  SL                    --- Equivalent ----\n");
   printf ("Number   Julian Day #   Year Mo Da Hr Mn Sc\n");
   printf ("------   ------------   ---- -- -- -- -- --\n\n");
   
   for (i = 0; i < 10; i++)
       {
       jd = (sln [i] + 0.33) * 29.530588;
       jdh [i] = jd;
       date = JD0_to_date (jd);
       frac = JD_time_part (jd);
       time = fraction_to_time (frac);
       printf ("%6.0lf   %12.4lf   %4d %2d %2d %2d %2d %2d\n",
                sln [i], jd, date.year, date.month, date.day,
                time.hours, time.minutes, time.seconds);
       }
       
   printf ("\nTest 2. Harvey compared to almanac.\n"); 
   printf ("-  Harvey  -   Almanac(GMT)    Difference\n");
   printf ("Julian Day #   Julian Day #   (H - A),days\n");
   printf ("------------   ------------   ------------\n\n");

   sum = 0.0;
      
   for (i = 0; i < 10; i++)
       {
       jd = jdh [i];
       date2 = adate [i];
       time2 = atime [i];
       jd2 = date_and_time_to_JD (&date2, &time2);
       jda [i] = jd2;
       diff = jd - jd2;
       sum += diff;
       printf ("%12.4lf   %12.4lf   %12.8lf\n", jd, jd2, diff);
       }
       
   printf ("\nSum of diff  :                %12.8lf\n", sum);
   printf ("Average diff :                %12.8lf\n", sum / 10.0);
            
   printf ("\nTest 3. Harvey compared to almanac, corrected for zone.\n"); 
   printf ("-  Harvey  -   Almanac(GMT)   Almanac+8hrs   Difference\n");
   printf ("Julian Day #   Julian Day #   Julian Day #   (H - A),days\n");
   printf ("------------   ------------   ------------   ------------\n\n");
   
   sum = 0.0;
   
   for (i = 0; i < 10; i++)
       {
       jd = jdh [i];
       jd2 = ut_to_local_civil_JD (jda [i], 8, 0, 1, 0);
       diff = jd - jd2;
       sum += diff;
       printf ("%12.4lf   %12.4lf   %12.4lf   %12.8lf\n", 
               jd, jda [i], jd2, diff);
       }        
   
   printf ("\nSum of diff  :                %12.8lf\n", sum);
   printf ("Average diff :                %12.8lf\n", sum / 10.0);
   
   printf ("\nTest 4. Harvey compared to almanac, corrected for diff.\n"); 
   printf ("-  Harvey  -   Almanac(GMT)   Almanac+11hr   Difference\n");
   printf ("Julian Day #   Julian Day #   Julian Day #   (H - A),days\n");
   printf ("------------   ------------   ------------   ------------\n\n");
   
   sum = 0.0;
   
   for (i = 0; i < 10; i++)
       {
       jd = jdh [i];
       jd2 = ut_to_local_civil_JD (jda [i], 11, 0, 1, 0);
       diff = jd - jd2;
       sum += diff;
       printf ("%12.4lf   %12.4lf   %12.4lf   %12.8lf\n", 
               jd, jda [i], jd2, diff);
       }        
   
   printf ("\nSum of diff  :                %12.8lf\n", sum);
   printf ("Average diff :                %12.8lf\n", sum / 10.0);
           
   printf ("\nEnd of Harvey Chinese New Year data test.\n");
                      
   return;                      
}

struct HMS_INFO make_HMS (int neg_sign, long hours, int minutes, int seconds)
{
   struct HMS_INFO hms;
   
   hms.neg_sign = neg_sign;
   hms.hours = hours;
   hms.minutes = minutes;
   hms.seconds = seconds;
   
   return (hms);
}

double HMS_to_decimal_days (struct HMS_INFO *hms)
{
   double days;
   long h;
   int m, s;

   h = hms->hours;
   m = hms->minutes;
   s = hms->seconds;
   
   if (h < 0L)
      h = (-h);
      
   if (m < 0)
      m = (-m);
      
   if (s < 0)
      s = (-s);      
   
   days = (double) h / 24.0;
   days += (double) m / 1440.0;
   days += (double) s / 86400.0;
      
   if (hms->neg_sign)
      days = (-days);
         
   return (days);
}

/* lc2utjd.c

   Routine converts a Julian Day number representing a local civil 
   time into the equivalent Julian Day number representing Universal
   Time (UT).
*/

double local_civil_to_ut_JD 
       (double lcjd, int hours, int minutes, int east_longitude, 
       int advanced_time)
{
   double utjd, ddays;
   int h, m;
   struct HMS_INFO hms;

   h = hours;
   m = minutes;
   
   if (h < 0)
      h = (-h);

   if (m < 0)
      m = (-m);
      
   if (m > 45)
      m = 45;   
      
   if ((m % 15) != 0)
      m = (m / 15) * 15;
      
   h = h % 15;
   
   if (advanced_time)
      h--;
      
   if (east_longitude)   
      hms = make_HMS (1, (long) h, m, 0);
   else
      hms = make_HMS (0, (long) h, m, 0);

/* Backstop possible negative value of hms.hours caused by subtraction
   for 'advanced_time'.
*/
   
   if (hms.hours < 0L)
      {
      hms.hours = (-hms.hours);
      hms.neg_sign = 1;
      }
         
   ddays = HMS_to_decimal_days (&hms);   
   utjd = lcjd + ddays;      
   
   return (utjd);                  
}

/* ut2lcjd.c

   Routine converts a Julian Day number representing a date/time
   expressed as Universal Time (UT) to an equivalent local civil 
   date/time, also expressed as a Julian Day number.
*/

double ut_to_local_civil_JD
       (double utjd, int hours, int minutes, int east_longitude, 
       int advanced_time)
{
   double ddays, lcjd;
   int h, m;
   struct HMS_INFO hms;
   
   h = hours;
   m = minutes;

   if (h < 0)
      h = (-h);

   if (m < 0)
      m = (-m);
      
   if (m > 45)
      m = 45;   
      
   if ((m % 15) != 0)
      m = (m / 15) * 15;
      
   h = h % 15;

   if (advanced_time)
      h++;
   
   if (east_longitude)
      hms = make_HMS (0, (long) h, m, 0);
   else
      hms = make_HMS (1, (long) h, m, 0);
      
   ddays = HMS_to_decimal_days (&hms);
   lcjd =  utjd + ddays;
   
   return (lcjd);               
}
