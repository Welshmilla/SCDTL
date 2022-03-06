/* gdt2badt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a date in the Gregorian calendar to its
   equivalent date in the Baha'i calendar.

   INPUTS:
   1. date, pointer to DATE_INFO structure, containing the date in the
      Gregorian calendar to be converted to its equivalent Baha'i faith
      calendar date. Valid dates are any valid Gregorian dates after the
      date of 20 March 1844 A.D.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the Baha'i
      calendar date equivalent to the input Gregorian calendar date.
      
   NOTES:
   1. This routine returns a date of {0, 0, 0} for invalid dates.
   
   2. The Baha'i calendar is intended to stay in synchronization with
      the Gregorian calendar. This routine serves two purposes:
      
      2.1. It allows the simple conversion of Gregorian dates directly
           to Baha'i dates.
           
      2.2. It provides a pathway to converting Julian Day numbers to
           Baha'i dates, via the Gregorian date.
*/

#include "scdtl_2.h"

struct DATE_INFO gregorian_date_to_bahai_date (struct DATE_INFO *date)
{
   int y, m, d, by, bm, bd;
   struct DATE_INFO date2;

   date2.year = 0;
   date2.month = 0;
   date2.day = 0;

   if (!valid_date_gregorian (date))
      return (date2);
   
   y = date->year;
   m = date->month;
   d = date->day;
   
   by = y - 1843;
   
   if (m < 3)
      by--;
   else
      {
      if ( (m == 3) && (d < 21) )
         by--;
      }   

   if (by < 1)
      return (date2);
   
   switch (m)
          {
          case 1:
               if (d > 18)
                  {
                  bm = 17;
                  bd = d - 18;
                  }
               else
                  {
                  bm = 16;
                  bd = d + 1;
                  }
                  
               break;   
                  
          case 2:
               if (d > 6)
                  {
                  if (d > 25)
                     {
                     bm = 19;
                     bd = d - 25;
                     }
                  else
                     {
                     bm = 18;
                     bd = d - 6;
                     }   
                  }
               else
                  {
                  bm = 17;
                  bd = d + 13;
                  }
                  
               break;
               
          case 3:
               if (d == 1)
                  {
                  bm = 19;
                  
                  if (gregorian_leap_year (y))
                     bd = 5;
                  else
                     bd = 4;
                  }
               else
                  {
                  if (d < 21)
                     {
                     bm = 20;
                     bd = d - 1;
                     }
                  else
                     {
                     bm = 1;
                     bd = d - 20;
                     }   
                  }   
                  
               break;
               
          case 4:
               if (d < 9)
                  {
                  bm = 1;
                  bd = d + 11;
                  }
               else
                  {
                  if (d < 28)
                     {
                     bm = 2;
                     bd = d - 8;
                     }
                  else
                     {
                     bm = 3;
                     bd = d - 27;
                     }   
                  }
                  
               break;
          
          case 5:
               if (d > 16)
                  {
                  bm = 4;
                  bd = d - 16;
                  }
               else
                  {
                  bm = 3;
                  bd = d + 3;
                  }
                  
               break;
                         
          case 6:
               if (d < 5)
                  {
                  bm = 4;
                  bd = d + 15;
                  }
               else
                  {
                  if (d < 24)
                     {
                     bm = 5;
                     bd = d - 4;
                     }
                  else
                     {
                     bm = 6;
                     bd = d - 23;
                     }
                  }
                  
               break;
          
          case 7:
               if (d > 12)
                  {
                  bm = 7;
                  bd = d - 12;
                  }
               else
                  {
                  bm = 6;
                  bd = d + 7;
                  }
                  
               break;
               
          case 8:
               if (d > 19)
                  {
                  bm = 9;
                  bd = d - 19;
                  }
               else
                  {
                  bm = 8;
                  bd = d;
                  }
          
               break;
          
          case 9:
               if (d < 8)
                  {
                  bm = 9;
                  bd = d + 12;
                  }
               else
                  {
                  if (d < 27)
                     {
                     bm = 10;
                     bd = d - 7;
                     }
                  else
                     {
                     bm = 11;
                     bd = d - 26;
                     }
                  }
          
               break;
          
          case 10:
               if (d > 15)
                  {
                  bm = 12;
                  bd = d - 15;
                  }
               else
                  {
                  bm = 11;
                  bd = d + 4;
                  }
          
               break;
          
          case 11:
               if (d < 4)
                  {
                  bm = 12;
                  bd = d + 16;
                  }
               else
                  {
                  if (d < 23)
                     {
                     bm = 13;
                     bd = d - 3;
                     }
                  else
                     {
                     bm = 14;
                     bd = d - 22;
                     }
                  }
          
               break;
          
          case 12:
               if (d < 12)
                  {
                  bm = 14;
                  bd = d + 8;
                  }
               else
                  {
                  if (d < 31)
                     {
                     bm = 15;
                     bd = d - 11;
                     }
                  else
                     {
                     bm = 16;
                     bd = 1;
                     }
                  }
          
               break;
          
          default:
               by = 0;
               bm = 0;
               bd = 0;
               break;        
          }

   date2.year = by;
   date2.month = bm;
   date2.day = bd;          
   
   return (date2);
}
