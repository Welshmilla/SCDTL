/* podt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number (JD#) which corresponds to
   a given date in the Positivist calendar.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the date
      in the Positivist calendar for which the corresponding JD# is 
      desired.
      
   OUTPUTS:   
   1. Returned by routine, type double, the Julian Day number (JD#)
      corresponding to the input date. The JD# is a 'JD0', that is, 
      it contains a fractional part of zero, indicating noon on the
      day in question.
      
   NOTES:
   1. The following convention is used for numbering months in the
      Positivist calendar:
      
      1.1. Months 1 through 13 are months 1 through 13 in the calendar.
      1.2. Month 14 consists of 1 day, and is the 'Complementary' Day
           known as the 'Festival of All the Dead', which is the 365th day
           of the year. This day is epagomenal in the original calendar
           and has no DOW and belongs to no month.
      1.3. Month 15 consists of 1 day, and is the 'Leap' Day known as 
           the 'Festival of Holy Women', which is the 366th day of the year,
           when a leap year occurs. This day is epagomenal in the original 
           calendar and has no DOW and belongs to no month.
           
   2. The day of the year (DOY) is the link between the Gregorian and
      Positivist calendars. Each year in the Positivist calendar has the
      same length as the year in the Gregorian calendar by the same number.
      Only the distribution of days across months and days is different.
      Thus, there is always a one-to-one correspondence bewteen dates in the
      two calendars, based upon the DOY.
      
   3. The routine returns a JD# of '0.0' for dates which are invalid
      in the Positivist calendar. No other validation is performed
      and no warning is issued in this case.
*/

#include "scdtl_2.h"
#include "scdtl_7.h"
#include "positiv2.h"

double positivist_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   int y, m, d, doy;
   struct DATE_INFO gdate;

   if (!valid_date_positivist (date))
      return (0.0);
         
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (m < 14)
      doy = (m - 1) * 28 + d;
   else
      {
      if (m == 14)
         doy = 365;
      else
         doy = 366;   
      }
      
   gdate = day_number_to_date (y, doy);
   jd = date_to_JD0 (&gdate);
   
   return (jd);   
}
