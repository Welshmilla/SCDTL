/* frmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the French Revolutionary month of the year for an 
   integer in the range of 1 to 13, representing the month number. The 
   month name is given in ASCII characters.
   
   Information is taken from 'French Revolutionary Calendar', New York
   Zoetrope, 1982, ISBN 0-918432-43-X.
   
   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Vendemiaire       'Vintage'
       2 = Brumaire          'Mist'
       3 = Frimaire          'Frost'

       4 = Nivose            'Snow'
       5 = Pluviose          'Rain'
       6 = Ventose           'Wind'
       
       7 = Germinal          'Budding'
       8 = Floreal           'Blossom'
       9 = Prairial          'Meadow'
       
       10 = Messidor         'Harvest'
       11 = Thermidor        'Heat'
       12 = Fructidor        'Fruit'
       
       13 = Sansculottides   'Days of the Sansculottes'
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 15 characters 
      in length, including the terminating null.
      
   3. The French Revolutionary calendar consisted of 12 months of 30 days,
      and an epagomenal period of 5 days (6 days in leap years). The 
      epagomenal period is here treated as a thirteenth 'month', but in 
      the FRC was considered to be a period of epagomenal days, called 
      the 'Sansculottides' to honor the poor (the 'sanscullotes', or 
      'pantsless'). Each of the epagomenal days has a separate name, 
      rather than a number. Thus, the first day of the epagomenal period 
      is not 'Sansculottides 1', but rather is the day 'De La Vertu'.
      
      The epagomenal days are:
      
      1    De La Vertu          'Virtue'
      2    Du Genie             'Genius'
      3    Du Travail           'Work'
      4    De L'Opinion         'Opinion'
      5    Des Recompenses      'Rewards'
      6    De La Revolution     'Revolution'

      4. The FRC was intended to be a perpetual calendar, due to the 
         use of the epagomenal days, which do not belong to any month.
         The fact that the intercalary days are not inserted in the same
         day-month-year positions in the Gregorian and FRC calendars,
         however, means that the two calendars are not synchronized
         for all years. In addition, the use of the Julian leap year
         rule for the FRC means that the Gregorian year of A.D. 1800,
         which is NOT a leap year, by the Gregorian rule, introduces
         one of the cumulative one-day errors between the Gregorian and
         Julian calendar (or FRC).
         
      5. The FRC used other divisions, including the 'Decade' of ten days
         corresponding to a 'week'. The use of the epagomenal days means
         that the 'Decade' cannot be used in a systematic cyclic manner
         over a period of more than one year. A period of four years is 
         a 'Franciade'.
*/

#include <stdio.h>

char *frc_month_name (int month_index)
{
   char *month_table [13] = {"Vendemiaire", "Brumaire", "Frimaire", 
                             "Nivose", "Pluviose", "Ventose", 
                             "Germinal", "Floreal", "Prairial", 
                             "Messidor", "Thermidor", "Fructidor", 
                             "Sansculottides"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}
