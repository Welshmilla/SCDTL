/* dtlt_170.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine tests the 'new_moon ()' and 'estimate_lunation_number ()'
   functions to determine the cause of 'skipping' when using solar
   years and months as inputs.
*/

#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>
#include "scdtl_2.h"

int estimate_lunation_number (int year, int month);
double new_moon (int ln);
double normalize_deg_angle (double angle);
double deg_to_rad (double angle);
double delta_t (double jd);

void main (void)
{
   int i;
   void print_util_1 (int year, int month);   
   void print_util_2 (int ln);

/* The lunation number estimation routine necessarily skips certain
   lunation numbers. Skips for some recent new moon dates are:
   
   1953 NOV 06, 1956 AUG 06, 1959 APR 07, 1964 OCT 05, 1967 JUN 08,
   1970 MAR 07, 1975 AUG 07, 1978 APR 07, 1986 JUN 07, 1989 MAR 07,
   1991 NOV 07, 1994 AUG 07 and 1997 APR 07. 
   
   This test shows the last 4 skips in the above partial list for 
   new moons.
*/

   printf ("Test 1. Showing skipped lunations for selected solar months.\n");
   printf ("Julian Day   Year    Month   Day   Hr   Mn   Sc\n");
   printf ("----------   -----   -----   ---   --   --   --\n\n");

   for (i = 1; i < 4; i++)
       print_util_1 (1989, i);

   printf ("\n");
          
   for (i = 10; i < 13; i++)
       print_util_1 (1991, i);     
   
   printf ("\n");
       
   for (i = 7; i < 10; i++)
       print_util_1 (1994, i);
   
   printf ("\n");
   
   for (i = 3; i < 6; i++)
       print_util_1 (1997, i);    

/* This test shows that successive lunation numbers give successive
   new moon dates, without 'skipping'.
*/
          
   printf ("\nTest 2. Lunation numbers and dates for 3 selected years.\n");
   printf ("LN    Julian Day   Year    Month   Day   Hr   Mn   Sc\n");
   printf ("---   ----------   -----   -----   ---   --   --   --\n\n");

   for (i = -729; i < -717; i++)
       print_util_2 (i);

   printf ("\n");
          
   for (i = -309; i < -297; i++)
       print_util_2 (i);    

   printf ("\n");
   
   for (i = -37; i < -24; i++)
       print_util_2 (i);   
      
   printf ("\nEnd of new moon routine tests.\n");
   
   return;                          
}

void print_util_1 (int year, int month)
{
   double jd, frac;
   int ln;
   struct DATE_INFO date;
   struct TIME_INFO time;

   ln = estimate_lunation_number (year, month);
   jd = new_moon (ln);
   jd -= (delta_t (jd) / 86400.0);
   date = JD0_to_date (jd);
   frac = JD_time_part (jd);
   time = fraction_to_time (frac);
   printf ("%10.1lf   %5d   %5d   %3d   %2d   %2d   %2d\n", 
           jd, date.year, date.month, date.day,
           time.hours, time.minutes, time.seconds);
           
   return;           
}

void print_util_2 (int ln)
{
   double jd, frac;
   struct DATE_INFO date;
   struct TIME_INFO time;

   jd = new_moon (ln);
   jd -= (delta_t (jd) / 86400.0);
   date = JD0_to_date (jd);
   frac = JD_time_part (jd);
   time = fraction_to_time (frac);
   printf ("%3d   %10.1lf   %5d   %5d   %3d   %2d   %2d   %2d\n", 
           ln, jd, date.year, date.month, date.day,
           time.hours, time.minutes, time.seconds);
           
   return;           
}

/* new_moon.c

   Routine returns the Julian Day number, as a type double, of the
   time of the new moon, where time is expressed as Dynamical Time (TD).
   
   INPUTS:
   1. ln, type int, the lunation number. This number is the number
      of the 'ln' th lunation since the epoch of 2000.0 . The value
      of 'ln' = 0 represents the new moon of A.D. 2000 JAN 06. Negative
      values represent dates before the epoch.
       
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number of the
      'ln' th lunation since the epoch of 2000.0 . The fractional part
      of the JD# is, in general, non-zero, and contains significant 
      information pertaining to the time of day.
       
   NOTES:
   1. The output of this routine can be corrected to Universal Time 
      (UT), which is GMT, for most practical purposes. The correction 
      involves the use of the routine, 'delta_t ()' in this series, 
      which returns the number of seconds of difference between TD 
      and UT. This difference is calculated by formula. It should be 
      noted that the actual variation is unpredictable to some degree, 
      since the mechanism causing variation of the rotation of the Earth 
      is not fully understood.
*/

double new_moon (int ln)
{
   int i;
   double a [15], corr, acorr;
   double dln, t, t2, t3, t4, jde;
   double e, m, mp, f, omega;
   double mp2, mp3, f2, m2;

   dln = (double) ln;   
   t = dln / 1236.85;
   t2 = t * t;
   t3 = t2 * t;
   t4 = t3 * t;
   jde = 2451550.09765;
   jde += 29.530588853 * dln;
   jde += 0.0001337 * t2;
   jde += 0.000000150 * t3;
   jde += 0.00000000073 * t4;
   
   e = 1.0 - (0.002516 * t) - (0.0000074 * t2);
   m = 2.5534 + (29.10535669 * dln) - (0.0000218 * t2) - (0.00000011 * t3);
   mp = 201.5643 + (385.81693528 * dln) + (0.0107438 * t2) + 
        (0.00001239 * t3) + (0.000000058 * t4);
   f = 160.7108 + (390.67050274 * dln) - (0.0016341 * t2) - 
       (0.00000227 * t3) + (0.000000011 * t4);
   omega = 124.7746 - (1.56375580 * dln) + (0.0020691 * t2) + 
           (0.00000215 * t3);

   m = normalize_deg_angle (m);
   mp = normalize_deg_angle (mp);
   f = normalize_deg_angle (f);
   omega = normalize_deg_angle (omega);
   
   a [1] = 299.77 + (0.107408 * dln) - (0.009173 * t2);
   a [2] = 251.88 + (0.016321 * dln);
   a [3] = 251.83 + (26.651886 * dln);
   a [4] = 349.42 + (36.412478 * dln);
   a [5] = 84.66 + (18.206239 * dln);
   a [6] = 141.74 + (53.303771 * dln);
   a [7] = 207.14 + (2.453732 * dln);
   a [8] =  154.84 + (7.306860 * dln);
   a [9] = 34.52 + (27.261239 * dln);
   a [10] = 207.19 + (0.121824 * dln);
   a [11] = 291.34 + (1.844379 * dln);
   a [12] = 161.72 + (24.198154 * dln);
   a [13] = 239.56 + (25.513099 * dln);
   a [14] = 331.55 + (3.592518 * dln);

   m = deg_to_rad (m);
   mp = deg_to_rad (mp);
   f = deg_to_rad (f);
   omega = deg_to_rad (omega);

   mp2 = 2.0 * mp;
   mp3 = 3.0 * mp;
   f2 = 2.0 * f;
   m2 = 2.0 * m;
   
   corr = (-0.40720) * sin (mp);
   corr += 0.17241 * e * sin (m);
   corr += 0.01608 * sin (mp2);
   corr += 0.01039 * sin (f2);
   corr += 0.00739 * e * sin (mp - m);
   corr += (-0.00514) * e * sin (mp + m);
   corr += 0.00208 * e * e * sin (m2);
   corr += (-0.00111) * sin (mp - f2);
   corr += (-0.00057) * sin (mp + f2);
   corr += 0.00056 * e * sin (mp2 + m);
   corr += (-0.00042) * sin (mp3);
   corr += 0.00042 * e * sin (m + f2);
   corr += 0.00038 * e * sin (m - f2);
   corr += (-0.00024 * e) * sin (mp2 - m);
   corr += (-0.00017) * sin (omega);
   corr += (-0.00007) * sin (mp + m2);
   corr += 0.00004 * sin (mp2 - f2);
   corr += 0.00004 * sin (3.0 * m);
   corr += 0.00003 * sin (mp + m - f2);
   corr += 0.00003 * sin (mp2 + f2);
   corr += (-0.00003) * sin (mp + m + f2);
   corr += 0.00003 * sin (mp - m + f2);
   corr += (-0.00002) * sin (mp - m - f2);
   corr += (-0.00002) * sin (mp3 + m);
   corr += 0.00002 * sin (4.0 * mp);
    
   for (i = 1; i < 15; i++)
       a [i] = deg_to_rad (a [i]);
          
   acorr  = 0.000325 * sin (a [1]);
   acorr += 0.000165 * sin (a [2]);
   acorr += 0.000164 * sin (a [3]);
   acorr += 0.000126 * sin (a [4]);
   acorr += 0.000110 * sin (a [5]);
   acorr += 0.000062 * sin (a [6]);
   acorr += 0.000060 * sin (a [7]);
   acorr += 0.000056 * sin (a [8]);
   acorr += 0.000047 * sin (a [9]);
   acorr += 0.000042 * sin (a [10]);
   acorr += 0.000040 * sin (a [11]);
   acorr += 0.000037 * sin (a [12]);
   acorr += 0.000035 * sin (a [13]);
   acorr += 0.000023 * sin (a [14]);    
   
   jde += corr + acorr;
   
   return (jde);   
}

/* estlunno.c

   Routine calculates an estimate of the number 'n', which is the nth 
   instance of a lunation (the time between 2 succesive new moons) since
   the epoch 2000.0 . Negative values of 'n' represent years before 
   the epoch. The value 'n' = 0 represents the new moon which occurs
   on A.D. 2000 JAN 6.
   
   INPUTS:
   1. year, type int, the year in the Western calendar, using the
      astronomical convention that the year 'N' B.C. is given as 
      -(N + 1).
      
   2. month, type int, the month in the Western calendar. Valid values 
      are 1 through 12.
      
   OUTPUTS:
   1. Returned by routine, type int, an estimate of the lunation number
      for the given year and month.
      
   NOTES:
   1. The routine returns a value of '0' for invalid month. No other
      validation is performed, and no warning is issued in this case.
      
   2. The output of this routine can be used with the lunar phase
      routines in this series, such as 'new_moon (), to obtain a
      date for the 'n'th instance of a given lunar phase.
      
   3. WARNING. The moon follows its own schedule, and is no respecter 
      of the solar year, or its arbitrary divisions, the solar months.
      
      A given lunar phase can occur twice in any month except February.
      Likewise, a given luanr phase may not occur at all in February or
      any 30-day month. Hence, it follows that this routine MUST return
      values for certain years and months, such that the calculated year
      and month of a given lunar phase do NOT match the year and month
      input to this routine.
      
      The year 1997 is an example:
      
      Year   Month   ELN   Date of new moon
      ----   -----   ---   ----------------
      
      1997     1     -37   1997 JAN 09
      1997     2     -36   1997 FEB 07
      1997     3     -35   1997 MAR 09
      1997     4     -33   1997 MAY 06  <-+  <- value of -34 'missing'
      1997     5     -32   1997 JUN 05    |
      1997     6     -31   1997 JUL 04    | input month does not
      1997     7     -30   1997 AUG 03    | match output month
      1997     8     -29   1997 SEP 01    |
      1997     9     -28   1997 OCT 01  <-+
      1997    10     -27   1997 OCT 31      <- 2 NM's restore matching
      1997    11     -26   1997 NOV 30
      1997    12     -25   1997 DEC 29
      
   The new moon of 1997 APR 07 is missed, since the associated value of
   ELN, -34, is not generated for the inputs of (1997, 4). The subsequent
   values of ELN are one greater than they 'should' be, until the occurrence
   of two new moons in October of 1997 restores the match between input and
   output months.
   
   The immediate mathematical cause of the 'missing' value for APR 1997
   is the fact that the absolute value of the floating point value of ELN
   is less than 33.5, and is not rounded up to 34.
   
   This is not a failure of the rounding process or the estimate. Any
   correction procedure which generated a value of -34 for (1997, 4)
   would also have to generate two successive values for ELN which
   corresponded to two successive new moons, both in the same month of
   October 1997. Whenever 13 lunations occur within one solar year,
   the convenient assumption of a one-to-one correspondence between 
   solar months and lunations does not apply.
   
   This routine generates such 'missing' numbers on a regular and periodic
   basis. One recent series would be the new moons of 1997 APR 07,
   1994 AUG 07, 1991 NOV 07 and 1989 MAR 07. The dates are separated by
   alternating intervals of roughly 975 or 1004 days, corresponding to 
   33 or 34 lunations. This period is related to the interval of 2.5 to 3
   years used by early luni-solar calendars for intercalation. 
*/
   
int estimate_lunation_number (int year, int month)
{
   double yr, deln;
   int eln;

   if ((month < 1) || (month > 12))
      return (0);

   yr = (double) (year) + ((double) (month - 1) + 0.5) / 12.0;
   deln = (yr - 2000.0) * 12.3685;
   
   if (deln < 0.0)
      {
      deln = (-deln);
      eln = (int) (deln + 0.5);
      eln = (-eln);
      }
   else
      eln = (int) (deln + 0.5);                           

   return (eln);
}

/* norm_deg.c

   Routine normalizes an angle given in degrees to the range of 
   0 to 360 degrees. Positive angles are reduced to the equivalent
   angle in the range. Negative angles are converted to the equivalent
   positive angle.
*/

#include <math.h>

double normalize_deg_angle (double angle)
{
   double out;
   
   out = fmod (angle, 360.0);

   if (out < 0.0)
      out += 360.0;
   
   return (out);
}

/* deg2rad.c

   Routine converts an angle expressed as degrees to the equivalent
   angle expressed as radians.
 */
 
#include <math.h>

double deg_to_rad (double angle)
{
   return (angle * (M_PI / 180.0));
}

/* delta_t.c

   Returns 'delta T', which is the difference between TD (Dynamic Time) 
   and UT (Universal Time), as delta T = TD - UT. UT is based on the
   rotation of the Earth. The speed of the rotation is variable, and 
   has been, in general, decreasing in historical times. The decrease 
   occurs with irregularities which are not predictable at this time. 
   Hence, UT is not a uniform time measure.
   
   From 1960 to 1984, astronomers used Ephemeris Time (ET), based on
   the laws of dynamics as uniform time scale. In 1984, this scale
   was replaced by Dynamical Time (TD), which is defined by atomic clocks.
   There is a distinction between Barycentric Dynamical Time (TDB) and
   Terrestrial Dynamical Time (TDT). The two times differ by 0.0017 
   seconds, at the most, and can be considered equivalent for our purposes.
   The difference is attributable to a relativistic effect of the motion
   of Earth in its elliptial orbit around the sun.
   
   For the years 1871 through 1901, delta T is negative. In other cases,
   delta T is positive, and a time defined by UT is later than a time
   in TD having the same numerical value.
   
   This routine returns delta T based upon formulae apppearing in
   several different sources.
   
   Stephenson and Houlden ('Atlas of Historical Eclipse Maps', 
   Cambridge University Press, 1986, page x) give two formulae for 
   delta T in the past:
   
   delta T = 1830 - 405 e + 46.5 e^2, for years before A.D. 948
   delta T = 22.5 T^2, for years A.D. 948 - 1600

   where e is the number of centuries from A.D. 948, and T is the
   number of centuries from A.D. 1850.
      
   For the years A.D. 1620 through 1992, a table, based on the
   'Astronomical Almanac' for 1988, is used. The table contains
   values for even-numbered years, and the odd-numbered years
   are linearly interpolated.
   
   For years after 1992, the formula:
   
   delta T = -48.84 + 0.00325 * (year - 1810)^2
   
   is used. This formula is based upon one given by Morrison and
   Stephenson ('Sun and Planetary System', volume 96, page 73,
   1982), but adjusts the constant coefficient to match the 1992
   value.
   
   For the years 1601 to 1619, a formula is used which linearly 
   interpolates the 1600 and 1620 values.
*/

#include "scdtl_2.h"

double delta_t (double jd)
{
   double jd0, t, dt;
   int index1, index2;
   long jdl;
   struct DATE_INFO date;
   double array [187] = {124.0, 115.0, 106.0, 98.0, 91.0, 
                          85.0,  79.0,  74.0, 70.0, 65.0, 
                          62.0,  58.0,  55.0, 53.0, 50.0, 
                          48.0,  46.0,  44.0, 42.0, 40.0, 
                          37.0,  35.0,  33.0, 31.0, 28.0, 
                          26.0,  24.0,  22.0, 20.0, 18.0,
                          16.0,  14.0,  13.0, 12.0, 11.0, 
                          10.0,   9.0,   9.0,  9.0,  9.0,
                           9.0,   9.0,   9.0,  9.0, 10.0, 
                          10.0,  10.0,  10.0, 10.0, 11.0,
                          11.0,  11.0,  11.0, 11.0, 11.0, 
                          11.0,  11.0,  12.0, 12.0, 12.0,
                          12.0,  12.0,  13.0, 13.0, 13.0, 
                          13.0,  14.0,  14.0, 14.0, 15.0,
                          15.0,  15.0,  15.0, 16.0, 16.0, 
                          16.0,  16.0,  16.0, 17.0, 17.0, 
                          17.0,  17.0,  17.0, 17.0, 17.0, 
                          17.0,  16.0,  16.0, 15.0, 14.0,
                          13.7,  13.1,  12.7, 12.5, 12.5, 
                          12.5,  12.5,  12.5, 12.5, 12.3,
                          12.0,  11.4,  10.6,  9.6,  8.6,
                           7.5,   6.6,   6.0,  5.7,  5.6,
                           5.7,   5.9,   6.2,  6.5,  6.8,
                           7.1,   7.3,   7.5,  7.7,  7.8,
                           7.9,   7.5,   6.4,  5.4,  2.9,
                           1.6,  -1.0,  -2.7, -3.6, -4.7,
                          -5.4,  -5.2,  -5.5, -5.6, -5.8,
                          -5.9,  -6.2,  -6.4, -6.1, -4.7,
                          -2.7,   0.0,   2.6,  5.4,  7.7,
                          10.5,  13.4,  16.0, 18.2, 20.2,
                          21.2,  22.4,  23.5, 23.9, 24.3,
                          24.0,  23.9,  23.9, 23.7, 24.0,
                          24.3,  25.3,  26.2, 27.3, 28.2,
                          29.1,  30.0,  30.7, 31.4, 32.2,
                          33.1,  34.0,  35.0, 36.5, 38.3,
                          40.2,  42.2,  44.5, 46.5, 48.5,
                          50.5,  52.2,  53.8, 54.9, 55.8, 
                          56.9,  58.3};
   
   jdl = (long) jd;
   jd0 = (double) jdl;
   date = JD0_to_date (jd0);

   if (date.year < 948)
      {
      t = (double) (948 - date.year) / 100.0;
      dt = 1830.0 - (405.0 * t) + (46.5 * t * t);
      return (dt);
      }
      
   if (date.year < 1601)
      {
      t = (double) (1850 - date.year) / 100.0;
      dt = 22.5 * t * t;
      return (dt);
      }
      
   if (date.year < 1620)
      return (140.62 - (0.831 * (date.year - 1600)));
      
   if (date.year < 1993)
      {
      if (date.year % 2 == 0)
         {
         index1 = (date.year - 1620) / 2;
         dt = array [index1];
         }
      else
         {
         index1 = (date.year - 1621) / 2;
         index2 = (date.year - 1619) / 2;
         dt = (array [index1] + array [index2]) / 2.0;
         }
         
      return (dt);   
      }
      
    t = (double) (date.year - 1810);  
    dt = -48.84 + (0.00325 * t * t);
    
    return (dt);
}
