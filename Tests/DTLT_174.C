/* dtlt_174.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine tests the functions related to elapsed time.
   
*/

#include <stdio.h>

/* hms_info.h

   This structure is used for representing elapsed time, as opposed
   to time-of-day. Elapsed time is the time difference between two
   date/times, expressed in this structure as hours, minutes and seconds.

   1. 'neg_sign' has two values:
   
      0     = the elapsed time is positive.
      non-0 = the elapsed time is negative.
      This variable is intended to carry the sign information for
      the structure, rather than using individual signed units.

   2. hours, type long, represents the number of hours. Valid values
      are 0 to LONG_MAX (2147483647 for a 32-bit representation). 
      
      NOTE that 'hours' has type long in this structure, while 'hours'
      has type int in the TIME_INFO structure, which carries time-of-day
      information.
      
   3. minutes, type int, represents the number of minutes. Valid values
      are 0 through 59.
      
   4. seconds, type int, represents the number of seconds. Valid values
      are 0 through 59.         
 */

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

void print_util_1 (int sign, long h, int m, int s);
void print_util_2 (int sign, long h, int m, int s);

void main (void)
{
   int i;
   struct HMS_INFO hms;
   
   printf ("Tests of HMS_INFO elapsed time routines.\n");
   printf ("Test 1. Building an HMS_INFO structure.\n");
   printf ("Sign   Hours   Minutes   Seconds\n");
   printf ("----   -----   -------   -------\n\n");
   
   for (i = 0; i < 60; i += 5)
       {
       hms = make_HMS (i % 2, (long) i * 10L, 59 - i, i);
       printf ("%4d   %5ld   %7d   %7d\n", 
               hms.neg_sign, hms.hours, hms.minutes, hms.seconds);
       }
   
   printf ("\nTest 2. Validating an HMS_INFO structure.\n");
   printf ("Sign   Hours   Minutes   Seconds   Valid\n");
   printf ("----   -----   -------   -------   -----\n\n");
   
   print_util_1 (0, 0L, 0, 0);      /* Yes */
   print_util_1 (0, 0L, 0, -5);     /* No  */
   print_util_1 (0, 0L, -5, 0);     /* No  */
   print_util_1 (0, -5L, 0, 0);     /* No  */
   print_util_1 (-5, 0L, 0, 0);     /* Yes */
   print_util_1 (0, 0L, 0, 60);     /* No  */
   print_util_1 (0, 0L, 0, 59);     /* Yes */
   print_util_1 (0, 0L, 60, 0);     /* No  */
   print_util_1 (0, 0L, 59, 0);     /* Yes */
   print_util_1 (0, 60L, 0, 0);     /* Yes */
   print_util_1 (1, 5L, 6, 7);      /* Yes */
   print_util_1 (-1, 5L, 6, 7);     /* Yes */
   print_util_1 (0, 99999L, 0, 0);  /* Yes */

   printf ("\nTest 3. Inter-converting HMS_INFO and decimal days.\n");
   printf ("---- Input ----                  ---- Output ---\n");
   printf ("Sgn Hours Mn Sc   Decimal Days   Sgn Hours Mn Sc\n");
   printf ("--- ----- -- --   ------------   --- ----- -- --\n\n");

   print_util_2 (0, 0, 0, 0);
   print_util_2 (0, 708L, 44, 3);   /* lunar synodic month */
   print_util_2 (1, 708L, 44, 3);
   print_util_2 (0, -999L, -9, -9);
   print_util_2 (0, 653, 5, 34);    /* lunar draconic month */
   print_util_2 (0, 655, 43, 15);   /* lunar sidereal month */
   print_util_2 (1, 8765, 48, 46);  /* solar tropical year */

   printf ("\n");
   
/* Test for loss of significant digits in conversion */

   for (i = 0; i < 60; i++)
       print_util_2 (0, 99999L, 0, i);

   printf ("\nEnd of HMS_INFO structure tests.\n");
   
   return;
}

void print_util_1 (int sign, long h, int m, int s)
{
   struct HMS_INFO hms;
   
   hms = make_HMS (sign, h, m, s);
   
   if (valid_HMS (&hms))
      printf ("%4d   %5ld   %7d   %7d   Yes\n", 
               hms.neg_sign, hms.hours, hms.minutes, hms.seconds);
   else
      printf ("%4d   %5ld   %7d   %7d   No\n", 
               hms.neg_sign, hms.hours, hms.minutes, hms.seconds);           
               
   return;              
}

void print_util_2 (int sign, long h, int m, int s)
{
   double days;
   struct HMS_INFO hms, hms2;
   
   hms = make_HMS (sign, h, m, s);
   days = HMS_to_decimal_days (&hms);
   hms2 = decimal_days_to_HMS (days);
   printf ("%3d %5ld %2d %2d   %12.6lf   %3d %5ld %2d %2d\n",
           hms.neg_sign, hms.hours, hms.minutes, hms.seconds, days,
           hms2.neg_sign, hms2.hours, hms2.minutes, hms2.seconds);
               
   return;              
}

/* make_hms.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Builds an HMS_INFO structure from integral inputs.

   INPUTS:
   1. neg_sign, type int, valid input is 0 for positive elapsed times,
      and any non-zero value for negative elapsed times.
   1. hours,   type long, valid input range of 0 to LONG_MAX.
   2. minutes, type int, valid input range of 0 - 59.
   3. seconds, type int, valid input range of 0 - 59.
   
   OUTPUTS:
   1. Return value, HMS_INFO structure, representing the elapsed time
      between two date/times.
   
   NOTES:
   1. This routine can be used for testing functions which use HMS_INFO 
      inputs, as well as building times after data entry and validation.
   
   2. This routine does not validate the inputs. Use the routine 
      'valid_HMS ()' to validate the parts of an HMS_INFO structure.
*/

/*
#include "hms_info.h"
*/

struct HMS_INFO make_HMS (int neg_sign, long hours, int minutes, int seconds)
{
   struct HMS_INFO hms;
   
   hms.neg_sign = neg_sign;
   hms.hours = hours;
   hms.minutes = minutes;
   hms.seconds = seconds;
   
   return (hms);
}

/* validhms.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether an elapsed time, expressed as an HMS_INFO 
   structure, is valid.

   INPUTS:
   1. hms, pointer to an HMS_INFO time.
   
   OUTPUTS:
   1. Return value, integer:
      
      0 = input time is invalid.
      1 = input time is   valid.
      
   NOTES:
   1. This routine specifically excludes the use of 60 or 61 
      seconds as 'leap' seconds.
*/

/*
#include "hms_info.h"
*/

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

/* hms2dday.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts an HMS_INFO elapsed time, consisting of hours, minutes and 
   seconds, to a type double, which can be used in operations involving
   elapsed times.

   INPUTS:
   1. hms, pointer an HMS_INFO structure containing the elapsed time
      to be converted to decimal days. Valid values are:
      
      hms.neg_sign : 0 = elapsed time is positive
                   : non-0 = elapsed time is negative
      hms.hours    : 0 through LONG_MAX
      hms.minutes  : 0 through 59
      hms.seconds  : 0 through 59
   
      Note that the convention of allowing 'seconds' to have the value
      of 60 or 61, to allow for 'leap seconds', is specifically prohibited.
      
   OUTPUTS:
   1. Returned by routine, type double, representing the elapsed time 
      as decimal days.
   
   NOTES:
   1. This routine is concerned with ELAPSED time, not time-of-day. This
      routine should NOT be confused with the 'time_to_fraction ()'
      routine, which converts time-of-day to a fraction which is a
      displacement from 0, representing noon, in the specific context
      of Julian Day numbers. 
      
      The output of this routine may be used with Julian Day numbers
      by adding or subtracting the output, to obtain another JD#. E.g.,

         double jd1, jd2, days;
         struct HMS_INFO hms;
         
         days = HMS_to_decimal_days (&hms);
         jd2 = jd1 +  days;
      
   2. The input is partially validated. Negative hours, minutes and 
      seconds are converted to positive values. No other validation
      is performed, and no warning is issued in this case. Use the 
      function 'valid_HMS ()' in this series to validate HMS_INFO 
      structure values, prior to calling this routine.
*/

/* 
#include "hms_info.h" 
*/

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

/* dday2hms.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a type double, which can be used in operations with Julian 
   Day numbers, into an HMS_INFO elapsed time, in the form of integral
   hours, minutes and seconds, and a sign indicator.

   INPUTS:
   1. days, type double, a floating point number representing the 
      elapsed time between two date/times as a number of decimal days.
   
   OUTPUTS:
   1. Returned by routine, an HMS_INFO structure containing the elapsed
      time represented by the input, days.
   
   NOTES:
   1. The input 'days' represents elapsed time, and may be used directly
      with Julian Day numbers. This routine should NOT be confused with
      the routines 'fraction_to_time ()' or 'JD_time_part ()', which 
      are specifically concerned with time-of-day.
      
   2. No validation is performed. 
      
   3. The final code block checks 'hms.seconds' for a value of 60, and rolls
      over the higher units. In 721 of the 86400 seconds of the day, this
      situation actually does occur. There are two types of cases:
      
      4.1. A time of the form (h, m, 0) is converted as (h, m - 1, 60),
      4.2. A time of the form (h, 0, 0) is converted as (h - 1, 59, 60).
      
      These conversion anomalies are the consequence of loss of significant
      digits, and are detected by the value of '60' for 'hms.seconds'. 
      
   4. This routine assigns the non-zero value of '1' to 'hms.neg_sign'
      for negative values of input 'days'.   
*/

/*
#include "hms_info.h"
*/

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
