/* ifmnthab.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns a standard three-character abbreviation for the name 
   of the month in the International Fixed Calendar (IFC).
   
   INPUTS:
   1. month, type int, the index for the month. There are 13 months. The
      month names are those in the Gregorian calendar, with the exception
      that a 13th month, called 'Sol', is intercalated between the 6th 
      and 7th months. Thus, month 7 is 'Sol', month 8 is July, and all
      months after Sol have a month index one greater than they do in the
      Gregorian calendar. 
      
   OUTPUTS:
   1. Returned by routine, string, a three-letter abbreviation for the 
      name of the month identified by the month index. The following
      abbreviations are used:
      
      Month       Abbreviation      Month       Abbreviation           
      -------     ------------      -------     ------------        
      January     JAN               July        JUL         
      February    FEB               August      AUG         
      March       MAR               September   SEP         
      April       APR               October     OCT         
      May         MAY               November    NOV         
      June        JUN               December    DEC         
      Sol         SOL
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold the largest string, which is 4 characters,
      including the terminating null.
      
   2. The routine returns NULL for invalid month indices (outside the
      range of 1 to 13).
*/

#include <stdio.h>

char *ifc_month_abbreviation (int month)
{
   char *tab [13] = {"JAN", "FEB", "MAR", "APR", 
                     "MAY", "JUN", "SOL", "JUL", "AUG", 
                     "SEP", "OCT", "NOV", "DEC"};
                     
   if ((month < 1) || (month > 13))
      return (NULL);
      
   return (tab [month - 1]);   
}
