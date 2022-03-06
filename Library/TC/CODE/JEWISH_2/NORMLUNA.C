/* normluna.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine is a utility in the Jewish calendar system, to normalize
   a LUNATION structure. It is typically used to normalize the values
   of the units in the structure, following an operation such as 
   multiplication or addition, which would cause units to become
   un-normalized.
   
   INPUTS:
   1. wi, type double, the floating point representation of the
      'weeks' unit in the LUNATION structure.
      
   2. di, type double, the floating point representation of the
      'days' unit in the LUNATION structure.   
      
   3. hi, type double, the floating point representation of the
      'hours' unit in the LUNATION structure.   
   
   4. ki, type double, the floating point representation of the
      'halakim' unit in the LUNATION structure.   
   
   OUTPUTS:
   1. Returned by routine, a LUNATION structure containing the normalized
      values for the constituent units.
   
   NOTES:
   1. 'Normalization' simply means that units are restored to values 
      which are less than the value which constitutes one of the next
      higher unit, with carries being rippled to successively higher 
      units, as required.
      
   2. The units in the LUNATION are:
   
       1. There are 1080 halakim (singular 'helek') in one hour. 
          Any value >= 1080 for 'ki' is converted to ki modulo 1080,
          and the quotient is carried to the hours unit. 
          
       2. There are 24 hours in one day. Any value >= 24 for 'hi' 
          is converted to hi modulo 24, and the quotient is carried 
          to the days unit.
          
       3. There are 7 days in one week. Any value >= 7 for 'di' 
          is converted to di modulo 7, and the quotient is carried 
          to the weeks unit.   
          
       4. There are 4 weeks in one month. The 'months' unit does not 
          appear in the LUNATION structure. Therefore, any value for
          'wi' is converted to wi modulo 4, but the quotient is 
          discarded, since it cannot be carried to a next higher unit.
          
   3. The inputs to this routine are type double, because the operations
      performed on LUNATION structures, which result in the need for 
      normalization, such as multiplication and addition, can produce
      intermediate results which can overflow the 'type int' which carries
      the structure information in normalized form.
      
      Therefore, usage of this routine assumes that four type double
      variables are used to perform the desired mathematical operations
      which will require normalization after they are completed.
      
      This routine should be performed after any mathematical operation
      which does not perform normalization itself.
      
   4. Example usage. It is desired to multiple a LUNATION structure by
      the number 12, to obtain the result of one common year's worth
      of lunations. If the structure contains the values (0, 5, 12, 700),
      then the un-normalized structure would contain (0*12, 5*12, 12*12,
      12*700) = (0, 60, 144, 8400). These values contain values in lower
      units which clearly contain higher units. The value of 8400 halakim
      exceeds the number of 1080 halakim in one hour. The routine obtains
      the remainder 8400 mod 1080 = 840, and passes the (8400 - 840) =
      7560 halakim on to the hours unit, as (7560 / 1080) = 7 hours.
      
      The value of 144 hours is then incremented by the carry of 7, to
      become 144 + 7 = 151. Then, this value is subjected to the same 
      process of modulo division and carry out to the next higher unit.
      
      This entire process restores the values in the structure to those 
      which can be carried, and which are correct for the relationships
      between the various units.
*/

#include <math.h>
#include "jewish_1.h"

struct LUNATION normalize_luna (double wi, double di, double hi, double ki)
{
   double w, d, h, k;
   double carry, wr, dr, hr, kr;
   struct LUNATION luna_out;

   w = wi;
   d = di;
   h = hi;
   k = ki;

   kr = fmod (k, 1080);
   carry = (k - kr) / 1080;
   h += carry;
   hr = fmod (h, 24);
   carry = (h - hr) / 24;
   d += carry;
   dr = fmod (d, 7);
   carry = (d - dr) / 7;
   w += carry;
   wr = fmod (w, 4);
   
   luna_out.weeks = (int) wr;
   luna_out.days = (int) dr;
   luna_out.hours = (int) hr;
   luna_out.halakim = (int) kr;
   
   return (luna_out);
}
