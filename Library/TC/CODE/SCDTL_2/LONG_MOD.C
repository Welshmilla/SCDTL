/* long_mod.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Performs the 'modulo' operation for 'type long' arguments, and returns
   a type long result. This function returns the remainder of the
   division of 'n' by 'modulus'. This routine performs the same essential
   function as the '%' modulo operator.
   
   INPUTS:
   1. n, type long, the dividend.
   
   2. modulus, type long, the divisor.
   
   OUTPUTS:
   1. Returned by routine, type long, the remainder of (n / modulus).
   
   NOTES:
   1. This is a utility routine for performing modulo arithmetic with
      type long arguments, typically used for converting numbers to 
      smaller component units.
      
   2. This routine is not necessary with most compilers, since the
      modulo operator, '%', functions correctly for 'type long' with
      them. In certain cases, this operator is not provided, or does 
      not function correctly. This routine is therefore used as a
      replacement throughout the SCDTL system.
*/

long long_mod (long n, long modulus)
{
   long n1;
   
   n1 = n - (n / modulus) * modulus;
   
   return (n1);
}
