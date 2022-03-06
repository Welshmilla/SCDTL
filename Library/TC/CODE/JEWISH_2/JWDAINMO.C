/* jwdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns the number of days in a given month of the 
   Jewish calendar for a given year and month number.
   
   INPUTS:
   1. am, type int, the year 'Anno Mundi' in the Jewish calendar system
      Valid values are 'am' > 0.
   
   2. month_index, type int, the number of the month for which the
      number of days is desired. Valid values are 1 - 12 for common
      years, and 1 - 13 for leap years. 
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the month,
      for the given year. The routine returns '0' for two kinds of 
      invalid inputs:
      
      1. 'month_index' is out of range.
      2.  the length of the year is returned as 0, indicating an
          invalid year.
         
   NOTES:
   1. There are 12 months in a common year, and 13 months in a leap year.
      The names are those given in 'Explanatory Supplement to the 
      Astronomical Almanac', page 585. 
   
   2. The numbering scheme for months used here is :
              
          Common Year                    Leap Year
      Month Name  Month Number      Month Name  Month Number
     ----------  ------------      ---------   -----------
              
      Tishri         1             Tishri          1
      Heshvan        2             Heshvan         2
      Kislev         3             Kislev          3
      Tevet          4             Tevet           4
      Shevat         5             Shevat          5       
      Adar           6             Adar I          6      
      Nisan          7             Adar II         7
      Iyar           8             Nisan           8
      Sivan          9             Iyar            9
      Tammuz        10             Sivan          10  
      Av            11             Tammuz         11
      Elul          12             Av             12
                                   Elul           13

   3. There are six 'kinds' of year in the Jewish calendar, based on the
      classification of common or leap year, and whether the year is
      regular, defective or excessive. A leap year causes the intercalation 
      of a 30-day month, called 'Adar I', and results in re-naming the 
      month of 'Adar' to 'Adar II'.
   
   4. In a defective year, the length of the month of Kislev is decremented 
      by one day, from 30 to 29 days. In an excessive year, the month of 
      Heshvan is incremented by one day, from 29 to 30 days. This 
      combination provides six different possible year lengths of 353, 
      354, 355, 383, 384 or 385 days.
      
   5. This routine intercepts negative values for 'am', and sets them 
      to the absolute value. No warning is issued in this case.
      
   6. This routine intercepts the value of '0' for 'am', and sets it
      to '1', as the smallest valid value. No warning is issued in this
      case, and no other validation is performed.
*/

#include "jewish_2.h"

int jewish_days_in_month (int am, int month_index)
{
   int leap_tab [13] = {30, 29, 30, 29, 30, 30, 29, 30, 29, 30, 29, 30, 29};
   int comm_tab [12] = {30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29};
   int yr, leap_year, defective, excessive, last_month, length;
   
   leap_year = 0;
   defective = 353;
   excessive = 355;
   last_month = 12;
   yr = am;
   
   if (yr < 0)
      yr = -yr;

   if (yr == 0)
      yr = 1;
   
   if (jewish_leap_year (yr))
      {
      leap_year = 1;
      defective += 30;
      excessive += 30;
      last_month++;
      }
 
   if ( (month_index < 1) || (month_index > last_month) )
      return (0);
      
   length = length_of_year (yr);
   
   if ( (length < defective) || (length > excessive) )   
      return (0);
      
   if (leap_year)
      {
      if (length == defective)
         leap_tab [2] = 29;
      else
         {
         if (length == excessive)
            leap_tab [1] = 30;
         }
         
      return (leap_tab [month_index - 1]);      
      } 
   else
      {
      if (length == defective)
         comm_tab [2] = 29;
      else
         {
         if (length == excessive)
            comm_tab [1] = 30;
         }
         
      return (comm_tab [month_index - 1]);      
      }
}
