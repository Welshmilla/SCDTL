/* badt2bd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine converts a date in the Baha'i calendar to the
   corrsponding date in the predecessor Badi calendar.
   
   INPUTS:
   1. bahai, pointer to a DATE_INFO structure containing the Baha'i
      calendar date to be converted.
      
   OUTPUTS:
   1. Returned by routine, a BADI_DATE structure containing the Badi
      date which is the equivalent of the Baha'i date input.
      
   NOTES:
   1. This routine does not validate the input date.
*/

#include "bahai_2.h"

struct BADI_DATE bahai_date_to_badi_date (struct DATE_INFO *bahai)
{
   int y;
   struct BADI_DATE badi;
   
   y = bahai->year;
   badi.kull_i_shay = ((y - 1) / 361) + 1;
   badi.vahid = (((y - 1) / 19) + 1) % 19;
   
   if (badi.vahid == 0)
      badi.vahid = 19;
      
   badi.year = y % 19;
   
   if (badi.year == 0)
      badi.year = 19;
      
   badi.month = bahai->month;
   badi.day = bahai->day;
   
   return (badi);
}
