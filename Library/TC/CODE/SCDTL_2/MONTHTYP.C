/* monthtyp.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns the month type of the given month. Month type 
   is defined according to the 7 types of month possible in the
   'Western' perpetual calendar.

   INPUTS:
   1. year, type int, the year for which the month type is desired.
      This routine accepts dates in the range of a 'signed int', or
      -32767 through 32767. Thus, it handles both Julian and Gregorian 
      dates. Input is assumed to be a year in the Western calendar. Years 
      'B.C.' are input in the astronomical format, using negative numbers. 
      
   2. month, type int, the month for which the month type is desired.
      Valid values are 1 through 12.
      
   OUTPUTS:
   1. Returned by routine, type int, the month type for the input year.
      Valid return values are 1 through 7. See notes below for the
      meanings of each value.
   
   NOTES:
   
   1. The classification system for these 7 types assigns a type number 
      to a month, as follows:
   
   Month Type   Month starts on DOW
   ----------   -------------------
   
       1            Sunday
       2            Monday
       3            Tuesday
       4            Wednesday
       5            Thursday
       6            Friday
       7            Saturday

   The concept of 'month type' is not standard or common outside the 
   SCDTL system, but is a logical extension of the concept of 'year
   type', which is both common and general, if not completely standard. 
   The usage is logically consistent with the order of the DOW (Sunday 
   through Saturday).
   
   2. The 'day of the week' routines in this system return values 
   consistent with this assignment. The DOW index has a range
   of 0 (Sunday) through 6 (Saturday). 

   3. The year A.D. 1582 is the boundary year between the Julian and
   Gregorian calendars. The Gregorian calendar was implemented on
   15 October 1582, which immediately followed 04 October 1582. 
      
   Therefore, the year 1582 is a special case. This routine returns 
   the month type as of 01 October 1582, which defines 1582 as a year in 
   the Julian calendar, and therefore a month type '2'. 
      
   For dates in the range 15 October 1582 to 31 October 1582, however, 
   the month type would be '6', since these dates correspond to the type 
   '6' calendar.
      
   For this one single year and month in the Western calendar, therefore, 
   there are two month types. 
      
   4. The routine returns a value of '0' for invalid months. No other
   validation is performed, and no warning is issued in this case.
*/

#include "scdtl_2.h"

int month_type (int year, int month)
{
   double jd;
   int index;
   struct DATE_INFO date;
   
   if ( (month < 1) || (month > 12) )
      return (0);
      
   date = make_date (year, month, 1);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd) + 1;
   
   return (index);   
}
