/* dtlt_102.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of time comparison functions.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_5.h"

void print_util (int id, int h1, int m1, int s1, int h2, int m2, int s2);

#define EQ 0
#define NE 1
#define GT 2
#define LT 3
#define GE 4
#define LE 5
#define HE 6
#define ME 7
#define SE 8

void main (void)
{
   int test_id;
   char *tab [9] = {"Time Equal", "Time Not Equal", "Time Greater",
                    "Time Less", "Time Greater Or Equal", 
                    "Time Less Or Equal", "Hours Equal", "Minutes Equal",
                    "Seconds Equal"};

   for (test_id = 0; test_id < 9; test_id++)
       {
       printf ("%d. Test of %s.\n", test_id + 1, tab [test_id]);
       printf ("-- Time 1 --      -- Time 2 --\n");
       printf ("Hr   Mn   Sc      Hr   Mn   Sc      Result\n");
       printf ("--   --   --      --   --   --      ------\n\n");

/* Permutations */
   
       print_util (test_id, 1, 2, 2, 2, 2, 2);
       print_util (test_id, 2, 1, 2, 2, 2, 2);
       print_util (test_id, 2, 2, 1, 2, 2, 2);
       print_util (test_id, 2, 2, 2, 2, 2, 2);
   
/* One up */
   
       print_util (test_id, 23, 1, 1, 23, 1, 2);
       print_util (test_id, 23, 1, 2, 23, 1, 2);
       print_util (test_id, 23, 1, 3, 23, 1, 2);

/* Unequal hours */   

       print_util (test_id, 14, 10, 31, 19, 10, 31);
       print_util (test_id, 14, 10, 31, 19, 10, 31);
       print_util (test_id, 14, 10, 31, 19, 10, 31);
             
/* Unequal minutes */

       print_util (test_id, 18, 1, 3, 18, 2, 3);
       print_util (test_id, 18, 2, 3, 18, 2, 3);
       print_util (test_id, 18, 3, 3, 18, 2, 3);
       
/* Unequal seconds */

       print_util (test_id, 17, 3, 1, 17, 3, 2);
       print_util (test_id, 17, 3, 2, 17, 3, 2);
       print_util (test_id, 17, 3, 3, 17, 3, 2);
       
       printf ("\n");
       }
   
   printf ("\nEnd of time comparison routine tests.\n");
   
   return;
}

void print_util (int id, int h1, int m1, int s1, int h2, int m2, int s2)
{
   int status = 0;
   struct TIME_INFO t1, t2;

   t1.hours   = h1;
   t1.minutes = m1;
   t1.seconds = s1;
   t2.hours   = h2;
   t2.minutes = m2;
   t2.seconds = s2;

   switch (id)
          {
          case EQ: status = time_equal (&t1, &t2); break;
          case NE: status = time_not_equal (&t1, &t2); break;
          case GT: status = time_greater (&t1, &t2); break;
          case LT: status = time_less (&t1, &t2); break;
          case GE: status = time_greater_or_equal (&t1, &t2); break;
          case LE: status = time_less_or_equal (&t1, &t2); break;
          case HE: status = hours_equal (&t1, &t2); break;
          case ME: status = minutes_equal (&t1, &t2); break;
          case SE: status = seconds_equal (&t1, &t2); 
          }
          
   printf ("%2d   %2d   %2d      %2d   %2d   %2d",
           t1.hours, t1.minutes, t1.seconds, 
           t2.hours, t2.minutes, t2.seconds);
 
   if (status == 0)
      printf ("        No\n");
   else
      printf ("        Yes\n");
         
   return;
}
