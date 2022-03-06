/* dtlt_175.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program tests functions related to conversions of local time 
   to and from UT/GMT.
   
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
int valid_HMS (struct HMS_INFO *hms);
double HMS_to_decimal_days (struct HMS_INFO *hms);
struct HMS_INFO decimal_days_to_HMS (double days);
double time_to_decimal_hours (struct TIME_INFO *t);
struct TIME_INFO decimal_hours_to_time (double dh);
struct TIME_INFO local_civil_time_to_UT 
       (struct TIME_INFO *lt, int hours, int minutes, int east_longitude, 
       int advanced_time);
struct TIME_INFO UT_to_local_civil_time
       (struct TIME_INFO *ut, int hours, int minutes, int east_longitude, 
       int advanced_time);
double local_civil_to_ut_JD 
       (double lcjd, int hours, int minutes, int east_longitude, 
       int advanced_time);
double ut_to_local_civil_JD
       (double utjd, int hours, int minutes, int east_longitude, 
       int advanced_time);

void print_util_1 (int h, int m, int s);
void print_util_2 (double dh);
void print_util_3 (int h, int m, int s, int zh, int zm, int el, int at);
void print_util_4 (char *loc, int zh, int zm, int el, int at);
void print_util_5 (char *loc, int zh, int zm, int el, int at);

void main (void)
{
   int i;
   
   printf ("Tests of routines concerned with local time.\n\n");
   printf ("Test 1. Inter-conversions of h-m-s to decimal hours.\n");
   printf ("Hr   Mn   Sc   Decimal Hours   Hr   Mn   Sc\n");
   printf ("--   --   --   -------------   --   --   --\n\n");

   for (i = -3; i < 27; i++)
       print_util_1 (i, 0, 0);

   printf ("\n");
          
   for (i = -3; i < 63; i++)
       print_util_1 (0, i, 0);    

   printf ("\n");
   
   for (i = -3; i < 63; i++)
       print_util_1 (0, 0, i);
       
   printf ("\n");
   
   for (i = -3; i < 63; i++)
       print_util_1 (23, 59, i);


   printf ("\nTest 2. Inter-conversions of decimal hours to h-m-s.\n");
   printf ("Decimal Hours   Hr   Mn   Sc   Decimal Hours\n");
   printf ("-------------   --   --   --   -------------\n\n");

   print_util_2 (-573.62);
   print_util_2 (609.06);
   print_util_2 (23.99972222);
   print_util_2 (0.5);
   print_util_2 (0.01666667);
   print_util_2 (0.000277778);

   printf ("\n");
   
   for (i = -3; i < 27; i++)
       print_util_2 ((double) i);

   printf ("\nTest 3. Inter-conversion of local civil and UT times.\n");
   printf ("Local Time   Universal    Local Time\n");
   printf ("Hr  Mn  Sc   Hr  Mn  Sc   Hr  Mn  Sc\n");
   printf ("--  --  --   --  --  --   --  --  --\n\n");
   
   print_util_3 (17,  0,  0, 5, 0, 0, 0);     /* 05:00:00 p.m. EST */
   print_util_3 (18,  0,  0, 5, 0, 0, 1);     /* 06:00:00 p.m. EDT */
   print_util_3 (22, 13, 56, 8, 0, 0, 0);     /* 10:13:56 p.m. PST */
   print_util_3 ( 0,  0, 12, 6, 0, 0, 1);     /* 12:12:00 a.m. CDT */
   print_util_3 ( 9, 22, 13, 0, 0, 0, 1);     /* 09:22:13 a.m. BST */
   print_util_3 (17,  0,  0, 9, 30, 1, 0);    /* 05:00:00 p.m. Cent. Aust */
   print_util_3 ( 2,  3,  5, 8, 0, 1, 0);     /* 02:03:05 a.m. China */
   print_util_3 ( 1, 16, 52, 5, 30, 1, 0);    /* 01:16:52 a.m. India */

   printf ("\nTest 4. Equivalent local times for selected cities.\n");
   printf ("Equivalent local times at 12:00 noon, Eastern Standard Time\n");
   printf ("                                 Local Time\n");
   printf ("          Location               Hr  Mn  Sc\n");
   printf ("------------------------------   --  --  --\n\n"); 
   
   print_util_4 ("Aberdeen, Scotland", 0, 0, 0, 0);
   print_util_4 ("Adelaide, Australia", 9, 30, 1, 0);
   print_util_4 ("Algiers, Algeria", 1, 0, 1, 0);
   print_util_4 ("Anchorage, Alaska", 10, 0, 0, 0);
   print_util_4 ("Ankara, Turkey", 2, 0, 1, 0);
   print_util_4 ("Asuncion, Paraguay", 4, 0, 0, 0);
   print_util_4 ("Auckland, New Zealand", 12, 0, 1, 0);
   print_util_4 ("Bangkok, Thailand", 7, 0, 1, 0);
   print_util_4 ("Belem, Brazil", 3, 0, 0, 0);
   print_util_4 ("Bogota, Colombia", 5, 0, 0, 0);
   print_util_4 ("Bombay, India", 5, 30, 1, 0);
   print_util_4 ("Brisbane, Australia", 10, 0, 1, 0);
   print_util_4 ("Canton, China", 8, 0, 1, 0);
   print_util_4 ("Chihuahua, Mexico", 6, 0, 0, 0);
   print_util_4 ("Djibouti", 3, 0, 1, 0);
   print_util_4 ("Georgetown, Guyana", 3, 45, 0, 0);
   print_util_4 ("Hobart, Tasmania", 10, 0, 1, 0);
   print_util_4 ("Jakarta, Indonesia", 7, 30, 1, 0);
   print_util_4 ("Los Angeles, California", 8, 0, 0, 0);
   print_util_4 ("Mazatlan, Mexico", 7, 0, 0, 0);
   print_util_4 ("Paramaribo, Surinam", 3, 30, 0, 0);
   print_util_4 ("Reykjavik, Iceland", 1, 0, 0, 0);
   print_util_4 ("Saint John, New Brunswick", 4, 0, 0, 0);
   print_util_4 ("Teheran, Iran", 3, 30, 1, 0);
   print_util_4 ("Tokyo, Japan", 9, 0, 1, 0);
   print_util_4 ("Yangon, Myanmar", 6, 30, 1, 0);
   
   printf ("\nTest 5. Equivalent local date/times for selected cities.\n");
   printf ("Equivalent local date/times for A.D. 1999 DEC 31 noon, EST.\n");
   printf ("                                 --- Local Date/Time ----\n");
   printf ("          Location               Year  Mo  Da  Hr  Mn  Sc\n");
   printf ("------------------------------   ----  --  --  --  --  --\n\n"); 
   
   print_util_5 ("Aberdeen, Scotland", 0, 0, 0, 0);
   print_util_5 ("Adelaide, Australia", 9, 30, 1, 0);
   print_util_5 ("Algiers, Algeria", 1, 0, 1, 0);
   print_util_5 ("Anchorage, Alaska", 10, 0, 0, 0);
   print_util_5 ("Ankara, Turkey", 2, 0, 1, 0);
   print_util_5 ("Asuncion, Paraguay", 4, 0, 0, 0);
   print_util_5 ("Auckland, New Zealand", 12, 0, 1, 0);
   print_util_5 ("Bangkok, Thailand", 7, 0, 1, 0);
   print_util_5 ("Belem, Brazil", 3, 0, 0, 0);
   print_util_5 ("Bogota, Colombia", 5, 0, 0, 0);
   print_util_5 ("Bombay, India", 5, 30, 1, 0);
   print_util_5 ("Brisbane, Australia", 10, 0, 1, 0);
   print_util_5 ("Canton, China", 8, 0, 1, 0);
   print_util_5 ("Chihuahua, Mexico", 6, 0, 0, 0);
   print_util_5 ("Djibouti", 3, 0, 1, 0);
   print_util_5 ("Georgetown, Guyana", 3, 45, 0, 0);
   print_util_5 ("Hobart, Tasmania", 10, 0, 1, 0);
   print_util_5 ("Jakarta, Indonesia", 7, 30, 1, 0);
   print_util_5 ("Los Angeles, California", 8, 0, 0, 0);
   print_util_5 ("Mazatlan, Mexico", 7, 0, 0, 0);
   print_util_5 ("Paramaribo, Surinam", 3, 30, 0, 0);
   print_util_5 ("Reykjavik, Iceland", 1, 0, 0, 0);
   print_util_5 ("Saint John, New Brunswick", 4, 0, 0, 0);
   print_util_5 ("Teheran, Iran", 3, 30, 1, 0);
   print_util_5 ("Tokyo, Japan", 9, 0, 1, 0);
   print_util_5 ("Yangon, Myanmar", 6, 30, 1, 0);   
   
   printf ("\nEnd of local time function tests.\n");
   
   return;   
}

void print_util_1 (int h, int m, int s)
{
   double dh;
   struct TIME_INFO t1, t2;
   
   t1 = make_time (h, m, s);
   dh = time_to_decimal_hours (&t1);
   t2 = decimal_hours_to_time (dh);
   printf ("%2d   %2d   %2d   %13.8lf   %2d   %2d   %2d\n",
           t1.hours, t1.minutes, t1.seconds, dh,
           t2.hours, t2.minutes, t2.seconds);
           
   return;            
}

void print_util_2 (double dh)
{
   double d2;
   struct TIME_INFO t;
   
   t = decimal_hours_to_time (dh);
   d2 = time_to_decimal_hours (&t);
   printf ("%13.8lf   %2d   %2d   %2d   %13.8lf\n",
           dh, t.hours, t.minutes, t.seconds, d2);
           
   return;          
}

void print_util_3 (int h, int m, int s, int zh, int zm, int el, int at)
{
   struct TIME_INFO lt1, lt2, ut;
   
   lt1 = make_time (h, m, s);
   ut = local_civil_time_to_UT (&lt1, zh, zm, el, at);
   lt2 = UT_to_local_civil_time (&ut, zh, zm, el, at);
   printf ("%2d  %2d  %2d   %2d  %2d  %2d   %2d  %2d  %2d\n",
           lt1.hours, lt1.minutes, lt1.seconds,
           ut.hours, ut.minutes, ut.seconds,
           lt2.hours, lt2.minutes, lt2.seconds);
           
   return;          
}

void print_util_4 (char *loc, int zh, int zm, int el, int at)
{
   struct TIME_INFO lt1, lt2, ut;
   
   lt1 = make_time (12, 0, 0);
   ut = local_civil_time_to_UT (&lt1, 5, 0, 0, 0);
   lt2 = UT_to_local_civil_time (&ut, zh, zm, el, at);
   printf ("%30s   %2d  %2d  %2d\n", 
           loc, lt2.hours, lt2.minutes, lt2.seconds);
           
   return;          
}

void print_util_5 (char *loc, int zh, int zm, int el, int at)
{
   double utjd, lcjd, jd0, frac;
   struct DATE_INFO date;
   struct TIME_INFO time;
   
   utjd = local_civil_to_ut_JD (2451544.0, 5, 0, 0, 0);
   lcjd = ut_to_local_civil_JD (utjd, zh, zm, el, at);
   jd0 = JD_date_part (lcjd);
   date = JD0_to_date (jd0);
   frac = JD_time_part (lcjd);
   time = fraction_to_time (frac);
   
   printf ("%30s   %4d  %2d  %2d  %2d  %2d  %2d\n", 
           loc, date.year, date.month, date.day, 
           time.hours, time.minutes, time.seconds);
           
   return;          
}

/* tm2dechr.c

   Utility routine to convert a time-of-day to its equivalent
   in decimal hours.
   
   INPUTS:
   1. t, pointer to a TIME_INFO structure, containing the time of
      day to convert to its equivalent in terms of decimal hours.

      Valid values are:
         t.hours   : 0 to 23.
         t.minutes : 0 to 59.
         t.seconds : 0 to 59.
               
      NOTE that the use of 60 or 61 'leap' seconds is specifically
      prohibited.
                
   OUTPUTS:
   1. Returned by routine, type double, the time of day expressed
      as decimal hours.
      
   NOTES:
   1. This routine converts a time-of-day. Do not confuse this 
      routine with routines which convert elapsed time, or which
      convert time-of-day to a special Julian Day number fraction.
   
   2. This routine assumes the use of a 24-hour clock. The convention
      for midnight is 0h 0m 0s. The alternate convention of 24h 0m 0s
      is expressly prohibited.
   
   3. This routine corrects the inputs to their respective ranges.
      Use the routine in this series, 'valid_time_24 ()', if validation
      prior to call is desired.
*/

#include "timeinfo.h"

double time_to_decimal_hours (struct TIME_INFO *t)
{
   double dh, dm, ds;
   int h, m, s;
   
   h = t->hours;
   m = t->minutes;
   s = t->seconds;
   
   if (h < 0)
      h = (-h);
      
   if (m < 0)
      m = (-m);
      
   if (s < 0)
      s = (-s);      
   
   dh = (double) (h % 24);
   dm = ((double) (m % 60)) / 60.0;
   ds = ((double) (s % 60)) / 3600.0;
   dh += (dm + ds);
   
   return (dh);
}

/* dechr2tm.c

   Utility routine to convert a time-of-day expressed in decimal hours
   to its equivalent, expressed as hours-minutes-seconds in a TIME_INFO
   structure.
   
   INPUTS:
   1. dh, type double, the time-of-day, expressed in decimal hours.
      Valid values are 0.0 to 23.99972222 (the decimal equivalent of 
      23 h, 59 m, 59 s).
         
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure containing the
      equivalent time-of-day expressed as hours-minutes-seconds.
      
   NOTES:
   1. The routine corrects out-of-range input. Positive inputs
      greater than or equal to 24.0 are converted to their modulo 24
      equivalent. Negative inputs are first converted to positive
      values by change of sign, and then converted to their modulo 24
      equivalent. Note that the correction enforces the convention
      that midnight is expressed as 0h 0m 0s.
*/

#include <math.h>
#include "timeinfo.h"

struct TIME_INFO decimal_hours_to_time (double dh)
{
   double f;
   struct TIME_INFO t;

   if (dh < 0.0)
      dh = (-dh);
      
   dh = fmod (dh, 24.0);           /* dh modulo 24.0 */
   t.hours = (int) dh;
   f = (dh - ((int) dh)) * 60.0;
   t.minutes = (int) f;
   f = (f - ((int) f)) * 60.0;
   t.seconds = (int) (f + 0.5);

   if (t.seconds > 59)
      {
      t.seconds = t.seconds % 60;
      t.minutes++;
      
      if (t.minutes > 59)
         {
         t.minutes = t.minutes % 60;
         t.hours++;
         
         if (t.hours > 23)
            t.hours = t.hours % 24;
         }
      }
      
   return (t);
}

/* lctm2utm.c

   Routine converts local civil time, expressed as a time-of-day in
   a TIME_INFO structure, to its equivalent time-of-day for UT
   (Universal Time), expressed as a TIME_INFO structure. For most
   practical applications, Greenwich Meridian Time (GMT) = UT.

   INPUTS:
   1. lt, pointer to a TIME_INFO structure, containing the local civil
      time to be converted. 
   2. hours, type int, the hours of displacement for the time zone
      in which the local time is expressed. Valid values are 0 through 15.
   3. minutes, type int, the minutes of displacement for the time zone
      in which the local time is expressed. Valid values are 0, 15, 30 
      and 45.
   4. east_longitude, type int, an indicator for the direction of
      displacement from the Greenwich Meridian. Values are:
      0 = longitude is WEST of Greenwich, or is the Greenwich Meridian.
      non-zero = longitude is EAST of Greenwich. 
      Longitude EAST of GM is equivalent to NEGATIVE signing of the
      inputs 'hours' and 'minutes'. Longitude WEST of GM, or GM itself,
      is equivalent to POSITIVE signing of 'hours' and 'minutes'.
   5. advanced_time, type int, an indicator for advanced time, also
      called 'daylight savings time', 'war time', 'summer time', etc.,
      which is an advancement of the local time by one hour, in
      addition to the displacement created by the local time zone.
   
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure, containing the
      equivalent time-of-day, expressed as UT.
         
   NOTES:
   1. The routine does NOT concern the DATE. If the conversion
      produces a time-of-day which is within another day, the change
      of day is NOT expressed by this routine.
      
   2. Local CIVIL time is the time used for most practical 
      applications, and is the time used within a time zone. It is
      NOT the same thing as local MEAN time, which is the 'actual'
      local time, corrected for the longitude of the location.
      
   3. The routine corrects the inputs 'hours' and 'minutes'.  Negative 
      arguments are converted to positive arguments by change of sign.
      Hour arguments are accepted modulo 15. Minute arguments greater
      than 45 are set to 45. Minute arguments which are not multiples
      of 15 are set to a multiple of 15.
*/

#include "scdtl_2.h"

struct TIME_INFO local_civil_time_to_UT 
       (struct TIME_INFO *lt, int hours, int minutes, int east_longitude, 
       int advanced_time)
{
   double dh, dhz;
   int h, m;
   struct TIME_INFO ut, utz;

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
   dh = time_to_decimal_hours (lt);
   
   if (advanced_time)
      dh -= 1.0;
      
   utz = make_time (h, m, 0);
   dhz = time_to_decimal_hours (&utz);   
      
   if (east_longitude)
      dh -= dhz;
   else
      dh += dhz;

   if (dh > 24.0)
      dh -= 24.0;
      
   if (dh < 0.0)
      dh += 24.0;
      
   ut = decimal_hours_to_time (dh);
   
   return (ut);                  
}

/* utm2lctm.c

   Routine converts Universal Time (UT), expressed as a time-of-day in
   a TIME_INFO structure, to its equivalent time-of-day for local
   civil time, expressed as a TIME_INFO structure. For most
   practical applications, Greenwich Meridian Time (GMT) = UT.

   INPUTS:
   1. lt, pointer to a TIME_INFO structure, containing the UT 
      time to be converted. 
   2. hours, type int, the hours of displacement for the time zone
      in which the local time is to be expressed. Valid values
      are 0 through 15.
   3. minutes, type int, the minutes of displacement for the time zone
      in which the local time is to be expressed. Valid values are
      0, 15, 30 and 45.
   4. east_longitude, type int, an indicator for the direction of
      displacement from the Greenwich Meridian. Values are:
      0 = longitude is WEST of Greenwich, or is the Greenwich Meridian.
      non-zero = longitude is EAST of Greenwich. 
      Longitude EAST of GM is equivalent to NEGATIVE signing of the
      inputs 'hours' and 'minutes'. Longitude WEST of GM, or GM itself,
      is equivalent to POSITIVE signing of 'hours' and 'minutes'.
   5. advanced_time, type int, an indicator for advanced time, also
      called 'daylight savings time', 'war time', 'summer time', etc.,
      which is an advancement of the local time by one hour, in
      addition to the displacement created by the local time zone.
   
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure, containing the
      equivalent time-of-day expressed as local civil time.
         
   NOTES:
   1. The routine does NOT concern the DATE. If the conversion
      produces a time-of-day which is within another day, the change
      of day is NOT expressed by this routine.
      
   2. Local CIVIL time is the time used for most practical 
      applications, and is the time used within a time zone. It is
      NOT the same thing as local MEAN time, which is the 'real'
      local time, corrected for the longitude of the location.
      
   3. The routine corrects the inputs 'hours' and 'minutes'.  Negative 
      arguments are converted to positive arguments by change of sign.
      Hour arguments are accepted modulo 15. Minute arguments greater
      than 45 are set to 45. Minute arguments which are not multiples
      of 15 are set to a multiple of 15.   
*/

#include "scdtl_2.h"

struct TIME_INFO UT_to_local_civil_time
       (struct TIME_INFO *ut, int hours, int minutes, int east_longitude, 
       int advanced_time)
{
   double dh, dhz;
   int h, m;
   struct TIME_INFO lt, ltz;
   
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
   dh = time_to_decimal_hours (ut);
   ltz = make_time (h, m, 0);
   dhz = time_to_decimal_hours (&ltz);
   
   if (east_longitude)
      dh += dhz;
   else
      dh -= dhz;
      
   if (advanced_time)
      dh += 1.0;
      
   if (dh > 24.0)
      dh -= 24.0;
      
   if (dh < 0.0)
      dh += 24.0;
      
   lt = decimal_hours_to_time (dh);
   
   return (lt);               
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

int valid_HMS (struct HMS_INFO *hms)
{
   int m, s;
   long h;
   
   h = hms->hours;
   m = hms->minutes;
   s = hms->seconds;
   
   if (h < 0L)
      return (0);
      
   if ( (m < 0) || (m > 59) )
      return (0);
      
   if ( (s < 0) || (s > 59) )
      return (0);       
   
   return (1);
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

struct HMS_INFO decimal_days_to_HMS (double days)
{
   struct HMS_INFO hms;
   double d, f, h, m, s;
   long hl, ml, sl;

   d = days;
   
   if (d < 0.0)
      d = (-d);
 
   h = d * 24.0;
   hl = (long) h;
   f = h - ((double) hl);
   m = f * 60.0;
   ml = (long) m;
   f = m - ((double) ml);
   s = f * 60.0 + 0.5;
   sl = (long) s;
   
   hms.hours = hl;
   hms.minutes = (int) ml;
   hms.seconds = (int) sl;

   if (hms.seconds == 60)
      {
      hms.seconds = 0;
      hms.minutes++;
      }
   
   if (hms.minutes == 60)
      {
      hms.minutes = 0;
      hms.hours++;
      }

   if (days < 0.0)
      hms.neg_sign = 1;
   else
      hms.neg_sign = 0;
            
   return (hms);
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
