/* dtlt_136.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of the length of the tropical year implied by the Persian Solar
   calendar leap year rule.
   
*/

#include <stdio.h>
#include "persis_2.h"

void print_util_1 (int test, int beg, int end);

void main (void)
{
   printf ("Test of the length of the Persian Solar year.\n");
   print_util_1 (1, 1, 101);
   print_util_1 (2, 1, 401);
   print_util_1 (3, 1, 1001);
   print_util_1 (4, 1, 4001);
   print_util_1 (5, 1, 10001);
   print_util_1 (6, 1, 32766);
      
   printf ("\nEnd of Persian Solar calendar test of year length.\n");
   
   return;   
}

/* The actual length of the solar year used for these tests is 
   365.242196 days. This value is not constant, but varies slightly and
   unpredictably due to variations in the rotational speed of the Earth.
   The value is the one currently used for astronomical purposes, and
   is treated here as a constant.
*/

void print_util_1 (int test, int beg, int end)
{
   int year;
   long n, sum, count;
   double length, error;
   const double actual = 365.242196;
   
   count = (long) (end - beg);
   
   printf ("\n%d. Test of %ld years, %d - %d A.H.S.\n", 
            test, count, beg, (end - 1));
      
   n = 0L;
   
   for (year = beg; year < end; year++)
       {
       if (persis_leap_year (year))
          n++;
       }
       
   sum = (n * 366L) + ((count - n) * 365L);
   length = ((double) sum) / ((double) count);
   error = actual - length;
   
   printf ("Number of leap years : %ld\n", n);
   printf ("Total number of days : %ld\n", sum);
   printf ("Computed year length : %10.6lf\n", length);
   printf ("Year length error    : %10.6lf\n", error);
   
   return;
}
