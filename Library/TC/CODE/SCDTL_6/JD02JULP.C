/* jd02julp.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number, expressed as a type double,
   into the corresponding Julian proleptic calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number. Valid values are 
      'jd' >= 0.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the 
      proleptic Julian date corresponding to the input Julian Day 
      number.
      
   NOTES:
   1. This routine can be used to convert JD0 numbers into their 
      corresponding proleptic Julian dates. 
      
   2. This conversion allows a Julian Day number to be converted to 
      an 'Old Style' (O.S.) date.
    
   3. This routine intercepts values of 'jd' less than 0, and sets 
      them to their corresponding absolute value. No warning is issued 
      in this case, and no other validation is performed.
      
   4. The two auxiliary routines return the month and day for the first
      year (the leap year), and the second through fourth years (the
      common years). This order is dictated by the fact that the year 
      -4712 defines the starting point for the Julian Day number, and 
      is itself a leap year, by the Julian calendar rule.
      
   5. The limitations of 'type int' determine the actual maximum input
      value for 'jd'. In the case where the integer is limited to 16 
      bits, 'yl' cannot be greater than 32767, which limits 'ql' to
      9369, which limits 'jdl', and hence, 'jd' to 13,688,109.0 . This
      is not a limitation in any practical application.
*/

#include "scdtl_6.h"

struct DATE_INFO JD0_to_julian_proleptic (double jd)
{
   int y, r;
   long jdl, ql, yl;
   struct DATE_INFO jdate;
   struct DATE_INFO j2jp_aux_1 (int r);
   struct DATE_INFO j2jp_aux_2 (int r);
   
   jdl = (long) jd;
   
   if (jdl < 0L)
      jdl = -jdl;

/* 
   'ql' is the number of complete 4-year sets, consisting of 1461 days, 
   which have elapsed. 'r' is the remainder of days within a single
   4-year set, after the complete sets have been accounted for as years.
*/

   ql = jdl / 1461L;      
   r = (int) (jdl - (ql * 1461L));
   yl = (ql * 4L) - 4712L;
   y = (int) yl;

/* First year contains days 0-365, and is the leap year in the set of 4. */
   
   if (r < 366)
      {
      jdate = j2jp_aux_1 (r);
      jdate.year = y;
      return (jdate);
      }
 
/* Second year contains days 366-730, and is a common year of 365 days. */
 
   if (r < 731)
      {
      jdate = j2jp_aux_2 (r - 366);
      jdate.year = y + 1;
      return (jdate);
      }

/* Third year contains days 731-1095, and is a common year of 365 days. */

   if (r < 1096)
      {
      jdate = j2jp_aux_2 (r - 731);
      jdate.year = y + 2;
      return (jdate);
      }

/* Fourth year contains days 1096-1460, and is a common year of 365 days. */

   jdate = j2jp_aux_2 (r - 1096);
   jdate.year = y + 3;
   return (jdate);   
}

/* 
   Auxiliary routine for JD0_to_julian_proleptic (). Assigns the month
   and day part of a DATE_INFO structure, given the remainder of modulo
   1461 division, for a Julian leap year.
   
   Each set of 1461 days consists of one leap year and three common years.
   The first year is the leap year.
*/   

struct DATE_INFO j2jp_aux_1 (int r)
{
   int m, stop;
   int tab [13] = {0, 31, 60, 91, 121, 152, 182, 
                   213, 244, 274, 305, 335, 366};
   struct DATE_INFO date;
   
   m = 0;
   stop = 0;
   date.year = 0;
                   
   while (stop == 0)
         {
         m++;
         
         if (r < tab [m])
            {
            date.month = m;
            date.day = r - tab [m - 1] + 1;
            stop = 1;
            }
         }                

   return (date);                   
}

/* 
   Auxiliary routine for JD0_to_julian_proleptic (). Assigns the month
   and day part of a DATE_INFO structure, given the remainder of modulo
   1461 division, for a Julian common year.
   
   Each set of 1461 days consists of one leap year and three common years.
   The second, third and fourth years are the common years.
*/   

struct DATE_INFO j2jp_aux_2 (int r)
{
   int m, stop;
   int tab [13] = {0, 31, 59, 90, 120, 151, 181, 
                   212, 243, 273, 304, 334, 365};
   struct DATE_INFO date;
   
   m = 0;
   stop = 0;
   date.year = 0;
                   
   while (stop == 0)
         {
         m++;
         
         if (r < tab [m])
            {
            date.month = m;
            date.day = r - tab [m - 1] + 1;
            stop = 1;
            }
         }                

   return (date);                   
}
