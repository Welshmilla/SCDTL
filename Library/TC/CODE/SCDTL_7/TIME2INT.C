/* time2int.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Packs the values in a TIME_INFO structure into a single 'type int'
   variable of sixteen bits.
   
   INPUTS:
   1. time, a pointer to a TIME_INFO structure containing the time
      to be packed. Valid values of 'hours' are 0 - 23. Valid values
      of 'minutes' are 0 - 59. Valid values of 'seconds' are 0 - 59.
      
   OUTPUTS:
   1. Returned by routine, type int, the packed representation of the
      time input.
      
   NOTES:
   1. The value of the 'seconds' variable is NOT preserved with 
      complete accuracy. The packed representation stores units of
      two seconds. This is done because a completely accurate
      representation of all 3 units would require 17 bits, which is
      one more than will fit into a 16-bit type int. The accuracy of the
      smallest unit, seconds, is therefore compromised by one bit. If 
      accuracy is required to the level of unit seconds, another method of
      representation should be chosen. Note that this scheme is essentially 
      the same one chosen for the representation of 'file time' in DOS. In
      effect, only even-numbered seconds are preserved by this technique.

   2. The values of the inputs are chopped to the proper bit lengths,
      but no validation of the inputs is performed.
      
   3. Use the routine 'int_to_time ()' in this series to reverse the 
      packing procedure of this routine, and obtain the original time,
      subject to the caveat above concerning the units of seconds.   
*/

#include "timeinfo.h"

int time_to_int (struct TIME_INFO *time)
{
   int h, m, s, word;
   
   h = time->hours;
   m = time->minutes;
   s = time->seconds;

   h = h & 0x001F;        /* Chop hour input to 5 bits */
   m = m & 0x003F;        /* Chop minute input to 6 bits */
   s = s / 2;             /* Reduce seconds to 2-second units */
   s = s & 0x001F;        /* Chop s2 unit to 5 bits */
   h = h << 11;           /* Shift hours to bits 15-11 */
   h = h & 0xF800;        /* Ensure bits 10-0 are 0. Defensive. */
   m = m << 5;            /* Shift minutes to bits 10-5 */
   m = m & 0x07E0;        /* Ensure bits 15-11 and 4-0 are 0. Defensive. */
   word = 0x0000;         /* Initialize output area to zeroes */
   word = word | h;       /* Drop in bit positions 15-11 */
   word = word | m;       /* Drop in bit positions 10-5 */
   word = word | s;       /* Drop in bit positions 4-0 */
 
   return (word);
}
