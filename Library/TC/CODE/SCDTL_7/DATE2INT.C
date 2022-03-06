/* date2int.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Packs the values in a DATE_INFO structure into a single 'type int'
   variable of sixteen bits.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the date
      to be packed. Valid values for 'year' in the date are given by
      (PACK_DATE_YEAR + n), where 0 <= n <= 127. Valid values for
      'month' are 1 - 12. Valid values for 'day' are 1 - 31.
      
   OUTPUTS:
   1. Returned by routine, type int, the packed representation of the
      date input.
      
   NOTES:
   1. The value of the 'year' variable is preserved as an offset. This 
      is done because the representation of 'month' requires 4 bits and
      the representation of 'day' requires 5 bits, leaving 7 bits in a 
      16-bit 'type int' variable for the representation of the year,
      permitting a range of 128 years to be represented. Therefore, the
      year preserved in this routine is assumed to be an offset from
      a year which is treated as a local system epoch. The value of the
      offset is defined by the value PACK_DATE_YEAR. The value of this
      offset should be less than or equal to the smallest year value in
      the application. If it is not, the value of (year - offset) can be
      negative, and so the chopped value may not be the expected one. 
      
      Note that this value may be re-defined for different applications. 
      It may be reset to the beginning of each year, e.g., for applications 
      which store data on a calendar year basis. 
      
      Note that this scheme is essentially the same one chosen for the 
      representation of 'file date' in DOS.

   2. The values of the inputs are chopped to the proper bit lengths,
      but no validation of the inputs is performed.
      
   3. Use the routine 'int_to_date ()' in this series to reverse the
      packing procedure of this routine and obtain the original date.
*/

#include "scdtl_7.h"

int date_to_int (struct DATE_INFO *date)
{
   int y, m, d, word;
   
   y = date->year;
   m = date->month;
   d = date->day;

   y -= PACK_DATE_YEAR;   /* Subtract the year offset for the system */
   y = y & 0x007F;        /* Chop input year to 7 bits */
   m = m & 0x000F;        /* Chop input month to 4 bits */
   d = d & 0x001F;        /* Chop input day to 5 bits */
   y = y << 9;            /* Shift year to bits 15-9 */
   y = y & 0xFE00;        /* Ensure bits 8-0 are 0. Defensive. */
   m = m << 5;            /* Shift month to bits 8-5 */
   m = m & 0x01E0;        /* Ensure bits 15-9 and 4-0 are 0. Defensive. */
   word = 0x0000;         /* Initialize output area to zeroes */
   word = word | y;       /* Drop in bit positions 15-9 */
   word = word | m;       /* Drop in bit positions 8-5 */
   word = word | d;       /* Drop in bit positions 4-0 */
 
   return (word);
}
