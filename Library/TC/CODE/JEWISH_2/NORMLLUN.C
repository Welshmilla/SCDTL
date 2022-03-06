/* normllun.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine is a utility in the Jewish calendar system, to normalize
   a LONG_LUNA structure. It is typically used to normalize the values
   of the units in the structure, following an operation such as 
   multiplication or addition, which would cause units to become
   un-normalized.
   
   INPUTS:
   1. mi, type double, the floating point representation of the
      'months' unit in the LONG_LUNA structure.
   
   2. wi, type double, the floating point representation of the
      'weeks' unit in the LONG_LUNA structure.
      
   3. di, type double, the floating point representation of the
      'days' unit in the LONG_LUNA structure.   
      
   4. hi, type double, the floating point representation of the
      'hours' unit in the LONG_LUNA structure.   
   
   5. ki, type double, the floating point representation of the
      'halakim' unit in the LONG_LUNA structure.
   
   OUTPUTS:
   1. Returned by routine, a LONG_LUNA structure containing the normalized
      values for the constituent units.
   
   NOTES:
   1. 'Normalization' simply means that units are restored to values 
      which are less than the value which constitutes 'one' of the next
      higher unit, with carries being rippled to successively higher 
      units, as required.
      
   2. The units in the LONG_LUNA are:
   
       1. There are 1080 halakim (singular 'helek') in one hour. 
          Any value >= 1080 for 'ki' is converted to ki modulo 1080,
          and the quotient is carried to the hours unit. 
          
       2. There are 24 hours in one day. Any value >= 24 for 'hi' 
          is converted to hi modulo 24, and the quotient is carried 
          to the days unit.
          
       3. There are 7 days in one week. Any value >= 7 for 'di' 
          is converted to di modulo 7, and the quotient is carried 
          to the weeks unit.   
          
       4. There are 4 weeks in one month. Any value for 'wi' is 
          converted to wi modulo 4, and the quotient is carried to
          the months unit.

       5. The months units are simply accumulated.
                 
   3. The inputs to this routine are type double, because the operations
      performed on LONG_LUNA structures, which result in the need for 
      normalization, such as multiplication and addition, can produce
      intermediate results which can overflow the 'type long' which carries
      the structure information in normalized form.
      
      Therefore, usage of this routine assumes that five type double
      variables are used to perform the desired mathematical operations
      which will require normalization after they are completed.
      
      This routine should be performed after any mathematical operation
      which does not perform normalization itself.
      
*/

#include <math.h>
#include "jewish_1.h"

struct LONG_LUNA normalize_long_luna 
       (double mi, double wi, double di, double hi, double ki)
{
   double m, w, d, h, k;
   double carry, wr, dr, hr, kr;
   struct LONG_LUNA luna_out;

   m = mi;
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
   carry = (w - wr) / 4;
   m += carry;

   luna_out.months = (long) m;
   luna_out.weeks = (int) wr;
   luna_out.days = (int) dr;
   luna_out.hours = (int) hr;
   luna_out.halakim = (int) kr;
   
   return (luna_out);
}
