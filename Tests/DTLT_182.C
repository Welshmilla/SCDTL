/* dtlt_182.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of the 'lilian_day_number ()' routine.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

long lilian_day_number (struct DATE_INFO *date);

void print_util_1 (int y, int m, int d);
void print_util_2 (void);

void main (void)
{
   printf ("Test of Lilian Day number routine.\n");
   printf ("\nTest 1. Julian/Gregorian boundary.\n");
   print_util_2 ();
   print_util_1 (1582, 10, 3);
   print_util_1 (1582, 10, 4);
   print_util_1 (1582, 10, 5);
   print_util_1 (1582, 10, 14);
   print_util_1 (1582, 10, 15);
   print_util_1 (1582, 10, 16);
   print_util_1 (1582, 10, 31);
   
   printf ("\nTest 2. Selected incremental dates by date.\n");
   print_util_2 ();
   print_util_1 (1582, 10, 15);
   print_util_1 (1583, 10, 15);
   print_util_1 (1584, 10, 15);
   print_util_1 (1588, 10, 15);
   print_util_1 (1592, 10, 15);
   print_util_1 (1596, 10, 15);
   print_util_1 (1600, 10, 15);
   print_util_1 (1700, 10, 15);   
   print_util_1 (1800, 10, 15);
   print_util_1 (1900, 10, 15);
   print_util_1 (2000, 10, 15);

   printf ("\nTest 3. Selected incremental dates by increment.\n");
   print_util_2 ();
   print_util_1 (1582, 10, 15);
   print_util_1 (1585,  7, 11);
   print_util_1 (1596,  6, 23);
   print_util_1 (1610,  3,  2);
   print_util_1 (1719,  9,  7);
   print_util_1 (1856,  7, 30);
   print_util_1 (1993,  6, 22);
   print_util_1 (2130,  5, 15);
   print_util_1 (2951,  9, 28);
   print_util_1 (4320,  9, 11);

   printf ("\nTest 4. Test of maximum value.\n");
   print_util_2 ();
   print_util_1 (1582, 10, 15);
   print_util_1 (32767, 12, 31);

   printf ("\nTest 5. Test of error values.\n");
   print_util_2 ();
   print_util_1 (1582, 10, 15);
   print_util_1 (1582, 10, 4);
   print_util_1 (-1582, 10, 15);
   print_util_1 (1582, -10, 15);
   print_util_1 (1582, 10, -15);

   printf ("\nEnd of Lilian Day number routine tests.\n");
   
   return;
}

void print_util_1 (int y, int m, int d)
{
   long ldn;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   ldn = lilian_day_number (&date);
   
   printf ("%5d %5d %3d   %10ld\n", y, m, d, ldn);
   
   return;
}

void print_util_2 (void)
{
   printf ("--- Date ----     Lilian Day\n");
   printf ("Year  Month Day     Number\n");
   printf ("----- ----- ---   ----------\n\n");
   
   return;
}

/* liliandn.c

   Returns the Lilian Day number (LD#) for a given Gregorian 
   calendar date.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the date
      for which the corresponding Lilian Day number is desired.
      Valid inputs are valid dates in the Gregorian calendar system,
      specifically dates on or after 15 OCT 1582. The Lilian Day number
      is undefined for dates in the Julian calendar system (specifically,
      4 OCT 1582 and before).
         
   OUTPUTS:
   1. Returned by routine, type long, the Lilian Day number 
      corresponding to the input date.
      
   NOTES:
   1. The routine returns '1' for any date which is prior to the
      start of the Gregorian calendar on 15 OCT 1582. No other
      validation is performed, and no warning is issued in this case.
      Use the routine 'valid_date_gregorian ()' in this series to
      validate Gregorian dates. The LD# is undefined for dates in
      the Julian calendar.
      
   2. The routine returns a 'type long' since the LD# is simply an
      integral day count, not a representation of both date and time, 
      like the related Julian Day number.

   3. The Lilian Day number is named after the Italian, Luigi Lilio,
      who was responsible for the bulk of the ideas incorporated into
      the Gregorian calendar reform. Lilio is the man who devised the 
      Gregorian leap year rule.
   
*/

long lilian_day_number (struct DATE_INFO *date)
{
   double jd;
   long jdl;
   
   jd = date_to_JD0 (date);
   jdl = (long) jd;
   jdl -= 2299160L;
   
   if (jdl < 1L)
      jdl = 1L;
      
   return (jdl);   
}
