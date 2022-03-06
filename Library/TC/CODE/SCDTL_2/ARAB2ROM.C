/* arab2rom.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts an Arabic number into its equivalent Roman numeral.
   
   INPUTS:
   1. n, type int, valid range is 1 to MAX_INT for the system.
   2. buff, pointer to type char, the string area which will contain
      the Roman numeral.
   
   OUTPUTS:
   1. buff, pointer to type char, string containing the Roman numeral
      corresonding to the integer input.
   
   NOTES:
   1. Returns a null string for input n < 1.

   2. Roman usage included symbols for numbers greater than  one thousand, 
      obtained by placing a horizontal bar above the letters V, X, L, C, 
      D and M, to indicate that the corresponding value should be multiplied 
      by one thousand. Thus, 'V' surmounted by a horizontal bar indicated 
      5,000. The table below gives values up to one million:
      
      V     5,000
      X    10,000
      L    50,000
      C   100,000
      D   500,000
      M 1,000,000
  
     The standard ASCII character set has no way to indicate these letters,
     using individual symbols. Therefore, this routine returns the lower
     case form of the corresponding letter for these values. A display
     routine may then either use this convention, convert the output to
     standard Roman usage with a multiple-line display, or alter the
     output in conformance with another convention.

   3. The routine, as implemented here, assumes a 16-bit integer, 
      with therefore a maximum positive integer value of 32767. 
      For systems with a larger 'type int', the routine can be easily
      expanded by adding more tables and tests of the same form.
      
   4. The output area must be large enough to receive the string
      returned by this routine. The worst case for length of a
      Roman numeral is the number '8' in any position, as it occupies
      four characters. Within the input range of 1 to 32767, the worst 
      case is 8888, which results in an output of "vMMMDCCCLXXXVIII", 
      or 17 characters, including the terminating null.
*/

#include <string.h>

void arabic_to_roman (int n, char *buff)
{
   char *ten_thousands [10] = {".", "x", "xx", "xxx", "xl", "l", 
                               "lx", "lxx", "lxxx", "xc"};
   char *thousands [10] = {".", "M", "MM", "MMM", "Mv", "v", 
                           "vM", "vMM", "vMMM", "Mx"};
   char *hundreds [10] = {".", "C", "CC", "CCC", "CD", "D", 
                          "DC", "DCC", "DCCC", "CM"};
   char *tens [10] = {".", "X", "XX", "XXX", "XL", "L", 
                      "LX", "LXX", "LXXX", "XC"};
   char *units [10] = {".", "I", "II", "III", "IV", "V", 
                       "VI", "VII", "VIII", "IX"};
   int m, i, length;

   buff [0] = '\0';
      
   if (n < 1)
      return;

   m = n;
   
/* 
   Insert a leading space in all cases, so all decade processes are
   concatenations and do not have to repeat a test for zero length.
   The space 'primes the string pump', and is then removed at the end.
*/
   
   strcpy (buff, " ");

   if (m >= 10000)
      {
      strcat (buff, ten_thousands [m / 10000]);
      m = m % 10000;
      }

   if (m >= 1000)
      {
      strcat (buff, thousands [m / 1000]);
      m = m % 1000;
      }

   if (m >= 100)
      {
      strcat (buff, hundreds [m / 100]);
      m = m % 100;
      }

   if (m >= 10)
      {
      strcat (buff, tens [m / 10]);
      m = m % 10;
      }   

   if (m >= 1)
      strcat (buff, units [m]);

/* Remove the leading string space by shifting the string left one char. */

   length = strlen (buff) + 1;

   for (i = 1; i < length; i++)
       buff [i - 1] = buff [i];

   return;
}
