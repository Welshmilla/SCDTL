/* bayrtype.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns the year type of the given year, for a year
   in the Baha'i calendar. Year type is defined according to the 14 
   types of year possible in the Baha'i perpetual calendar:

   INPUTS:
   1. year, type int, the year for which the year type is desired.
      This routine accepts positive integers, in the range 1 to 32767 
      for a 16-bit integer. Years prior to 1 B.E. are not defined in
      the Baha'i calendar. Input is assumed to be a year in the Baha'i 
      calendar. 
      
   OUTPUTS:
   1. Returned by routine, type int, the year type for the input year.
      Valid return values are 1 through 14. See notes below for the
      meanings of each value.
   
   NOTES:
   1. The classification system for these 14 types assigns a type number 
      to a year, as follows:
   
               Baha'i year starts       The year is a 
   Year Type   on day of the week       Baha'i leap year
   ---------   ------------------       ----------------
   
       1            Saturday                  No
       2            Sunday                    No
       3            Monday                    No
       4            Tuesday                   No
       5            Wednesday                 No
       6            Thursday                  No
       7            Friday                    No
       
       8            Saturday                  Yes
       9            Sunday                    Yes
      10            Monday                    Yes
      11            Tuesday                   Yes
      12            Wednesday                 Yes
      13            Thursday                  Yes
      14            Friday                    Yes

   The Baha'i week starts with Saturday. Therefore, the year type 
   numbering system begins with Saturday, for the Baha'i calendar.
   The year type is determined by the day of the week (DOW) on which
   the first of the year (21 March, in the Gregorian calendar) occurs.
   
   2. Note that the notion of year type does not originate with the
      Baha'i calendar or faith itself, but is a computational convention
      used within the SCDTL system.
*/

#include "scdtl_2.h"
#include "bahai_2.h"

int bahai_year_type (int year)
{
   double jd;
   int index, type;
   struct DATE_INFO date;
   
   if (year < 1)
      return (0);

   date.year = year;
   date.month = 1;
   date.day = 1;
      
   jd = bahai_date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   
   if (index == DOW_SATURDAY)
      type = 1;
   else
      type = index + 2;
      
   if (bahai_leap_year (year))
      type += 7;
      
   return (type);            
}
