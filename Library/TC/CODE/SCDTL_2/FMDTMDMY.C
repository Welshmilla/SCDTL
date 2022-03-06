/* fmdtmdmy.c

   +-------------------------------------------+
   |   Copyright (C) 1998 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Formats a date into a string, using the military convention of DMY, or
   Day-Month-Year (DD MMM YYYY) order. The formatted string contains a 
   standard abbreviated month name. The month name is an abbreviation of 
   the English month name. E.g., Day = 2, Month = 1, Year = 1999 produces 
   a string "02 JAN 1999".
   
   INPUTS:
   1. d, pointer to DATE_INFO, the date to be formatted.

   OUTPUTS:
   1. s, string, the formatted date.
   
   NOTES:
   1. Note that there is no year 0, by common usage. Therefore, years prior
      to the year 1 represent dates 'B.C.'. A year '-N' is output by this 
      routine as '-N'. E.g., year -4712 represents year 4713 B.C., and is 
      output by this routine as -4712. This routine explicitly outputs 0
      for year 0. This routine does NOT output a 'B.C.' or 'A.D.' suffix,
      unlike the 'format_date_alpha' routines.
      
   2. This routine does not validate the input date.   
   
   3. This routine assumes that the output space assigned is large enough
      to contain the result. The maximum string length returnable by this
      routine with valid input is 14 characters (31 DEC -32767), including 
      the terminating null. The maximum string length returnable by this
      routine with invalid input is 18 characters (-32767 DEC -32767), 
      including the terminating null.
      
   4. The abbreviations used for the months are those provided by the
      routine 'month_name_military', as follow:
      
      Month Number Abbreviation          Month Number Abbreviation
      ------------ ------------          ------------ ------------
           1          JAN                     7          JUL
           2          FEB                     8          AUG
           3          MAR                     9          SEP
           4          APR                    10          OCT
           5          MAY                    11          NOV
           6          JUN                    12          DEC
*/

#include <stdio.h>
#include "scdtl_2.h"

void format_date_military (struct DATE_INFO *d, char *s)
{
   int year, month, day;
   
   year = d->year;
   month = d->month;
   day = d->day;
   
   s [0] = '\0';

   sprintf (s, "%02d %s %d", day, month_name_military (month), year);
         
   return;      
}
