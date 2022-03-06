/* jwbirthd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Accepts an original Jewish birthday date and a Jewish year, and 
   returns the Jewish calendar date of the birthday anniversary for
   the input year.
   
   INPUTS:
   1. birthday, pointer to a DATE_INFO structure, containing the date
      of the original birthday, assumed to be a valid date in the
      Jewish calendar system.
      
   2. am, type int, the Jewish year, Anno Mundi, which is the year
      for which the birthday anniversary date is desired. Valid values
      for 'am' are am > 0.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the date
      of the birthday anniversary in the year 'am'. The date is expressed
      in the Jewish calendar system.
      
   NOTES:
   1. This routine intercepts values of 'am' less than '1', and sets them
      to the value of '1', which is the smallest valid value. No warning
      is issued in this case, and no other validation is performed. To
      validate dates in the Jewish calendar system, use the routine in
      this series, 'valid_date_jewish ()'.
      
   2. This routine contains all of the exception handling logic required
      for a complete Jewish birthday routine. In particular, it handles
      correctly the cases of an original birthday on 30 Heshvan, 30 Kislev, 
      Adar I, Adar II and 30 Adar I, for any type of anniversary year.
      
   3. The source used for the information concerning exception handling
      is "The Comprehensive Hebrew Calendar", Arthur Spier, Behrman House,
      Inc., New York, 1952, pages 4-7.   
*/

#include "jewish_2.h"

struct DATE_INFO jewish_birthday (struct DATE_INFO *birthday, int am)
{
   int a, b, c;
   struct DATE_INFO orig, anniv;

   orig.year = birthday->year;
   orig.month = birthday->month;
   orig.day = birthday->day;
      
   anniv.year = am;
   
   if (anniv.year < 1)
      anniv.year = 1;
      
   anniv.month = orig.month;
   anniv.day = orig.day;

/* 
   Three logical propositions used throughout this section. Note that:
   
   !a = jewish_leap_year (orig.year);
   !b = jewish_common_year (anniv.year);
*/

   a = jewish_common_year (orig.year);
   b = jewish_leap_year (anniv.year);
   c = (orig.day == 30);

/* 
   Adjust month indexing in latter part of the year for difference 
   between leap years and common years.
*/

   if (a)
      {
      if (b && (orig.month > 5) )
         anniv.month++;
      }
   else
      {
      if (!b && (orig.month > 6) )
         anniv.month--;
      }
         
   switch (orig.month)
          {
          
/* Heshvan 30 */
          
          case 2:
          
               if (c && (jewish_days_in_month (anniv.year, 2) != 30) )
                  {
                  anniv.month = 3;
                  anniv.day = 1;
                  }
                  
               break;   

/* Kislev 30 */
               
          case 3:
          
               if (c && (jewish_days_in_month (anniv.year, 3) != 30) )
                  {
                  anniv.month = 4;
                  anniv.day = 1;
                  }
                  
               break;

/* Adar (common years), Adar I (leap years) and Adar I 30 case */
               
          case 6:

               anniv.month = orig.month;
               anniv.day = orig.day;
                         
               if (a)
                  {
                  if (b)
                     anniv.month = 7;
                  }
               else
                  {   
                  if (!b && c)
                     {
                     anniv.month = 7;
                     anniv.day = 1;
                     }
                  }      
                  
               break;           

/* Adar II (leap years) */
          
          case 7:     

               anniv.month = orig.month;
               anniv.day = orig.day;
                              
               if (!a)
                  {
                  if (!b)
                     anniv.month--;
                  }
               else
                  {
                  if (b)
                     anniv.month++;
                  }
                  
               break;      
          }
             
   return (anniv);         
}
