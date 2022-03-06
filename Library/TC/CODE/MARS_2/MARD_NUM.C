/* mard_num.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Martian decade number, or 'mard', for a given
   Martian year number.

   INPUTS:
   1. year, type int, the year in the Martian calendar system for which
      the mard is desired. Valid years are positive integers.
   
   OUTPUTS:
   1. Returned by routine, the mard number of the given year. Valid 
      outputs are positive integers.
   
   NOTES:
   1. The routine returns '0' for invalid input years (< 1).

   2. This is a utility routine for the Martian calendar system.
*/

int martian_decade_number (int year)
{
   if (year < 1)
      return (0);
      
   return (((year - 1) / 10) + 1);   
}
