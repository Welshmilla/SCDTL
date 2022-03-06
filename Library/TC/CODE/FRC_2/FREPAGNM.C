/* frepagnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the names of the six epagomenal days at the end of the French 
   Revolutionary calendar. The day name is given in ASCII characters.
   
   Information is taken from 'French Revolutionary Calendar', New York
   Zoetrope, 1982, ISBN 0-918432-43-X.
   
   INPUTS:
   1. day_index, type int, representing the epagomenal day in the period
      called the 'Sansculottides', as:
   
      1    De La Vertu          'Virtue'
      2    Du Genie             'Genius'
      3    Du Travail           'Work'
      4    De L'Opinion         'Opinion'
      5    Des Recompenses      'Rewards'
      6    De La Revolution     'Revolution' (leap years, only)
   
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the day
      number.
      
   NOTES:
   1. Returns NULL for days outside the 1 - 6 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 17 characters 
      in length, including the terminating null.
      
   3. The French Revolutionary calendar consisted of 12 months of 30 days,
      and an epagomenal period of 5 days (6 days in leap years). The 
      epagomenal period is treated in this series as a thirteenth 'month', 
      but in the FRC was considered to be a period of epagomenal days, 
      called the 'Sansculottides' to honor the poor (the 'sanscullotes', 
      or 'pantsless'). Each of the epagomenal days has a separate name, 
      rather than a number. Thus, the first day of the epagomenal period 
      is not 'Sansculottides 1', but rather is the day 'De La Vertu'.
*/

#include <stdio.h>

char *frc_epagomenal_day_name (int day_index)
{
   char *day_table [6] = {"De La Vertu", "Du Genie", "Du Travail", 
                          "De L'Opinion", "Des Recompenses",
                          "De La Revolution"};

   if ( (day_index < 1) || (day_index > 6) )
      return (NULL);

   return (day_table [day_index - 1]);
}
