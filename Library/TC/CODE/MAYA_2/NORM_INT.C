/* norm_int.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return an integer, modulo a given number.
   Negative inputs are corrected to positive values, in a circular 
   way. Zero results are set to the modulus. 
   
   This routine is used as a utility by Maya date routines, which require
   the particular usage of modularity and circularity.
   
   INPUTS:
   1. index, type int, the integer to be converted.
   2. modulus, type int, the modulus to use.
   
   OUTPUTS:
   1. returned by routine, type int, the output integer.
   
   NOTES:
   1. The modulus is not validated. Use of pre-defined values is suggested.
      The header file "maya_1.h" defines the most common moduli used in the
      Maya date system routines as:
      
      Modulus   Define name
      -------   -----------
      
       13        MOD_13
       19        MOD_19
       20        MOD_20
      260        MOD_260
      365        MOD_365
   
   2. Examples, for modulus 20:
   
      Input  Output
      -----  ------
        1      1
       19     19
       20     20
       21      1
       39     19
        0     20
       -1     19 
*/

int normalize_int (int index, int modulus)
{
   int i;
   
   i = index;
   
   i = i % modulus;
   
   if (i == 0)
      i = modulus;
      
   if (i < 0)
      i = (modulus + i);
      
   return (i);
}
