/* lng2crdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility to convert a type long, representing a total number of days,
   to a corresponding CR_DATE structure Calendar Round date. 
   
   INPUTS:
   1. sum, type long, the number of days.
   
   OUTPUTS:
   1. returned by routine, CR_DATE structure representing the input days in
      CR long count form.
   
   NOTES:
   1. The input is converted internally to a number modulo 2,879,965, which 
      is the maximum value that a CR_DATE can have (19.19.19.17.19). Any
      input number exceeding this value is converted to a number within the
      range of 0 to 2,879,965. NOTE that this value assumes that the unit
      of 'cycle' is counted modulo 20, not modulo 13. This is an area of
      controversy.

   2. Negative values of 'sum' are converted internally to positive values
      by adding 2879965.   
*/

#include "maya_1.h"

struct CR_DATE long_to_cr_date (long sum)
{
   long cycle, katun, tun, uinal, kin, rem, psum;
   struct CR_DATE cr;
   
   psum = sum;
   
   while (psum < 0)
         psum += 2879965L;
         
   rem = psum - ((psum / 2879965L) * 2879965L);
   cycle = rem / 144000L;
   rem -= (cycle * 144000L);
   katun = rem / 7200L;
   rem -= (katun * 7200L);
   tun = rem /360L;
   rem -= (tun * 360L);
   uinal = rem / 20L;
   kin = (rem - (uinal * 20L));

   cr.cycle = (int) cycle;
   cr.katun = (int) katun;
   cr.tun = (int) tun;
   cr.uinal = (int) uinal;
   cr.kin = (int) kin;
   
   return (cr);   
}
