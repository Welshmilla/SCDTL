/* postpone.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine calculates the day of the week in the Jewish calendar
   system on which Tishri 1 (Rosh Hashanah) falls for a given year
   in the Jewish calendar, by applying the four 'dehiyyoth', or 
   rules of postponement, to a Molad Tishri which has already been 
   calculated. 
   
   INPUTS:
   1. am, type int, the 'Anno Mundi' year in the Jewish calendar system.
      Valid values are 'am' > 0.
      
   2. t_molad, pointer to a LUNATION structure containing the Molad 
      Tishri for the year in question. This routine assumes that the
      Molad Tishri has been calculated previously, typically by the
      'molad_tishri ()' routine in this function series. 
   
   OUTPUTS:
   1. Returned by routine, a LUNATION structure which contains the
      (possibly) shifted lunation expressing the action of the 
      postponement rules for the calculated Molad Tishri.
      
   NOTES:
   1. The routine intercepts negative values for 'am', and uses the
      absolute value. No warning is issued in this case.
      
   2. The routine intercepts a value of '0' for 'am' and sets it to
      the value '1', as the smallest valid value. No warning is issued
      in this case, and no other validation is performed.   
      
   3. The four rules of postponement, expressed in English, are:
      
      1. Dehiyyah (a). When the Molad Tishri occurs on a Sunday, 
         Wednesday or a Friday, Rosh Hashanah is postponed until the
         next day.
         
      2. Dehiyyah (b). When the Molad Tishri occurs at noon (18 hours)
         or later, Rosh Hashanah is postponed until the next day. Dehiyyah
         (a) is then applied again.
         
      3. Dehiyyah (c). When the Molad Tishri of a common year falls on
         Tuesday, 204 halakim after 9 hours (3 a.m.), Rosh Hashanah is
         postponed until Wednesday. Dehiyyah (a) is, in effect, applied
         again, postponing Rosh Hashanah another day, to Thursday.
         
      4. Dehiyyah (d). When, in a common year which succeeds a leap year,
         the Molad Tishri occurs on Monday morning, 589 halakim after 15
         hours (9 a.m.), Rosh Hashanah is postponed until the next day.
         
      These rules are those given by Spier, 'The Comprehensive Hebrew
      Calendar', page 219. The rules given in the 'Explanatory Supplement
      to the Astronomical Almanac', pages 586-587 are similar, except
      that the requirement that rule (d) be applied to a common year
      is omitted, preventing correct calculation. 
*/         

#include "jewish_2.h"

struct LUNATION postponement (int am, struct LUNATION *t_molad)
{
   int yr;
   struct LUNATION tm;
   
   tm.weeks   = t_molad->weeks;
   tm.days    = t_molad->days;
   tm.hours   = t_molad->hours;
   tm.halakim = t_molad->halakim;

   yr = am;
   
   if (yr < 0)
      yr = -yr;
      
   if (yr == 0)
      yr = 1;   

/* Dehiyyah (a) */

   if (  (tm.days == JEWISH_SUNDAY) 
      || (tm.days == JEWISH_WEDNESDAY) 
      || (tm.days == JEWISH_FRIDAY)
      )
      {                             
      tm.days++;
      
      if (tm.days > 6)
         {
         tm.days -= 7;
         tm.weeks++;
         }
         
      return (tm);
      }

/* Dehiyyah (b) */
      
   if (tm.hours >= 18)
      {
      tm.days++;

      if (tm.days > 6)
         {
         tm.days -= 7;
         tm.weeks++;
         }
         
      if (  (tm.days == JEWISH_SUNDAY) 
         || (tm.days == JEWISH_WEDNESDAY) 
         || (tm.days == JEWISH_FRIDAY)
         )
         {                             
         tm.days++;
         
         if (tm.days > 6)
            {
            tm.days -= 7;
            tm.weeks++;
            }
         }
         
      return (tm);   
      }
      
/* Dehiyyah (c) */
      
   if (jewish_common_year (yr) )
      {
      if (tm.days == JEWISH_TUESDAY)
         {
         if (tm.hours > 9)
            {
            tm.days = JEWISH_THURSDAY;
            return (tm);
            }
         else
            {
            if (tm.hours == 9)
               {
               if (tm.halakim >= 204)
                  {
                  tm.days = JEWISH_THURSDAY;
                  return (tm);
                  }
               }
            }   
         }
      }
 
 /* Dehiyyah (d) */
 
   if ( (jewish_leap_year (yr - 1)) && (jewish_common_year (yr)) )
      {
      if (tm.days == JEWISH_MONDAY)
         {
         if (tm.hours > 15)
            {
            tm.days = JEWISH_TUESDAY;
            return (tm);
            }
         else
            {
            if (tm.hours == 15)
               {
               if (tm.halakim >= 589)
                  {
                  tm.days = JEWISH_TUESDAY;
                  return (tm);
                  }
               }
            }   
         }
      }
   
   return (tm);
}
