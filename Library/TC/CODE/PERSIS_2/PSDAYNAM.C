/* psdaynam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the day of the week in the Persian Solar 
   calendar, using the names in Persian.

   INPUTS:
   1. day_index, type int, an index for day of the week (DOW) which
      is consistent with the DOW convention used by the rest of the
      SCDTL system. The association of index, DOW and day name is 
      the following:

              -- Day of the Week (DOW) --
   Day Index  English      Persian 
   ---------  -----------  --------------
   0          Sunday       Yek-shanbeh
   1          Monday       Do-shanbeh
   2          Tuesday      Se-shanbeh 
   3          Wednesday    Chahar-shanbeh
   4          Thursday     Panj-shanbeh
   5          Friday       Jom'eh
   6          Saturday     Shanbeh      
         
   OUTPUTS:
   1. Returned by routine, string containing the name of the day of the
      week. The names of the days of the week are those supplied by 
      Mr. Hamed Eshraghian.
      
   NOTES:
   1. The Persian Solar calendar uses the convention that the week
      begins with Saturday. If local code uses an index assignment
      convention other than the SCDTL convention, a layer of conversion
      code will be needed to inter-convert the DOW codes. E.g., if local
      code uses the convention that Saturday has index 1, through Friday
      with index 7, then something along the lines of the following code 
      would be needed:
      
         int scdtl_index, local_index;
      
         scdtl_index = (local_index - 2);
      
         if (scdtl_index < 0)
            scdtl_index = 6;
         
         printf ("%s\n", persis_day_name (scdtl_index));         
      
      There are numerous possible variants. A shorter version for the 
      example assignment scheme would read:
      
         printf ("%s\n", persis_day_name ( (local_index + 5) % 7));

      If interconversion is an issue, short auxiliary routines should be
      written to perform the conversions in both directions.
      
   2. An area assigned to receive the output of this routine should
      contain enough space to receive the largest string which might
      be returned. This is 15 characters, including the terminating null.

   3. The routine returns a null string if the input index is not in the
      range of 0 through 6. No other validation is performed, and no
      warning is issued in this case.
      
*/

#include <stdio.h>

char *persis_day_name (int day_index)
{
   char *tab [7] = {"Yek-shanbeh", "Do-shanbeh", "Se-shanbeh", 
                    "Chahar-shanbeh", "Panj-shanbeh", "Jom'eh", 
                    "Shanbeh"};

   if ((day_index < 0) || (day_index > 6))
      return (NULL);
     
   return (tab [day_index]);                      
}
