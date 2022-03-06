/* bar_mitz.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Accepts an original Jewish birthday date, and returns the Jewish 
   calendar date of the 'bar mitzvah', or date on which a boy attains
   his religious majority. This date is celebrated on the Sabbath 
   following the date of the thirteenth birthday in the Jewish calendar.
   
   INPUTS:
   1. birthday, pointer to a DATE_INFO structure, containing the date
      of the original birthday, assumed to be a valid date in the
      Jewish calendar system.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the date
      of bar mitzvah. The date is expressed in the Jewish calendar system.
      
   NOTES:
   1. This routine intercepts values of 'am' less than '1', and sets them
      to the value of '1', which is the smallest valid value. No warning
      is issued in this case, and no other validation is performed. To
      validate dates in the Jewish calendar system, use the routine in
      this series, 'valid_date_jewish ()'.
      
   2. This routine contains all of the exception handling logic required
      for a complete Jewish bar mitzvah routine. In particular, it handles
      correctly the cases of an original birthday on 30 Heshvan, 30 Kislev, 
      Adar I, Adar II and 30 Adar I.
      
   3. The source used for the information concerning exception handling
      is "The Comprehensive Hebrew Calendar", Arthur Spier, Behrman House,
      Inc., New York, 1952, pages 4-7.
      
   4. Some congregations postpone a bar mitzvah by one week if the 
      thirteenth birthday anniversary itself falls on a Sabbath. 
      Postponements may also occur if the computed day falls on the Sabbath 
      of Yom Kippur, the Sabbath of Rosh Hashanah or the Sabbath of 
      Devarim-Hazon. In some congregations, the postponement rule may be 
      further extended to include any major holiday.
   
      These additional postponement rules are dependent upon individual 
      congregations, and are NOT implemented in this function. An application 
      which requires additional postponements can easily implement them, by
      using the day of observance functions, and checking the date returned
      by this function against any dates which are forbidden, and then adding 
      seven days to the date returned, in the event of a 'hit' against the 
      list.   
*/

#include "scdtl_2.h"
#include "jewish_2.h"

struct DATE_INFO bar_mitzvah (struct DATE_INFO *birthday)
{
   int a, b, c, dow;
   double jd;
   struct DATE_INFO orig, barm, sabb;

   orig = make_date (birthday->year, birthday->month, birthday->day);
   barm.year = orig.year + 13;
   
   if (barm.year < 1)
      barm.year = 1;
      
   barm.month = orig.month;
   barm.day = orig.day;

/* 
   Three logical propositions used throughout this section. Note that:
   
   !a = jewish_leap_year (orig.year);
   !b = jewish_common_year (barm.year);
*/

   a = jewish_common_year (orig.year);
   b = jewish_leap_year (barm.year);
   c = (orig.day == 30);

/* 
   Adjust month indexing in latter part of the year for difference 
   between leap years and common years.
*/

   if (a)
      {
      if (b && (orig.month > 5) )
         barm.month++;
      }
   else
      {
      if (!b && (orig.month > 6) )
         barm.month--;
      }
         
   switch (orig.month)
          {
          
/* Heshvan 30 */
          
          case 2:
          
               if (c && (jewish_days_in_month (barm.year, 2) != 30) )
                  {
                  barm.month = 3;
                  barm.day = 1;
                  }
                  
               break;   

/* Kislev 30 */
               
          case 3:
          
               if (c && (jewish_days_in_month (barm.year, 3) != 30) )
                  {
                  barm.month = 4;
                  barm.day = 1;
                  }
                  
               break;

/* Adar (common years), Adar I (leap years) and Adar I 30 case */
               
          case 6:

               barm.month = orig.month;
               barm.day = orig.day;
                         
               if (a)
                  {
                  if (b)
                     barm.month = 7;
                  }
               else
                  {   
                  if (!b && c)
                     {
                     barm.month = 7;
                     barm.day = 1;
                     }
                  }      
                  
               break;           

/* Adar II (leap years) */
          
          case 7:     

               barm.month = orig.month;
               barm.day = orig.day;
                              
               if (!a)
                  {
                  if (!b)
                     barm.month--;
                  }
               else
                  {
                  if (b)
                     barm.month++;
                  }
                  
               break;      
          }

/* 
   At this point, the 'barm' date is the correct Jewish calendar date
   13 years after the original birth date. Now determine the day of the
   week of the date.
*/   

   jd = jewish_date_to_JD0 (&barm);
   dow = day_of_week_index_JD0 (jd);
   
/* Note - NO postponement if birthday anniversary falls on a Sabbath. */
   
   jd += (double) (6 - dow);   
   sabb = JD0_to_jewish_date (jd);   
             
   return (sabb);         
}
