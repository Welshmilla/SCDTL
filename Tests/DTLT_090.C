/* dtlt_090.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the generalized equations in D. A. Hatcher's paper,
   'Generalized Equations for Julian Day Numbers and Calendar Dates',
   Quarterly Journal of the Royal Astronomical Society, 1985, volume 26,
   pages 151-155.
   
   The paper presents a set of equations which are used for conversion
   of dates to Julian Day numbers, and Julian Day numbers to dates, for
   a variety of calendars.
   
   The equations for the conversions are:
   
   1. Date to Julian Day number:
   
      Y' = Y + y - ((n + m - 1 - M) / n)INT
      M' = (M - m)MOD n
      D' = D - 1
      J = ((pY' + q) / r)INT + ((sM' + t) / u)INT + D' - j
      
   2. Julian Day number to date:
   
      J' = J + j
      Y' = ((rJ' + v) / p)INT
      T' = (((rJ' + v)MOD p) / r)INT
      M' = ((uT' + w) / s)INT
      D' = (((uT' + w)MOD s) / u)INT
      D = D' + 1
      M = (M' + m - 1)MOD n + 1
      Y = Y' - y + ((n + m - 1 - M) / n)INT

   The notation used is the following:
   
   Y, M, D = year, month and day in the given calendar.
   Y', M', D' = year, month and day in the 'computational' calendar.
   J = Julian day number of the date.
   J' = number of days from epoch of calculation.
   T' = day of year, less one, in the computational calendar.
   m = value of M for which M' is zero.
   n = number of effective months in the year, counting epagomenal
       days of mobile calendars as an additional month.
   y = number of years from epoch of computation to epoch of calendar.
   r = number of years in a leap-year cycle, with 'p / r' being the
       average year length.
   p = number of days in a group of 'r' years.
   q, v = small, usually whole, numbers which correct the terms within
          the parentheses to whole numbers in appropriate years. They
          are related, by (q)INT + (v)INT = r - 1.
   s = number of days in a cycle of 'u' months.
   u = length of any cycle in the pattern of month lengths.
   t, w = similar roles to 'q' and 'v', related by (t)INT + (w)INT = u - 1.
   j = number of days from epoch of computation to first day of Julian 
       period.
   J1 = Julian Day number of epoch of the calendar.
   
   (x)INT = the integral part of 'x', with 'x' assumed to be positive
   (x)MOD y = the positive remainder on dividing 'x' by 'y'.

   In this test, a structure is used for the Hatcher coefficients, and
   all of the coefficients are assumed to be of type long. This treatment
   excludes certain types of calendars from consideration, such as the
   Islamic schematic calendar presented in the Hatcher paper.
   
   No attempt has been made here to condense the data structure or 
   introduce any efficiencies. Several of the coefficients may be derived
   from others by simple computation, rather than being carried as separate
   values. For example, y = (J1 / p)INT, and j = p - ((J1)MOD p), using
   the Hatcher notation. This test is an attempt to verify the correctness
   of the equations and values as they appear in the original paper.
*/

#include <stdio.h>
#include "scdtl_2.h"

struct HATCHER_INFO
{
   long j1;
   long j;
   long m;
   long n;
   long p;
   long q;
   long r;
   long s;
   long t;
   long u;
   long v;
   long w;
   long y;
};

long hatcher_date_to_JD0 (struct DATE_INFO *date, struct HATCHER_INFO *h);
struct DATE_INFO JD0_to_hatcher_date (long jdl, struct HATCHER_INFO *h);
struct HATCHER_INFO make_hatcher 
                   (long j1, long j, long m, long n, long p, long q, long r,
                    long s, long t, long u, long v, long w, long y);

void print_util_1 (int test, char *name);
void print_util_2 (long start, long end, struct HATCHER_INFO *h);

void main (void)
{ 
   long start;
   struct HATCHER_INFO h;
   
   printf ("Test of Hatcher generalized equations.\n\n");
   printf ("Test of mobile calendars.\n");
   print_util_1 (1, "Egyptian");
   start = 1448638L;
   h = make_hatcher (start, 47L, 1L, 13L, 365L, 0L, 
                     1L, 30L, 0L, 1L, 0L, 0L, 3968L);      
   print_util_2 (start, start + 1463L, &h);

   print_util_1 (2, "Armenian");
   start = 1922868L;
   h = make_hatcher (start, 317L, 1L, 13L, 365L, 0L, 
                     1L, 30L, 0L, 1L, 0L, 0L, 5268L);      
   print_util_2 (start, start + 1463L, &h);
   
   print_util_1 (3, "Khwarizmian");
   start = 1952068L;
   h = make_hatcher (start, 317L, 1L, 13L, 365L, 0L, 
                     1L, 30L, 0L, 1L, 0L, 0L, 5348L);      
   print_util_2 (start, start + 1463L, &h);
   
   print_util_1 (4, "Persian");
   start = 1952063L;
   h = make_hatcher (start, 77L, 10L, 13L, 365L, 0L, 
                     1L, 30L, 0L, 1L, 0L, 0L, 5348L);      
   print_util_2 (start, start + 1463L, &h);

   printf ("Test of Alexandrian calendars.\n");

   print_util_1 (5, "Alexandrian");
   start = -284654L;   
   h = make_hatcher (start, 124L, 1L, 12L, 1461L, 0L, 
                     4L, 30L, 0L, 1L, 3L, 0L, -780L);      
   print_util_2 (start, start + 1463L, &h);
   
   print_util_1 (6, "Ethiopic");
   start = 1724221L;   
   h = make_hatcher (start, 124L, 1L, 12L, 1461L, 0L, 
                     4L, 30L, 0L, 1L, 3L, 0L, 4720L);      
   print_util_2 (start, start + 1463L, &h);
   
   print_util_1 (7, "Coptic");
   start = 1825030L;   
   h = make_hatcher (start, 124L, 1L, 12L, 1461L, 0L, 
                     4L, 30L, 0L, 1L, 3L, 0L, 4996L);      
   print_util_2 (start, start + 1463L, &h);

   printf ("Test of Julian calendars.\n");
   
   print_util_1 (8, "Macedonian");
   start = 1607709L;
   h = make_hatcher (start, 1401L, 7L, 12L, 1461L, 0L, 
                     4L, 153L, 2L, 5L, 3L, 2L, 4405L);      
   print_util_2 (start, start + 1463L, &h);
   
   print_util_1 (9, "Julian");
   start = 1721424L;
   h = make_hatcher (start, 1401L, 3L, 12L, 1461L, 0L, 
                     4L, 153L, 2L, 5L, 3L, 2L, 4716L);      
   print_util_2 (start, start + 1463L, &h);
   
   print_util_1 (10, "Syrian");
   start = 1607739L;
   h = make_hatcher (start, 1401L, 6L, 12L, 1461L, 0L, 
                     4L, 153L, 2L, 5L, 3L, 2L, 4405L);      
   print_util_2 (start, start + 1463L, &h);
   
   printf ("\nEnd of Hatcher generalized equations test.\n");
   
   return;
}

void print_util_1 (int test, char *name)
{
   printf ("%d. Test of %s calendar - round trip.\n", test, name);
   printf ("             %14s\n", name);
   printf ("---Input--   ---- Date ----   --Output--\n");
   printf ("Julian Day   Year Month Day   Julian Day   ---Error--\n");
   printf ("----------   ---- ----- ---   ----------   ----------\n\n");
   
   return;
}

void print_util_2 (long start, long end, struct HATCHER_INFO *h)
{
   int total;
   long jdl, jdl2, err1, err2;
   struct DATE_INFO date;
   
   err1 = 0L;
   total = 0;
   
   for (jdl = start; jdl < end; jdl++)
       {
       date = JD0_to_hatcher_date (jdl, h);
       jdl2 = hatcher_date_to_JD0 (&date, h);
       err2 = jdl - jdl2;
       
       if (err2 != err1)
          {
          printf ("%10ld   %4d %5d %3d   %10ld   %10ld\n", jdl, 
                  date.year, date.month, date.day, jdl2, err2);
          total++;
          err1 = err2;
          }
       }
       
   printf ("\nTotal error changes : %d\n\n", total);    
       
   return;    
}

/* makehati.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine which builds a HATCHER_INFO structure from an
   argument list.

   INPUTS:
    1. j1, type long, Julian Day number of epoch of the calendar.
    2. j, type long, number of days from epoch of computation to 
       first day of Julian period.
    3. m, type long, value of M for which M' is zero.
    4. n, type long, number of effective months in the year, counting 
       epagomenal days of mobile calendars as an additional month.
    5. p, type long, number of days in a group of 'r' years.
    6. q, type long, small, usually whole, number which corrects the 
       terms within the parentheses to whole numbers in appropriate years. 
       Related to 'v' and 'r', by (q)INT + (v)INT = r - 1.
    7. r, type long, number of years in a leap-year cycle, with 'p / r' 
       being the average year length.
    8. s, type long, number of days in a cycle of 'u' months.
    9. t, type long, similar role to 'q', related by (t)INT + (w)INT = u - 1.
   10. u, type long, length of any cycle in the pattern of month lengths.
   11. v, type long, small, usually whole, number which corrects the terms 
       within the parentheses to whole numbers in appropriate years. 
       Related to 'q' and 'r', by (q)INT + (v)INT = r - 1.
   12. w, type long, similar role to 'v', related by (t)INT + (w)INT = u - 1.
   13. y, type long, number of years from epoch of computation to epoch of 
       calendar.
         
   OUTPUTS:
   1. Returned by routine, a HATCHER_INFO structure containing the values
      for the calendar system being defined.
      
   NOTES:
   1. The 'Hatcher equations' are the generalized equations in D.A. Hatcher, 
      Quarterly Journal of the Royal Astronomical Society, volume 26, 
      number 2, 1985, pages 151-155. 
      
   2. The Hatcher equations may produce erroneous results for certain 
      calendar structures. They should be tested thoroughly for any
      given application.
      
   3. This routine does not validate the inputs.
   
   4. Note that certain calendar definitions may require the use of
      fractional values for certain of the variables. The use of type
      long for all variables prohibits the use of this structure for
      such calendars.
*/

struct HATCHER_INFO make_hatcher (long j1, long j, long m, long n, long p,
                                  long q, long r, long s, long t, long u,
                                  long v, long w, long y)
{
   struct HATCHER_INFO h;
   
   h.j1 = j1;
   h.j = j;
   h.m = m;
   h.n = n;
   h.p = p;
   h.q = q;
   h.r = r;
   h.s = s;
   h.t = t;
   h.u = u;
   h.v = v;
   h.w = w;
   h.y = y;
   
   return (h);  
}

/* jd02hadt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Auxiliary routine which returns the Julian Day number corresponding
   to the information about a specific calendar and a specific date
   within that calendar, where that information is expressed as values
   within the system of Hatcher equations.

   INPUTS:
   1. jdl, type long, the Julian Day number to be converted into a date.
   2. h, a pointer to a HATCHER_INFO structure which contains the 
      structural information defining the particular calendar.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      corresponding to the input Julian Day number in the calendar system 
      defined by 'h'.
      
   NOTES:
   1. The 'Hatcher equations' are the generalized equations in D.A. Hatcher, 
      Quarterly Journal of the Royal Astronomical Society, volume 26, 
      number 2, 1985, pages 151-155. 
      
   2. The Hatcher equations may produce erroneous results for certain 
      calendar structures. They should be tested thoroughly for any
      given application.
      
   3. The routine inputs a type long, not a type double, for the Julian
      Day number. This is done since the Hatcher equations are only 
      concerned with whole dates. Consistency with SCDTL usage requires 
      Julian Day numbers to be expressed as type double, so a type 
      conversion should be used for any applications interfacing to other 
      SCDTL routines.
*/

struct DATE_INFO JD0_to_hatcher_date (long jdl, struct HATCHER_INFO *h)
{
   long jp, yp, tp, mp, dp;
   struct DATE_INFO date;
   
   jp = jdl + h->j;
   yp = (((h->r * jp) + h->v) / h->p);
   tp = (long_mod (((h->r * jp) + h->v), h->p) / h->r);
   mp = (((h->u * tp) + h->w) / h->s);
   dp = (long_mod (((h->u * tp) + h->w), h->s) / h->u);
   date.day = (int) dp + 1;
   date.month = (int) (long_mod ((mp + h->m - 1L), h->n)) + 1;
   date.year = (int) (yp - h->y + ((h->n + h->m - 1L - 
                     (long) date.month) / h->n));
 
   return (date);  
}

/* hadt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Auxiliary routine which returns the Julian Day number corresponding
   to the information about a specific calendar and a specific date
   within that calendar, where that information is expressed as values
   within the system of Hatcher equations.

   INPUTS:
   1. date, a pointer to a DATE_INFO structure which contains the
      date to be converted.
   2. h, a pointer to a HATCHER_INFO structure which contains the 
      structural information defining the particular calendar.
      
   OUTPUTS:
   1. Returned by routine, type long, the Julian Day number corresponding
      to the input date, in the calendar system defined by 'h'.
      
   NOTES:
   1. The 'Hatcher equations' are the generalized equations in D.A. Hatcher, 
      Quarterly Journal of the Royal Astronomical Society, volume 26, 
      number 2, 1985, pages 151-155. 
      
   2. The Hatcher equations may produce erroneous results for certain 
      calendar structures. They should be tested thoroughly for any
      given application.
      
   3. The routine returns a type long, not a type double. This is done
      since the Hatcher equations are only concerned with whole dates.
      Consistency with SCDTL usage requires Julian Day numbers to be
      expressed as type double, so a type conversion should be used for
      any applications interfacing to other SCDTL routines.
*/

long hatcher_date_to_JD0 (struct DATE_INFO *date, struct HATCHER_INFO *h)
{
   long yp, mp, dp, jdl;
   
   yp = (long) date->year + h->y - 
        ((h->n + h->m - 1L - (long) date->month) / h->n);
   mp = long_mod (((long) date->month - h->m), h->n);
   dp = (long) date->day - 1L;
   jdl = (((h->p * yp) + h->q) / h->r) + 
         (((h->s * mp) + h->t) / h->u) + dp - h->j;
   
   return (jdl);
}
