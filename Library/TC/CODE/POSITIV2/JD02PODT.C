/* jd02podt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the date in the Positivist calendar which 
   corresponds to the given Julian Day number (JD#).
   
   INPUTS:
   1. jd, type double, the Julian Day number (JD#). The JD# is
      assumed to be a 'JD0', that is, to contain a fractional part
      which is, or is assumed to be, zero, indicating noon on the
      day in question.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      in the Positivist calendar which corresponds to the JD# input.
      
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

   3. This routine returns a date of {0, 0, 0} for JD#'s corresponding
      to dates prior to the start of the Gregorian calendar on 15 OCT 1582.
      No other validation is performed, and no warning is issued in this
      case.
*/

#include "scdtl_2.h"
#include "scdtl_7.h"

struct DATE_INFO JD0_to_positivist_date (double jd)
{
   int doy, i;
   int tab1 [17] = {  0,  28,  56,  84, 112, 140, 168, 196, 224, 
                    252, 280, 308, 336, 364, 365, 366, 367};
   struct DATE_INFO gdate, pdate;

   pdate.year = 0;
   pdate.month = 0;
   pdate.day = 0;
   
   if (jd < 2299161.0)
      return (pdate);
   
   gdate = JD0_to_date (jd);
   doy = date_to_day_number (&gdate);
   
   i = 0;
   
   while (doy > tab1 [i])
         i++;
         
   pdate.year = gdate.year;
   pdate.month = i;
   pdate.day = doy - tab1 [i - 1];
   
   return (pdate);      
}
