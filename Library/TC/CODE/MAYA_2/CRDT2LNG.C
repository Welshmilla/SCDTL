/* crdt2lng.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to calculate the total number of days represented by
   a date in the Calendar Round (CR) system. 
   
   INPUTS:
   1. c, pointer to the CR_DATE structure containing the date to convert.
   
   OUTPUTS:
   1. returned by routine, the number of days represented by the date.
   
   NOTES:
   1. The total is usually a number in the approximate range of 1.3 (10^6) 
      to 1.5 (10^6) days, for most actual Maya dates, and represents the 
      total number of elapsed days since an arbitrary starting date, which 
      is almost always '4 Ahau 8 Cumhu' for known dates from archaeological
      sources.
   
*/

#include "maya_1.h"

long cr_date_to_long (struct CR_DATE *cr)
{
   long sum;
   
   sum = (long) cr->kin;
   sum += (long) (cr->uinal) * 20L;
   sum += (long) (cr->tun) * 360L;
   sum += (long) (cr->katun) * 7200L;
   sum += (long) (cr->cycle) * 144000L;
   
   return sum;
}
