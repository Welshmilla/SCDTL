/* badt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a date in the Baha'i faith calendar to its corresponding 
   Julian Day number.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, which contains the 
      date in the Baha'i faith calendar to be converted. Valid years
      are 1 through 30923 B.E. (See note 2.1. below for details). 
      Valid months are 1 through 20. Valid days are 1 through 19,
      except for month 19, the intercalary period, which contains
      4 days in common years and 5 days in leap years.
   
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number of the
      date input.
      
   NOTES:
   1. This routine uses the 'bahai_date_to_gregorian_date ()' routine
      as an intermediate step in the conversion process.
      
   2. The routine returns '0.0' if the Gregorian date resulting from 
      the conversion of the Baha'i date is not a valid Gregorian date.
      There are two possible methods by which this situation may arise:
      
      2.1. Input of a Baha'i year greater than 30923 B.E. Since a 
      Gregorian year is the Baha'i year + 1843, the year 30924 B.E.
      is the equivalent of the year 32767 A.D., which is the largest
      positive integer for a 16-bit 'type int' variable which can be
      represented internally. The year may be further incremented for
      Baha'i months greater than 15. The largest value for Baha'i year
      which may be counted upon to always produce an internal Gregorian
      year of 32767 or less is therefore 30923. Larger values for the 
      Baha'i year cause the Gregorian year to roll over into negative 
      numbers, by the process of two's complement addition, and are 
      invalid.
      
      NOTE, therefore, that the largest valid value for Baha'i year is 
      30923.
      
      2.2. Proleptic Baha'i dates converting to Julian calendar 
      dates (prior to 15 October 1582) are flagged as invalid. In 
      normal usage, this situation should not occur, since Baha'i dates
      prior to 1/01/01 B.E. (21 March 1844 A.D. Gregorian) are invalid.
      Formation of a year prior to 1582 A.D. requires the use of negative
      Baha'i years, which are invalid.
*/

#include "scdtl_2.h"
#include "bahai_2.h"

double bahai_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   struct DATE_INFO date2;
   
   date2 = bahai_date_to_gregorian_date (date);
   
   if (!valid_date_gregorian (&date2))
      return (0.0);
      
   jd = date_to_JD0 (&date2);
      
   return (jd); 
}
