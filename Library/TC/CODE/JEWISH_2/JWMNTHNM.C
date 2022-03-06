/* jwmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns the name of the Jewish month of the year for
   a given month number.
   
   INPUTS:
   1. am, type int, the 'Anno Mundi' year in the Jewish calendar system.
      Valid values are 'am' > 0.
      
   2. month_index, type int, the number of the month for which the name
      is desired. Valid values are 1 - 12 for common years, and 1 - 13
      for leap years. See note (2) below, for the exact correspondence
      of month_index number to month.
   
   OUTPUTS:
   1. Returned by routine, string, the name of the month. The routine
      returns a null string if the month_index is invalid.
   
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

      NOTE that a month is intercalated in leap years, so that the
      month_index for months 7 - 12 for common years is shifted to
      8 - 13 for leap years.
         
   3. The 'am' input is intercepted for negative values, and the absolute
      value is used. No warning is issued in this case.
      
   4. The routine intercepts the value of '0' for 'am', and sets it to
      the value of '1', as the smallest valid value. No warning is issued
      in this case, and no other validation is performed.

   5. If an output area is allocated to hold the results of this function,
      the size of the area must be a minimum of 8 characters, to hold the
      largest return value, including the terminating null.       
*/

#include <stdio.h>
#include "jewish_2.h"

char *jewish_month_name (int am, int month_index)
{
   char *leap_tab [13] = {"Tishri", "Heshvan", "Kislev", "Tevet", 
                          "Shevat", "Adar I", "Adar II", "Nisan",
                          "Iyar", "Sivan", "Tammuz", "Av", "Elul"};
                          
   char *comm_tab [12] = {"Tishri", "Heshvan", "Kislev", "Tevet", 
                          "Shevat", "Adar", "Nisan", "Iyar", 
                          "Sivan", "Tammuz", "Av", "Elul"};
   int yr;
   
   yr = am;
   
   if (yr < 0)
      yr = -yr;

   if (yr == 0)
      yr = 1;
   
   if (jewish_leap_year (yr))
      {
      if ( (month_index < 1) || (month_index > 13))
         return (NULL);
      else
         return (leap_tab [month_index - 1]);
      }
   else
      {   
      if ( (month_index < 1) || (month_index > 12))
         return (NULL);
      else
         return (comm_tab [month_index - 1]);
      }
}
