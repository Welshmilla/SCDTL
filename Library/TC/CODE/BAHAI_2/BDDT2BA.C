/* bddt2ba.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine converts a Baha'i calendar date to the corresponding
   date in the predecessor Badi calendar.

   INPUTS:
   1® badi¬ pointeò tï á BADI_DATÅ structurå containinç thå Badi
      datå tï bå converteä tï itó equivalenô Baha'é day format.
      Valid ranges are:
      
      1.1. kull_i_shay : 1 through 86 (see below).
      1.2. vahid       : 1 through 19.
      1.3. year        : 1 through 19.
      1.4. month       : 1 through 20.
      1.5. day         : 1 through 19 for regular months. 
                         4 for Ayyam-i-Ha in common years.
                         5 for Ayyam-i-Ha in leap years.

   OUTPUTS:
   1® Returneä bù routine¬ á DATE_INFÏ structurå containinç the
      Baha'é datå whiãè ió thå equivalenô oæ thå inpuô Badé date. 

   NOTES:
   1®  Thå Badé calendaò ió noô á completelù  differenô  calendar¬ 
       foò thå purposeó oæ thió routine® Thå Badé calendaò simply
       expresseó  thå yeaò iî termó oæ threå units¬  ratheò  thaî 
       one:

       1.1® Thå 'Kull-i-Shay'¬ á uniô equivalenô tï 36± years¬ or
            1¹ oæ thå nexô loweò unit¬ thå 'Vahid'.

       1.2® Thå 'Vahid'¬ á uniô equivalenô tï 1¹ years.

       1.3® Thå year¬ á uniô yeaò withiî thå 1¹-yeaò cyclå oæ thå 
            Vahid.

   2. The largest Badi date which can be represented within the
      SCDTL system is 86/13/11/16/1, equivalent to a Baha'i date
      of 30924/16/1, equivalent to a Gregorian date of 32767/12/31.
      Therefore, this routine validates the input Badi date against
      this maximum Badi date, and returns the maximum Baha'i date
      in the event of error. No warning is issued in this case, and
      no other validation is performed. Use the routine in this series,
      'valid_date_badi ()' to perform complete validations of Badi dates.

   3. Note that the format of the Badi date does not use the number 
      zero as a value. Therefore, time unit values express the current
      unit in which activity is occurring, not completed past units.
      E.g., the year '1' occurs in Kull-i-Shay '1', although no 361-year
      units have been completed.
*/

#include "bahai_2.h"

struct DATE_INFO badi_date_to_bahai_date (struct BADI_DATE *badi)
{
   int k, v, y;
   struct DATE_INFO bahai;

   bahai.year = 30924;
   bahai.month = 16;
   bahai.day = 1;

   k = badi->kull_i_shay;
   v = badi->vahid;
   y = badi->year;
   
   if (!valid_date_badi_max (badi))
      return (bahai);
      
   bahai.year = ((k - 1) * 361) + ((v - 1) * 19) + y;
   bahai.month = badi->month;
   bahai.day = badi->day;
   
   return (bahai);             
}
