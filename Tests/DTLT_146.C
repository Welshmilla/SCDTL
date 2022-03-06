/* dtlt_146.c

   Several different tests of the numerical accuracy of the floating 
   point arithmetic for 'type double' for a system.
   
*/

#include <stdio.h>

void main (void)
{
   int i;
   double x;

/* 
   For infinite precision mathematics, this expression for 'x' should 
   simply replace itself with the value of 1/3. In practice, accumulated
   error causes divergence on a finite precision computer. Most compiled
   code will blow up with a floating point error by 30 iterations.
*/

   printf ("Numerical accuracy tests for floating point arithmetic.\n");   
   printf ("\n1. Test of rounding error accumulation.\n\n");
   
   x = 1.0 / 3.0;
   
   for (i = 1; i < 26; i++)
       {
       x = (9.0 * x + 1.0) * x - 1.0;
       printf ("%2d   %lf\n", i, x);
       }
 
/* 
   The result of 27 iterations of squaring the value of 1.0000001 
   should be the value of 674530.4707, to ten significant figures. 
   See F. Gruenberger, 'Computer Recreation', Scientific American, 
   volume 250, April 1984, page 10. In practice, most compilers return 
   another value.
*/          

   printf ("\n2. Test of repeated squares.\n\n");
   x = 1.0000001;
   
   for (i = 1; i < 28; i++)
       {
       x = x * x;
       printf ("Iteration : %2d  Value : %lf\n", i, x);
       }

/* 
   Variable 'i' is the number of bits in the mantissa. The value 0.30103 is
   the logarithm to the base 10 of 2, so i * 0.30103 gives the number of
   significant digits in a decimal number.
*/

   printf ("\n3. Test for internal accuracy.\n\n");
   
   i = 0;
   x = 2.0;
   
   while ((x + 1.0) != x)
         {
         i++;
         x = x * 2.0;
         }
         
   printf ("Mantissa bits : %d   Significant digits : %lf\n", 
            i, i * 0.30103);
   
   printf ("\nEnd of floating point numerical accuracy tests.\n");
   
   return;    
}
