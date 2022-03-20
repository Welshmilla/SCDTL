/* dtlt_118.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of two lunar phase algorithms with restricted usage.

   References are to:
   
   1. Jean Meeus, 'Astronomical Formulae for Calculators', fourth edition, 
   Willmann-Bell, Inc., Richmond, VA, 1988, ISBN 0-943396-02-6, 
   pages 159-162.
   
   2. 'The 1992 Information Please Almanac', 45th edition, Houghton Mifflin,
   Boston, 1992, ISBN 0-395-59672-6, pages pages 352-353.
   
   These routines can also be tested against the more accurate values
   in a modern lunar ephemeris.
*/

#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>
#include "scdtl_2.h"

#define NEW_MOON 0
#define FIRST_QTR 1
#define FULL_MOON 2
#define LAST_QTR 3

double lunar_phase_short (int n, int phase_id);
double lunar_phase (int n, int phase_id);
void print_util_1 (int n, int phase_id);
void print_util_2 (int n, int phase_id);
void print_util_3 (int n, int phase_id);
void print_util_4 (int n, int phase_id);

void main (void)
{
   int n, phase_id;
   
   printf ("Tests of lunar phase routines.\n");
   printf ("1. Test of two values in Meeus - short version.\n");
   printf ("Phase    Phase   ------ Date ----------\n");
   printf ("Number    Id       JD0         Fraction\n");
   printf ("------   -----   ----------   ----------\n\n");

/* 
   Actual values are:
   
   1. Example 32.a, pp 161-2, giving JD = 2443192, frac = 0.6525 .
   2. Example 32.b, page 162, giving JD = 2434326, frac = 0.1553 .
*/   
   
   print_util_1 (954, NEW_MOON);   
   print_util_1 (653, LAST_QTR);
   
   printf ("\n2. Test all phases around October 1995 - short version.\n");
   printf ("Phase   Ph   ---- Date ----   - Time -\n");
   printf ("  #     Id   Year Month Day   Hr Mn Sc\n");
   printf ("-----   --   ---- ----- ---   -- -- --\n\n");

   for (n = 1184; n < 1186; n++)
       {
       for (phase_id = 0; phase_id < 4; phase_id++)
           print_util_2 (n, phase_id);
       }
       
   printf ("\n3. Re-test two Meeus values for date/time - short version.\n");
   printf ("Phase   Ph   ---- Date ----   - Time -\n");
   printf ("  #     Id   Year Month Day   Hr Mn Sc\n");
   printf ("-----   --   ---- ----- ---   -- -- --\n\n");

   print_util_2 (954, NEW_MOON);
   print_util_2 (653, LAST_QTR);
   
   printf ("\n4. Test of two values in Meeus - long version.\n");
   printf ("Phase    Phase   ------ Date ----------\n");
   printf ("Number    Id       JD0         Fraction\n");
   printf ("------   -----   ----------   ----------\n\n");

   print_util_3 (954, NEW_MOON);   
   print_util_3 (653, LAST_QTR);
   
   printf ("\n5. Test all phases around October 1995 - long version.\n");
   printf ("Phase   Ph   ---- Date ----   - Time -\n");
   printf ("  #     Id   Year Month Day   Hr Mn Sc\n");
   printf ("-----   --   ---- ----- ---   -- -- --\n\n");

   for (n = 1184; n < 1186; n++)
       {
       for (phase_id = 0; phase_id < 4; phase_id++)
           print_util_4 (n, phase_id);
       }
       
   printf ("\n3. Re-test two Meeus values for date/time - long version.\n");
   printf ("Phase   Ph   ---- Date ----   - Time -\n");
   printf ("  #     Id   Year Month Day   Hr Mn Sc\n");
   printf ("-----   --   ---- ----- ---   -- -- --\n\n");

   print_util_4 (954, NEW_MOON);
   print_util_4 (653, LAST_QTR);
   
/*
   The Almanac reports its results using the convention of rounding 
   date/times to the nearest whole hour. Times after 23:30:00 hours
   are rounded up to 0 hours of the following day. Routine output
   matches the Almanac in all cases, when this convention is followed.
   The full moon of December 1992, e.g., is reported by the Almanac as 
   occurring on 10 December at 0 hours, while the routine reports the 
   full moon as occurring on 9 December at 23:41:57.
*/

   printf ("\n5. Test all phases in 1992 for comparison with Almanac.\n");
   printf ("Phase   Ph   ---- Date ----   - Time -\n");
   printf ("  #     Id   Year Month Day   Hr Mn Sc\n");
   printf ("-----   --   ---- ----- ---   -- -- --\n\n");

   for (n = 1138; n < 1151; n++)
       {
       for (phase_id = 0; phase_id < 4; phase_id++)
           print_util_4 (n, phase_id);
       }

   printf ("\nEnd of lunar phase routine tests.\n");
         
   return;
}

void print_util_1 (int n, int phase_id)
{
   double jd, jd0, frac;

   jd = lunar_phase_short (n, phase_id);
   jd0 = (double) ((long) jd);
   frac = jd - jd0;
   printf ("%6d   %5d   %10.1lf   %10.7lf\n", n, phase_id, jd0, frac);
      
   return;   
}

void print_util_2 (int n, int phase_id)
{
   char *tab [4] = {"NM", "FQ", "FM", "LQ"};
   double jd, jd0, frac;
   struct DATE_INFO date;
   struct TIME_INFO time;

   jd = lunar_phase_short (n, phase_id);
   jd0 = JD_date_part (jd);
   frac = JD_time_part (jd);
   date = JD0_to_date (jd0);
   time = fraction_to_time (frac);
   printf ("%5d   %2s   %4d %5d %3d   %2d %2d %2d\n", 
           n, tab [phase_id], date.year, date.month, date.day,
           time.hours, time.minutes, time.seconds);
      
   return;   
}

void print_util_3 (int n, int phase_id)
{
   double jd, jd0, frac;

   jd = lunar_phase (n, phase_id);
   jd0 = (double) ((long) jd);
   frac = jd - jd0;
   printf ("%6d   %5d   %10.1lf   %10.7lf\n", n, phase_id, jd0, frac);
      
   return;   
}

void print_util_4 (int n, int phase_id)
{
   char *tab [4] = {"NM", "FQ", "FM", "LQ"};
   double jd, jd0, frac;
   struct DATE_INFO date;
   struct TIME_INFO time;

   jd = lunar_phase (n, phase_id);
   jd0 = JD_date_part (jd);
   frac = JD_time_part (jd);
   date = JD0_to_date (jd0);
   time = fraction_to_time (frac);
   printf ("%5d   %2s   %4d %5d %3d   %2d %2d %2d\n", 
           n, tab [phase_id], date.year, date.month, date.day,
           time.hours, time.minutes, time.seconds);
      
   return;   
}

/* lunphass.c

   Returns Julian Day number for the Nth specified lunar phase since 
   0.5 January 1900.

   INPUTS:
   1. n, type int, the Nth iteration or occurrence of the given lunar
      phase since 0.5 January 1900. Valid values are positive integers.
      The accuracy of the result decreases for large 'n'.
      
   2. phase_id, type int, an indicator of the desired lunar phase.
      Valid values are:
      
      0 = new moon
      1 = first quarter
      2 = full moon
      3 = last quarter
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number of the
      date/time of the Nth occurrence of the desired phase. The result
      contains both the date and time.
      
   NOTES:
   1. This routine is a shortened version of the routine 'lunar_phase ()',
      which is intended to trade accuracy for speed. It is largely based
      on the Meeus work in 'Astronomical Formulae for Calculators', 4th ed.,
      Jean Meeus, Willmann-Bell, Richmond. VA, 1988, ISBN 0-943396-22-0,
      Chapter 32, pages 159-162. It also reflects some study of a related
      algorithm, 'flmoon ()', in  'Numerical Recipes in C', 2nd edition,
      William H. Press et al, Cambridge University Press, New York, 1992, 
      ISBN 0-521-43108-5, Chapter 1, pages 1-2.

   2. The phase iteration, 'n', may be obtained from the formula for
      an approximation to 'k':
            
          k =~ (year - 1900) * 12.3685
          
      where 'year' is given in decimals (e.g., 1992.25 represents the
      end of March 1992). The integral part of 'k' is 'n'. The variable
      'k' is formed by adding the fraction (phase_id / 4) to 'n'.
      
   3. Most of the calculations are based on Meeus. The variable 'm'
      is the angle of the solar mean anomaly, 'mp' is the angle of the
      lunar mean anomaly, 't' is the time in Julian centuries since
      0.5 January 1900. The extra corrections expressed by 'x' are
      the first and third terms (only) from the more complete set of 
      corrections in Meeus. The idea of using an integer 'i' and
      separating the calculation into integer and fractional parts
      was adapted from Press et al.
*/

double lunar_phase_short (int n, int phase_id)
{
   int i;
   long jdl;
   double k, t, t2, jd, frac, m, mp, sm, smp, x;
   const double c = (M_PI / 180.0);
   
   if ((phase_id < 0) || (phase_id > 3))
      return (0.0);
      
   k = (double) (n + ((double) phase_id / 4.0));
   t = k / 1236.85;
   t2 = t * t;
   m = 359.2242 + (29.105356 * k);
   mp = 306.0253 + (385.816918 * k) + (0.010730 * t2);
   jdl = 2415020L + (28L * n) + (7L * phase_id);
   x = 0.75933 + (1.53058868 * k) + ((1.178e-4) - (1.55e-7) * t) * t2;
   
   sm = sin (c * m);
   smp = sin (c * mp);
   
   if ((phase_id == 0) || (phase_id == 2))
      x += (0.1734 - (0.000393 * t)) * sm - (0.4068 * smp);
   else 
      x += (0.1721 - (0.0004 * t)) * sm - (0.6280 * smp);   
   
   if (x >= 0.0)
      i = (int) (floor (x));
   else
      i = (int) (ceil (x - 1.0));   
   
   jdl += (long) i;
   frac = x - (double) i;
   jd = (double) jdl + frac;
      
   return (jd);
}

/* lunphase.c

   Returns Julian Day number for the Nth specified lunar phase, with
   January 1900 treated as a local 'epoch' for counting 'N'.

   INPUTS:
   1. n, type int, the Nth iteration or occurrence of the given lunar
      phase since 0.5 January 1900. Valid values are integers. The 
      accuracy of the result decreases for large absolute values of 'n'.
      
   2. phase_id, type int, an indicator of the desired lunar phase.
      Valid values are:
      
      0 = new moon
      1 = first quarter
      2 = full moon
      3 = last quarter
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number of the
      date/time of the Nth occurrence of the desired phase. The result
      contains both the date and time.
      
   NOTES:
   1. This routine is largely based on the work of Jean Meeus, in his 
      'Astronomical Formulae for Calculators', 4th ed., Jean Meeus, 
      Willmann-Bell, Richmond. VA, 1988, ISBN 0-943396-22-0, Chapter 32, 
      pages 159-162. 

   2. The phase iteration, 'n', may be obtained from the formula for
      an approximation to 'k':
            
          k =~ (year - 1900) * 12.3685
          
      where 'year' is given in decimals (e.g., 1992.25 represents the
      end of March 1992). The integral part of 'k' is 'n'. The variable
      'k' is formed by adding the fraction (phase_id / 4) to 'n'.
      
*/

double lunar_phase (int n, int phase_id)
{
   double jd, k, t, t2, t3, a, m, mp, f, x;
   const double c = (M_PI / 180.0);
   
   if ((phase_id < 0) || (phase_id > 3))
      return (0.0);
      
   k = (double) (n + ((double) phase_id / 4.0));
   t = k / 1236.85;
   t2 = t * t;
   t3 = t2 * t;
   a = 166.56 + (132.87 * t) - (9.173e-3 * t2);
   a *= c;
      
/* Time of MEAN lunar phase, including effect of solar aberration */

   jd = 2415020.75933 + (29.53058868 * k) + (1.178e-4 * t2)
        - (1.55e-7 * t3) + (3.3e-4 * sin (a));
   
/* Angle of solar mean anomaly at time JD, in radians */

   m = 359.2242 + (29.10535608 * k) - (3.33e-5 * t2) - (3.47e-6 * t3);
   m *= c;
      
/* Angle of lunar mean anomaly at time JD, in radians */

   mp = 306.0253 + (385.81691806 * k) + (1.07306e-2 * t2) + (1.236e-5 * t3);
   mp *= c;
   
/* Angle of lunar argument of latitude at time JD, in radians */

   f = 21.2964 + (390.67050646 * k) - (1.6528e-3 * t2) - (2.39e-6 * t3);
   f *= c;
      
/* Corrections to time of MEAN phase, to obtain time of TRUE phase */
   
   if ((phase_id == 0) || (phase_id == 2))          /* new and full moon */
      {
      x = (0.1734 - (0.000393 * t)) * (sin (m));
      x += 0.0021 * (sin (2.0 * m));
      x -= 0.4068 * (sin (mp));
      x += 0.0161 * (sin (2.0 * mp));
      x -= 0.0004 * (sin (3.0 * mp));
      x += 0.0104 * (sin (2.0 * f));
      x -= 0.0051 * (sin (m + mp));
      x -= 0.0074 * (sin (m - mp));
      x += 0.0004 * (sin ((2.0 * f) + m));
      x -= 0.0004 * (sin ((2.0 * f) - m));
      x -= 0.0006 * (sin ((2.0 * f) + mp));
      x += 0.0010 * (sin ((2.0 * f) - mp));
      x += 0.0005 * (sin (m + (2.0 * mp)));
      }
   else                                             /* 1st and last qtr */
      {
      x = (0.1721 - (0.0004 * t)) * (sin (m));
      x += 0.0021 * (sin (2.0 * m));
      x -= 0.6280 * (sin (mp));
      x += 0.0089 * (sin (2.0 * mp));
      x -= 0.0004 * (sin (3.0 * mp));
      x += 0.0079 * (sin (2.0 * f));
      x -= 0.0119 * (sin (m + mp));
      x -= 0.0047 * (sin (m - mp));
      x += 0.0003 * (sin ((2.0 * f) + m));
      x -= 0.0004 * (sin ((2.0 * f) - m));
      x -= 0.0006 * (sin ((2.0 * f) + mp));
      x += 0.0021 * (sin ((2.0 * f) - mp));
      x += 0.0003 * (sin (m + (2.0 * mp)));
      x += 0.0004 * (sin (m - (2.0 * mp)));
      x -= 0.0003 * (sin ((2.0 * m) + mp));
      }
   
/* extra correction for first quarter */
   
   if (phase_id == 1)
      x = x + 0.0028 - (0.0004 * (cos (m))) + (0.0003 * (cos (mp)));

/* extra correction for last quarter */
   
   if (phase_id == 3)
      x = x - 0.0028 + (0.0004 * (cos (m))) - (0.0003 * (cos (mp)));
      
   jd += x;
      
   return (jd);
}
