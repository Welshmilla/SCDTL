/* ifmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the name of the month in the International Fixed
   Calendar (IFC).
   
   INPUTS:
   1. month, type int, the index for the month. There are 13 months. The
      month names are those in the Gregorian calendar, with the exception
      that a 13th month, called 'Sol', is intercalated between the 6th 
      and 7th months. Thus, month 7 is 'Sol', month 8 is July, and all
      months after Sol have a month index one greater than they do in the
      Gregorian calendar. The names supplied are in English.
      
   OUTPUTS:
   1. Returned by routine, string, the name of the month identified by 
      the month index.
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold the largest string, which is 10 characters,
      including the terminating null.
      
   2. The routine returns NULL for invalid month indices (outside the
      range of 1 to 13).
*/

#include <stdio.h>

char *ifc_month_name (int month)
{
   char *tab [13] = {"January", "February", "March", "April", 
                     "May", "June", "Sol", "July", "August", 
                     "September", "October", "November", "December"};
                     
   if ((month < 1) || (month > 13))
      return (NULL);
      
   return (tab [month - 1]);   
}
