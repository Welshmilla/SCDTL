/* jamnthab.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns a standard 3-letter abbreviation for the name of the 
   month in the Jalali calendar.
   
   INPUTS:
   1. month, type int, the month in the Jalali calendar. Valid values
      are 1 through 12.
         
   OUTPUTS:
   1. Returned by routine, a string of 3 characters used as a standard
      3-letter abbreviation for the month name in the Jalali calendar.
      The abbreviation uses standard ASCII characters, and represents
      the first three letters of a common English transliteration of
      the month names.
      
   NOTES:
   1. Routine returns NULL for invalid months (outside the range of 
      1 through 12). No other validation is performed, and no warning is
      issued in this case.
      
   2. Names are transliterations of those in current use in Iran. The
      name of the tenth month is often written as "Day", but the potential
      for confusion with the English word 'day' is too great in the normal 
      context of use to permit this spelling. Here, we use another common
      form, "Dae". Another common form is "Dey".
      
   3. If the output of this routine is assigned to an output area, the
      area must be large enough to accomodate the string length
      returned by this routine, which is 4 characters, including the
      terminating null.  
*/

#include <stdio.h>

char *jalali_month_abbreviation (int month)
{
   char *tab1 [12] = {"FAR", "ORD", "KHO", "TIR", "MOR", "SHA", 
                      "MEH", "ABA", "AZA", "DAE", "BAH", "ESF"};
      
   if ((month < 1) || (month > 12))
      return (NULL);
   else
      return (tab1 [month - 1]);   
}
