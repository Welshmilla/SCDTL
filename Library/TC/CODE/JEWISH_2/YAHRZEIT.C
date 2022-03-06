/* yahrzeit.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Accepts an original Jewish date and a Jewish year, and returns the 
   Jewish calendar date of the anniversary, for the input year, of the 
   'Yahrzeit' or 'nahalah'. Yahrzeit is the anniversary of the Jewish
   date on which a parent died, and is observed every year by the 
   children, to honor the memory of the parent.
   
   INPUTS:
   1. o_day, pointer to a DATE_INFO structure, containing the date
      of the original date of death or burial, assumed to be a valid 
      date in the Jewish calendar system.
      
   2. am, type int, the Jewish year, Anno Mundi, which is the year
      for which the Yahrzeit anniversary date is desired. Valid values
      for 'am' are am > 0.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the date
      of the Yahrzeit anniversary in the year 'am'. The date is expressed
      in the Jewish calendar system.
      
   NOTES:
   1. This routine intercepts values of 'am' less than '1', and sets them
      to the value of '1', which is the smallest valid value. No warning
      is issued in this case, and no other validation is performed. To
      validate dates in the Jewish calendar system, use the routine in
      this series, 'valid_date_jewish ()'.
      
   2. This routine contains all of the exception handling logic required
      for a complete Jewish Yahrzeit routine. In particular, it handles
      correctly the cases of an original date on 30 Heshvan, 30 Kislev, 
      Adar I, Adar II and 30 Adar I, for any type of anniversary year.
      
   3. The source used for the information concerning exception handling
      is "The Comprehensive Hebrew Calendar", Arthur Spier, Behrman House,
      Inc., New York, 1952, pages 4-7.   
      
   4. A few congregations observe the Yahrzeit of the first year after 
      death on the anniversary of the burial. This custom is "justified
      only if the burial took place several days after death", according 
      to Spier. As a rule, Yahrzeit is, and should be, observed on the
      anniversary of death. This routine permits the 'o_day' variable
      to be used either way.
      
   5. To determine Yahrzeit starting from a Western civil calendar date,
      it is necessary to first obtain the Jewish calendar date which
      corresonds to the civil date. This date depends upon the hour of
      day, since the Jewish calendar day begins at 6 p.m. (sundown). A
      death at 9 p.m., for example, on day N in the civil calendar, 
      occurs on day N+1, for the purposes of the Jewish calendar, and
      day N+1 is the date for which the corresponding Jewish calendar
      date is required.
*/

#include "jewish_2.h"

struct DATE_INFO yahrzeit (struct DATE_INFO *o_day, int am)
{
   int a, b, c, d;
   struct DATE_INFO orig, anniv;

   orig.year = o_day->year;
   orig.month = o_day->month;
   orig.day = o_day->day;
      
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
               
               if (c)
                  {
                  d = (jewish_days_in_month (anniv.year, 2) == 30);
                  
                  if (jewish_days_in_month (orig.year + 1, 2) == 30)
                     {
                     if (!d)
                        {
                        anniv.month = 3;
                        anniv.day = 1;
                        }
                     }
                  else
                     {
                     if (!d)
                        anniv.day = 29;
                     }   
                  }
                  
               break;   

/* Kislev 30 */
               
          case 3:
               
               if (c)
                  {
                  d = (jewish_days_in_month (anniv.year, 3) == 30);
                  
                  if (jewish_days_in_month (orig.year + 1, 3) == 30)
                     {
                     if (!d)
                        {
                        anniv.month = 4;
                        anniv.day = 1;
                        }
                     }
                  else
                     {
                     if (!d)
                        anniv.day = 29;
                     }   
                  }          
                  
               break;

/* Adar (common years), Adar I (leap years) and Adar I 30 case */
               
          case 6:

               anniv.month = orig.month;
               anniv.day = orig.day;
                         
               if (!a && !b && c)
                  anniv.day = 29;
                  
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
