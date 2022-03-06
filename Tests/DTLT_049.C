/* dtlt_049.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the suggestion of David Burki, "Date Conversions", C Users 
   Journal, v11, n2, FEB 1993, page 34, that the phase of the moon can 
   be identified, or at least approximated, for a given date by dividing
   the Julian Day number by the number of days in an average synodic 
   month.

   If this idea is correct, then all eight common phases of the moon
   should have characteristic values. These include new moon, waxing
   crescent, first quarter, waxing gibbous, full moon, waning gibbous,
   last quarter, and waning crescent.
   
   The moon rotates about the earth in 27 days, 7 hours, 43 minutes,
   and 0.5 seconds. However, during the period of this SIDEREAL
   revolution, the earth (and moon) rotate about the sun. To complete
   a revolution with respect to the sun, the moon requires, on average,
   29 days, 12 hours, 44 minutes and 2.8 seconds (29.530588 days), a 
   period called the 'average synodic lunar month'. (See, e.g., Abell, 
   'Exploration of the Universe', 2nd ed., p157.)
   
   Testing shows that the value of 0.33 for the new moon identifies 7 
   of 13 test dates, and misses 6. The misses are all predictions which 
   fall on the day following the actual new moon. For this particular
   sample, a value of 0.31 gives better results, matching 10 of 13.
   
   Owing to the variability of lunar motion. there is really no SINGLE 
   CONSTANT value for a remainder which predicts a new moon, or other
   lunar phase. There is no overlap of values in the low-high range 
   values for two actual dates, such as 04 JAN 1992 and 03 APR 1992, 
   for example.

   This idea works, provided that the appropriate limitations are 
   observed. The idea does NOT successfully predict lunar phases for 
   a given date, nor does it allow one to predict whether a given date 
   corresponds to a given phase. If an error factor is included (e.g., 
   0.33 plus or minus 0.03 for new moon), then the coefficient serves 
   as a rough, not exact, predictor of lunar phase. The idea is useful, 
   therefore, for APPROXIMATING lunar phase, but not for ACCURATELY 
   PREDICTING the date of a lunar phase.
   
   Burki's idea is apparently based on a work by O. L. Harvey, 'Calendar
   Conversions by Way of the Julian Day Number', American Philosophical
   Society, 1983, Philadelphia, PA. 
   
   The 'actual' values for new moon dates in the array below are taken 
   from the 'Information Please Almanac 1992', pages 352-3.
*/

#include <stdio.h>
#include "scdtl_2.h"

int moon_phase (double jd0, double phase_value);

void main (void)
{
   struct DATE_INFO d;
   double jd0, frac_lo, frac_hi, x;
   const double synodic = 29.530588;
   long jdl;
   int i;
   long new_moons [13] = {2448626L, 2448656L, 2448686L, 2448716L, 
                          2448745L, 2448775L, 2448804L, 2448833L, 
                          2448863L, 2448892L, 2448921L, 2448951L, 
                          2448981L};

   printf ("1. New Moon Dates for 1992 using 0.33 as a phase value.\n\n");
   printf ("Predicted      Actual  \n");
   printf ("Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --\n\n");

   i = 0;

   for (jdl = 2448623L; jdl < 2448989L; jdl++)
       {
       jd0 = (double) jdl;

       if (moon_phase (jd0, 0.33))
          {
          d = JD0_to_date (jd0);
          printf ("%4d %2d %2d   ", d.year, d.month, d.day);
          d = JD0_to_date (new_moons [i++]);
          printf ("%4d %2d %2d\n", d.year, d.month, d.day);
          }
       }

   printf ("\n\n");

   printf ("2. New Moon Dates for 1992 using 0.31 as a phase value.\n\n");
   printf ("Predicted      Actual  \n");
   printf ("Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --\n\n");

   i = 0;

   for (jdl = 2448623L; jdl < 2448989L; jdl++)
       {
       jd0 = (double) jdl;

       if (moon_phase (jd0, 0.31))
          {
          d = JD0_to_date (jd0);
          printf ("%4d %2d %2d   ", d.year, d.month, d.day);
          d = JD0_to_date (new_moons [i++]);
          printf ("%4d %2d %2d\n", d.year, d.month, d.day);
          }
       }

   printf ("\n\n");

   printf ("3. Remainders for Actual New Moons for 1992\n");
   printf ("---Date---   00:00:00    23:59:59\n");
   printf ("----------   ---------   ---------\n\n");

   for (i = 0; i < 13; i++)
       {
       jd0 = new_moons [i];
       d = JD0_to_date (jd0);
       x = (jd0 - 0.5) / synodic;
       frac_lo = x - (double) ((long) x);
       x = (jd0 + 0.5) / synodic;
       frac_hi = x - (double) ((long) x);
       printf ("%4d %2d %2d   %9.7lf   %9.7lf\n", 
               d.year, d.month, d.day, frac_lo, frac_hi);
       }

   printf ("\nEnd of new moon function tests.\n");

   return;
}

/* Utility routine to determine whether a given day, identified by its
   Julian Day number at noon, brackets a given choice of fraction for
   identifying lunar phase within its midnight-to-midnight range. 
*/
   
int moon_phase (double jd0, double phase_value)
{
   double frac_lo, frac_hi, x;
   const double synodic = 29.530588;

   x = (jd0 - 0.5) / synodic;
   frac_lo = x - (double) ((long) x);
   x = (jd0 + 0.5) / synodic;
   frac_hi = x - (double) ((long) x);

   if ( (frac_lo < phase_value) && (frac_hi > phase_value) )
      return (1);
   else 
      return (0);
}
