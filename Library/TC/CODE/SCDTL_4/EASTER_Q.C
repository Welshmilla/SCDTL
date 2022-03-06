/* easter_q.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine implementing Gauss's Easter Sunday algorithm. This is a 'quick'
   routine, with limited input range.
   
   INPUTS:
   1. year, type int, the year in the Gregorian calendar for which the 
      date of Easter is desired. Valid range is 1583 <= year <= 2199.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date of
      Easter for the given year. 
      
   NOTES:
   1. This routine is a modification from a COBOL source, as reported by 
      Constance Veening, and supplied by Joao de Magalhaes.
   
   2. This date is the date of 'Western' Easter, not Easter in the
      tradition of the Eastern Church.
   
   3. The routine returns a date of all zeroes for input years outside
      the valid range. No other validation is performed, and no warning
      is issued in this case.
*/

#include "dateinfo.h"
 
struct DATE_INFO easter_gauss (int year)
{
   int y, century, month, day, a, b, c, d;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   if ( (year < 1583) || (year > 2199) )
      return (date);
      
   y = year;
   century = y / 100;

   switch (century) 
          {
          case 15 : a = 22; b = 2; break;
          case 16 : a = 22; b = 2; break;
          case 17 : a = 23; b = 3; break;
          case 18 : a = 23; b = 4; break;
          case 19 : a = 24; b = 5; break;
          case 20 : a = 24; b = 5; break;
          case 21 : a = 24; b = 6; break;
          }

   c = (19 * (y % 19) + a) % 30;
   d = (2 * (y % 4) + 4 * (y % 7) + 6 * c + b) % 7;

   day = 22 + c + d;
   month = 3;

   if (day > 31)
      {
      day = c + d - 9; 
      month++;
      }

   if ( (month == 4) && (day == 26) )
      day = 19;

   if ( (c == 28) && ( (y % 19) > 10) && (month == 4) && (day == 25) )
       day = 18; 

   date.year = y;
   date.month = month;
   date.day = day;
    
   return (date);
}
