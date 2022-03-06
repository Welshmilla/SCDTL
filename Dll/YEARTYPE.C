/* yeartype.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns the year type of the given year. Year type
   is defined according to the 14 types of year possible in the
   "Western" perpetual calendar:

   INPUTS:
   1. year, type int, the year for which the year type is desired.
      This routine accepts dates in the range of a 'signed int', which
      is typically (-32K) to (32K - 1) for a 16-bit integer. Thus, it
      handles both Julian and Gregorian dates. Input is assumed to be
      a year in the Western calendar. Years 'B.C.' are input in the
      astronomical format, using negative numbers. The year before
      A.D. 1 is 0. The year 4712 B.C. is -4713. In general, any year
      'N B.C.' is input as -(N+1).
      
   OUTPUTS:
	1. returned by routine, type int, the year type for the input year.
      Valid return values are 1 through 14. See notes below for the
      meanings of each value.
   
   NOTES:
   
   1. The classification system for these 14 types assigns a type number 
   to a year, as follows:
   
   Year Type   Year starts on DOW       Year is a leap year
   ---------   ------------------       -------------------
   
       1            Sunday                    No
       2            Monday                    No
       3            Tuesday                   No
       4            Wednesday                 No
       5            Thursday                  No
       6            Friday                    No
       7            Saturday                  No
       8            Sunday                    Yes
       9            Monday                    Yes
		10            Tuesday                   Yes
      11            Wednesday                 Yes
      12            Thursday                  Yes
      13            Friday                    Yes
      14            Saturday                  Yes

   This usage is common and general, if not completely standard. 
   Many almanacs use it, and it is logically consistent with the 
   order of the DOW (Sunday through Saturday).
   
   2. The 'day of the week' routines in this system return values 
   consistent with this assignment. The DOW index has a range
   of 0 (Sunday) through 6 (Saturday). The leap year functions
   return 0 or 1, so a simple formula relates year type by this
   definition to DOW and leap year. I.e.,
   
   year type = ((DOW index of 01 JAN) + 1) + (7 * (leap year indicator))

   3. The year A.D. 1582 is the boundary year between the Julian and
      Gregorian calendars. The Gregorian calendar was implemented on
      15 OCT 1582, which immediately followed 04 OCT 1582. 

      Therefore, the year 1582 is a special case. This routine returns 
      the year type as of 01 JAN 1582, which defines 1582 as a year in 
      the Julian calendar, and therefore a year type '2'. 
      
      For dates in the range 15 OCT 1582 to 31 DEC 1582, however, 
      the year type is '6', since these dates correspond to the type
      '6' calendar. 
      
      For this one single year in the Western calendar, therefore, there
      are actually TWO year types, and the year contains neither 365 nor 
      366 days.
      
*/

#include "scdtl_2.h"

int WINAPI year_type (int year)
{
   double jd;
   int index;
	struct DATE_INFO date;

	date = make_date (year, 1, 1);
	jd = date_to_JD0 (&date);
	index = day_of_week_index_JD0 (jd) + 1;

	if (year < 1582)
		{
		if (julian_leap_year (year))
			index += 7;
		}
	else
		{
		if (gregorian_leap_year (year))
			index += 7;
		}

	return (index);
}

