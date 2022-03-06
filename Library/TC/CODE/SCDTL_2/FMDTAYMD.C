/* fmdtaymd.c

   +-------------------------------------------+
   |   Copyright (C) 1998 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Formats a date into a string, using the Japanese convention of YMD, or
   Year-Month-Day order. The formatted string displays the month name.
   E.g., Day = 2, Month = 1, Year = 1789 produces a string "1789 January 2".
   An option allows the routine to correctly output B.C. and A.D. suffixes.
   Month names are in English.
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date to be 
     formatted.

   2. bcad_ind, type int, indicator determining whether the year is output
      'as is', or with 'B.C.' or 'A.D.' suffix. This indicator allows dates
      over the full range of the Julian and Gregorian calendars to be input.
      E.g., year -4712 can be output as '-4712', or as '4713 B.C.', and year
      1992 can be output as '1992' or as '1992 A.D.'.
      
      Values of bcad_ind are:
      
      0     = output date string without 'B.C.' or 'A.D.' suffix.
      non-0 = output date string with    'B.C.' or 'A.D.' suffix.
      
      The header file "scdtl_1.h" contains definitions for these values,
      as:
      
      0 = BCAD_OFF
      1 = BCAD_ON
      
   OUTPUTS:
   1. s, string, the formatted date.
   
   NOTES:
   1. The 'bcad_ind' indicator is not strictly correct in its output results,
      since the date is formatted with 'A.D.' as a suffix, not a prefix. This
      format is adopted for reasons of consistency, simplicity and conformity
      with common usage (although common usage is incorrect).
      
   2. Note that there is no year 0, by common usage. Therefore, years prior
      to the year 1 represent dates 'B.C.'. A year '-N' is output by this 
      routine as '-N', or as 'N+1 B.C.', depending upon the setting of the
      'bcad_ind' argument. E.g., year -4712 represents year 4713 B.C., year
      0 represents the year 1 B.C., and so on.
      
   3. This routine does not validate the input date.   
   
   4. To format a date using the numeric shorthand form 'YY/MM/DD', use
      the related routine, 'format_date_numeric_YMD'. To format a date
      using Day-Month-Year order, use the 'format_date_xxx_DMY' routines.
      To format using Month-Day-Year order, use the 'format_date_xxx_MDY' 
      routines.
      
   5. This routine assumes that the output space assigned is large enough
      to contain the result. The maximum string length returnable by this
      routine with valid input is 25 characters (-32767 September 30 B.C.), 
      including the terminating null. The maximum string length returnable 
      by this routine with invalid input is 29 characters 
      (-32767 September -32768 B.C.), including the terminating null. 
      
   6. Not all implementations of C process INT_MIN the same way. This
      routine forms the intermediate difference (1 - year), which may 
      give unexpected results for year = -32767.   
*/

#include <stdio.h>
#include "scdtl_2.h"

void format_date_alpha_YMD (struct DATE_INFO *d, int bcad_ind, char *s)
{
   int year, month, day;
   
   year = d->year;
   month = d->month;
   day = d->day;

   s [0] = '\0';
   
   if (bcad_ind)
      {
      if (year < 1)
         {
         year = (1 - year);
         sprintf (s, "%d %s %d B.C.", year, month_name (month), day);
         }
      else
         sprintf (s, "%d %s %d A.D.", year, month_name (month), day);
      }
   else
      sprintf (s, "%d %s %d", year, month_name (month), day);
         
   return;      
}
