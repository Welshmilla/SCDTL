/* bamnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Baha'i month of the year for an integer in 
   the range of 1 to 20, representing the month number. The month name 
   is given in ASCII characters.
   
   Information is taken from the Baha'i calendar for the year 152 B.E.
   (A.D. 1995-1996), published by the Baha'i Publishing Trust, Wilmette,
   IL.
   
   INPUTS:
   1. month_index, integer representing the month, as follows:
   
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
       19     Ayyam-i-Ha        Intercalary Days
       20     'Ala'             'Loftiness' 
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 20 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 10 characters 
      in length, including the terminating null.
      
   3. The Baha'i faith calendar consists of 19 months of 19 days,
      and an intercalary period of 4 days (5 days in leap years), which
      is inserted between the end of the eighteenth and the beginning
      of the nineteenth months. The intercalary period is here treated 
      as a nineteenth 'month'. 
      
      The nineteenth month is therefore assigned an index of 20, and this 
      convention MUST be observed by the calling routine.
      
   4. This routine cannot be replaced by the 'bahai_day_name ()' routine,
      since that routine uses index 19 for the nineteenth day, corresponding
      to the nineteenth month. There is no intercalary day in the month,
      corresponding to the Ayyam-i-Ha.
*/

#include <stdio.h>

char *bahai_month_name (int month_index)
{
   char *month_table [20] = {"Baha", "Jalal", "Jamal", "'Azamat", 
                             "Nur", "Rahmat", "Kalimat", "Kamal", 
                             "Asma'", "'Izzat", "Mashiyyat", "'Ilm",
                             "Qudrat", "Qawl", "Masa'il", "Sharaf",
                             "Sultan", "Mulk", "Ayyam-i-Ha", "'Ala'"};

   if ( (month_index < 1) || (month_index > 20) )
      return (NULL);

   return (month_table [month_index - 1]);
}
