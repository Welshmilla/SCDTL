/* end_fast.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Returns  the  date  of "The End of Fasting" in the Islamic 
   calendar. This date is the first day of the tenth month. In
   religious practice, the month is defined by the visibility
   of the new crescent moon.
         
   INPUTS:
   1.  year,  type  int, a year 'Anno  Hegirae'  in  the  Islamic 
   calendar. Valid inputs are positive integers in the range of 1 
   to   32767,  for  a  16-bit  integer.  Islamic  year  A.H.   1 
   corresponds to A.D. 622 in the Western (Julian) calendar.
   
   OUTPUTS:
   1.  returned by routine, a DATE_INFO structure containing  the 
   date  on  which "The End of Fasting"  falls  for  the indicated 
   year.
         
   NOTES:
   1.  This  routine intercepts years prior to A.H. 1,  and  sets 
   them  to the value of '1'. No warning is issued in this  case. 
   No other validation is performed, and no warning is issued  in 
   this case.
*/

#include "islam_1.h"

struct DATE_INFO end_of_fast (int ah_year)
{
   struct DATE_INFO date;

   if (ah_year < 1)
      date.year = 1;
   else   
      date.year = ah_year;
      
   date.month = 10;
   date.day = 1;

   return (date);   
}
