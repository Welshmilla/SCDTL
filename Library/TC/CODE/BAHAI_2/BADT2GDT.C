/* badt2gdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a date in the Baha'i calendar to its
   equivalent date in the Gregorian calendar.

   INPUTS:
   1. date, pointer to DATE_INFO structure, containing the date in the
      Baha'i faith calendar to be converted to its equivalent Gregorian
      calendar date. Valid years are 1 through 30923. Valid months are
      1 through 20, using the convention that the intercalary period is
      month 19 and the nineteenth month has month index 20. Valid days
      are 1 through 19 in months 1 through 18 and 20. Valid days in the
      intercalary period, month 19, are 4 in common years and 5 in leap
      years.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structire containing the Gregorian
      calendar date equivalent to the input Baha'i calendar date.
      
   NOTES:
   1. This routine returns a date of {0, 0, 0} for invalid dates.
   
   2. The Baha'i calendar is intended to stay in synchronization with
      the Gregorian calendar. This routine serves two purposes:
      
      2.1. It allows the simple conversion of Baha'i dates directly
           to Gregorian dates.
           
      2.2. It provides a pathway to converting Baha'i dates to Julian
           Day numbers, via the Gregorian date.
           
   3. NOTE that Baha'i years are converted to Gregorian years internally.
      Since Gregorian years are formed by adding 1843 to Baha'i years, and
      the year is further incremented for months greater than 15, the
      greatest Baha'i year which can be safely input and internally
      represented as a 16-bit positive integer is 30923, since 
      30923 + 1843 + 1 = 32767, the largest positive 16-bit integer. Larger
      values of Baha'i year cause the internal representation of the
      Gregorian year to roll over into negative numbers, by two's complement
      addition, and thus become invalid.
*/

#include "bahai_2.h"

struct DATE_INFO bahai_date_to_gregorian_date (struct DATE_INFO *date)
{
   int y, m, d, by, bm, bd;
   struct DATE_INFO date2;

   date2.year = 0;
   date2.month = 0;
   date2.day = 0;

   if (!valid_date_bahai (date))
      return (date2);
   
   by = date->year;
   bm = date->month;
   bd = date->day;
   
   y = by + 1843;
   
   if (bm > 16)
      y++;
   else
      {
      if ( (bm == 16) && (bd > 1) )
         y++;
      }   
   
   switch (bm)
          {
          case 1:
               if (bd > 11)
                  {
                  m = 4;
                  d = bd - 11;
                  }
               else
                  {
                  m = 3;
                  d = bd + 20;
                  }
                  
               break;   
                  
          case 2:
               m = 4;
               d = bd + 8;
               break;
               
          case 3:
               if (bd > 3)
                  {
                  m = 5;
                  d = bd - 3;
                  }
               else
                  {
                  m = 4;
                  d = bd + 27;
                  }
                  
               break;
               
          case 4:
               if (bd > 15)
                  {
                  m = 6;
                  d = bd - 15;
                  }
               else
                  {
                  m = 5;
                  d = bd + 16;
                  }
                  
               break;          
          
          case 5:
               m = 6;
               d = bd + 4;
               break;
          
          case 6:
               if (bd > 7)
                  {
                  m = 7;
                  d = bd - 7;
                  }
               else
                  {
                  m = 6;
                  d = bd + 23;
                  }
                  
               break;
          
          case 7:
               m = 7;
               d = bd + 12;
               break;
          
          case 8:
               m = 8;
               d = bd;
               break;
          
          case 9:
               if (bd > 12)
                  {
                  m = 9;
                  d = bd - 12;
                  }
               else
                  {
                  m = 8;
                  d = bd + 19;
                  }
                  
               break;
          
          case 10:
               m = 9;
               d = bd + 7;
               break;
          
          case 11:
               if (bd > 4)
                  {
                  m = 10;
                  d = bd - 4;
                  }
               else
                  {
                  m = 9;
                  d = bd + 26;
                  }
                  
               break;
          
          case 12:
               if (bd > 16)
                  {
                  m = 11;
                  d = bd - 16;
                  }
               else
                  {
                  m = 10;
                  d = bd + 15;
                  }
                  
               break;
          
          case 13:
               m = 11;
               d = bd + 3;
               break;
          
          case 14:
               if (bd > 8)
                  {
                  m = 12;
                  d = bd - 8;
                  }
               else
                  {
                  m = 11;
                  d = bd + 22;
                  }
                  
               break;
          
          case 15:
               m = 12;
               d = bd + 11;
               break;
          
          case 16:
               if (bd > 1)
                  {
                  m = 1;
                  d = bd - 1;
                  }
               else
                  {
                  m = 12;
                  d = 31;
                  }
                  
               break;
          
          case 17:
               if (bd > 13)
                  {
                  m = 2;
                  d = bd - 13;
                  }
               else
                  {
                  m = 1;
                  d = bd + 18;
                  }
                  
               break;
          
          case 18:
               m = 2;
               d = bd + 6;
               break;
          
          case 19:
               if (bahai_leap_year (by))
                  {
                  if (bd == 5)
                     {
                     m = 3;
                     d = 1;
                     }
                  else
                     {
                     m = 2;
                     d = bd + 25;
                     }   
                  }
               else
                  {
                  if (bd == 4)
                     {
                     m = 3;
                     d = 1;
                     }
                  else
                     {
                     m = 2;
                     d = bd + 25;
                     }   
                  }
                  
               break;
          
          case 20:
               m = 3;
               d = bd + 1;
               break;
          
          default:
               y = 0;
               m = 0;
               d = 0;
               break;        
          }

   date2.year = y;
   date2.month = m;
   date2.day = d;          
   
   return (date2);
}
