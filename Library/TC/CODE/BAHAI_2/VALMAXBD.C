/* valmaxbd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine validates a date in the Badi calendar against the
   largest date which is permissible in the Badi calendar. This routine
   is not a COMPLETE validation of a Badi date. 
   
   INPUTS:
   1. badi, pointer to BADI_DATE structure containing the Badi date
      to be validated.
         
   OUTPUTS:
   1. Returned by routine, type int, an indicator wheether the Badi date
      exceeds the largest permissible Badi date in the SCDTL system:
      
      0 = Date is NOT VALID, exceeding the largest permissible Badi date.
      1 = Date is VALID, not exceeding the largest permissible Badi date.
      
   NOTES:
   1. The last Gregorian date representable in the SCDTL system is A.D.
      32767/12/31. This converts to 30924/16/01 B.E., which is the last
      Baha'i date that can be safely represented. This in turn converts
      to the Badi date 86/13/11/16/01 - Kull-i-Shay 86, Vahid 13, year 11, 
      month 16, day 1, which is therefore the largest date that can be 
      represented as a Badi date in the SCDTL system.
      
   2. To completely validate a Badi calendar date, use the routine in 
      this series, 'validate_date_badi ()'.
*/

#include "bahai_2.h"

int valid_date_badi_max (struct BADI_DATE *badi)
{
   int k, v, y;
   
   k = badi->kull_i_shay;
   v = badi->vahid;
   y = badi->year;
 
   if (k > 86)
      return (0);
   else
      {
      if (k == 86)
         {
         if (v > 13)
            return (0);
         else
            {
            if (v == 13)
               {
               if (y > 11)
                  return (0);
               }
            }   
         }
      }
      
   return (1);   
}
