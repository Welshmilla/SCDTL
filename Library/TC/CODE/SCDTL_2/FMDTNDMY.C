/* fmdtndmy.c

   +-------------------------------------------+
   |   Copyright (C) 1998 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Formats a date into a string, using the European convention of DMY, or
   Day-Month-Year order. The string formats the date using the numeric
   shorthand form of 'DD.MM.YY'. E.g., Day = 2, Month = 1, Year = 1789
   is output as "02.01.1789", or a variant as listed below.
   
   Options allow a choice of separator (period, dash, etc.), two-digit or
   complete year, and leading zeroes, or not, with month and day.
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date to be 
      formatted.
   
   2. leading_zeroes, type int, indicator determining whether leading
      zeroes are used with the day and month. Values:
      
      0     = do NOT use leading zeroes 
      non-0 =        use leading zeroes.

      The header file "scdtl_1.h" contains definitions for these values,
      as:
      
      0 = ZERO_OFF
      1 = ZERO_ON
            
   3. complete_year, type int, indicator determining whether the year is
      output with all, or only the last two, of its digits. Values:
      
      0     = output a two-digit year.
      non-0 = output a complete year.
      
      The header file "scdtl_1.h" contains definitions for these values,
      as:
      
      0 = YEAR_2
      1 = YEAR_ALL
      
   4. sep, type char, the character to be used as a separator for the parts
      of the date in the numeric format. 
      
   OUTPUTS:
   1. s, string, the formatted date.
   
   NOTES:
      
   1. Note that there is no year 0, by common usage. Therefore, years prior
      to the year 1 represent dates 'B.C.'. A year '-N' is output by this 
      routine as '-N', or as the last two digits of the year 'N+1', depending 
      upon the setting of the 'complete_year' argument. 
      
      E.g., year -4712 represents year 4713 B.C., and is output as 
      "01.01.-4712", or as "01.01.13". The two-digit year is correct, 
      within the context of its hundred year block, -4700 to -4799 
      (4701 B.C. to 4800 B.C.).

   2. The two-digit year option is a shorthand way to work with years within 
      a given hundred-year block, and is not useful for representing years 
      which span centuries. 
      
      E.g., year 1789 would result in string "01.01.89", which can be a 
      legitimate representation, provided that the context of the output is 
      restricted to the years 1700 - 1799. 
      
      This option is normally used to represent years within the current 
      hundred year block. E.g., year 2002 would produce "01.01.02".
      
   3. The dash should not be used as a separator if year dates can be 
      negative, and complete years are indicated, since confusion may result. 
      E.g., year -4712 represents 4713 B.C., and would result in a string 
      "1-1--4712".
      
   4. This routine does not validate the input date.   
   
   5. This routine assumes that the output space assigned is large enough 
      to contain the result. The maximum string length returnable by this
      routine with valid input is 13 characters (30/12/-32767), including
      the terminating null. The maximum string length returnable by this
      routine with invalid input is 21 characters (-32767/-32767/-32767), 
      including the terminating null.

   6. Not all implementations of C process INT_MIN the same way. This
      routine forms the intermediate difference (1 - year), which may 
      give unexpected results for year = -32767.      
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"

void format_date_numeric_DMY (struct DATE_INFO *d, int leading_zeroes, 
                              int complete_year, char sep, char *s)
{
   char fmt [30];
   int year, month, day;
   
   year = d->year;
   month = d->month;
   day = d->day;

   if (leading_zeroes)
      strcpy (fmt, "%02d%c%02d%c");
   else
      strcpy (fmt, "%d%c%d%c");
      
   if (complete_year)
      strcat (fmt, "%d");
   else
      {
      strcat (fmt, "%02d");
      
      if (year < 1)
         year = (1 - year);

      year = year % 100;      
      }

   sprintf (s, fmt, day, sep, month, sep, year);
         
   return;      
}
