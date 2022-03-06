/* psmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the month in the Persian Solar calendar.

   INPUTS:
   1. month, type int, an index for the number of the month, using 
      the common convention that '1' indicates the first month, etc.
      Valid values are 1 through 12.
      
   OUTPUTS:
   1. Returned by routine, a string containing the name of the month
      for the given index.

   The names of the months, as supplied by Mr. Hamed Eshraghian, are 
   as follows:
     
     Month   Name      Days in month
     ----- ----------- -------------
       1   Farvardin      31
       2   Ordibehesht    31
       3   Khordad        31
       4   Teer           31
       5   Mordad         31
       6   Shahrivar      31
       7   Mehr           30
       8   Aban           30
       9   Azar           30
      10   Dey            30
      11   Bahman         30
      12   Esfand         29 (30 in leap years)
      
   NOTES:
   1. The routine returns a null string if the input 'month' is not
      in the range 1 through 12. No other validation is performed, and
      no warning is issued in this case.
   
   2. An area which is to receive the output of the routine should
      contain sufficient space to receive the largest string which 
      can be returned. This is 12 characters, including the terminating 
      null.
*/

#include <stdio.h>

char *persis_month_name (int month)
{
   char *tab [12] = {"Farvardin", "Ordibehesht", "Khordad",
                     "Teer", "Mordad", "Shahrivar",
                     "Mehr", "Aban", "Azar",
                     "Dey", "Bahman", "Esfand"};

   if ((month < 1) || (month > 12))
      return (NULL);
      
   return (tab [month - 1]);
}
