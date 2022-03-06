/* n_ascent.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Returns  the  date  of the anniversary of "The  Night of Ascent"
   for a given year in the Islamic calendar.
         
   INPUTS:
   1.  year,  type  int, a year 'Anno  Hegirae'  in  the  Islamic 
   calendar. Valid inputs are positive integers in the range of 1 
   to   32767,  for  a  16-bit  integer.  Islamic  year  A.H.   1 
   corresponds to A.D. 622 in the Western (Julian) calendar.
   
   OUTPUTS:
   1.  returned by routine, a DATE_INFO structure containing  the 
   date  on  which "The Night of Ascent" falls for the indicated 
   year.
         
   NOTES:
   1.  This  routine intercepts years prior to A.H. 1,  and  sets 
   them  to the value of '1'. No warning is issued in this  case. 
   No other validation is performed, and no warning is issued  in 
   this case.
*/

#include "islam_1.h"

struct DATE_INFO night_of_ascent (int ah_year)
{
   struct DATE_INFO date;

   if (ah_year < 1)
      date.year = 1;
   else   
      date.year = ah_year;
      
   date.month = 7;
   date.day = 27;

   return (date);   
}
