/* badaynam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Baha'i day of the month for an integer in 
   the range of 1 to 19, representing the day number. The month name 
   is given in ASCII characters.
   
   Information is taken from "The Baha'i World", volume xviii, page 600,
   Baha'i World Centre, Haifa, Israel, 1986, supplied by Dr. Robert H. 
   Stockman of the Baha'i National Center, Evanston, IL.
   
   INPUTS:
   1. day_index, integer representing the day, as follows:
   
      Month
      Index   Month Name        Meaning
      -----   ----------     --------------- 
        1     Baha              'Splendor'
        2     Jalal             'Glory'
        3     Jamal             'Beauty'
        4     'Azamat           'Grandeur'
        5     Nur               'Light'
        6     Rahmat            'Mercy'
        7     Kalimat           'Words'  
        8     Kamal             'Perfection'
        9     Asma'             'Names' 
       10     'Izzat            'Might'  
       11     Mashiyyat         'Will'
       12     'Ilm              'Knowledge'
       13     Qudrat            'Power'
       14     Qawl              'Speech'
       15     Masa'il           'Questions'
       16     Sharaf            'Honor'
       17     Sultan            'Sovereignty'
       18     Mulk              'Dominion'
       19     'Ala'             'Loftiness' 
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the day
      number.
      
   NOTES:
   1. Returns NULL for days outside the 1 - 19 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 10 characters 
      in length, including the terminating null.
      
   3. The Baha'i faith calendar contains 19 whole months, each of 19 days,
      and an intercalary period of 4 days (5 days in leap years). Each day
      of a regular month is named, and the names are the same as the names
      of the nineteen months.
      
      NOTE that the intercalary period is positioned between the eighteenth
      and nineteenth months, and is therefore assigned a month index of '19',
      causing the nineteenth month to be assigned an index of 20. This 
      convention is used in the 'bahai_month_name ()' routine, in this 
      series.

      There is no intercalary day within a month, however, so the 19 month
      names are used for the 19 day names. The nineteenth day has the day
      index of 19. Thus, while this routine closely resembles the related
      'bahai_month_name ()' routine, that routine CANNOT be successfully 
      substituted for this one, nor can this routine be successfully 
      replaced by that one.
*/

#include <stdio.h>

char *bahai_day_name (int day_index)
{
   char *day_table [19] = {"Baha", "Jalal", "Jamal", "'Azamat", 
                           "Nur", "Rahmat", "Kalimat", "Kamal", 
                           "Asma'", "'Izzat", "Mashiyyat", "'Ilm",
                           "Qudrat", "Qawl", "Masa'il", "Sharaf",
                           "Sultan", "Mulk", "'Ala'"};

   if ( (day_index < 1) || (day_index > 19) )
      return (NULL);

   return (day_table [day_index - 1]);
}
