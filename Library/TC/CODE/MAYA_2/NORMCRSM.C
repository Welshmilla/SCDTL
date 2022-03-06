/* normcrsm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to obtain the number of days within one Calendar Round 
   (CR) represented by the sum of the days in a complete CR calendar
   number. 
   
   INPUTS:
   1. sum, type long, the total number of elapsed days represented by a
      CR date.
      
   OUTPUTS:
   1. Returned by routine, type int, the remainder after all of the CR 
      cycles have been removed from the number. This number is always
      in the range of 0 to 18979, so it can be represented by a type 
      int. This remainder is used to determine the actual date within 
      the CR system of 18980 days.
   
   NOTES:
   1. This routine does not validate the inputs.
   
   2. Negative values of 'sum' are converted to positive values by adding
      18980.
      
   3. The 'magic number' of 18980 is the product of 365 and 52, and is
      thus the number of days in 52 occurrences of a 365 day year.
*/

int normalize_cr_sum (long sum)
{
   int irem;
   long psum, rem;
   
   psum = sum;
   
   while (psum < 0)
         psum += 18980L;
         
   rem = psum - ((psum / 18980L) * 18980L);
   irem = (int) rem;
   
   return (irem);
}
