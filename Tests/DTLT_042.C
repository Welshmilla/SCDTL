/* dtlt_042.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of date comparison functions.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_5.h"

void print_util (int id, int y1, int m1, int d1, int y2, int m2, int d2);

#define EQ 0
#define NE 1
#define GT 2
#define LT 3
#define GE 4
#define LE 5
#define YE 6
#define ME 7
#define DE 8
#define DM 9

/* Code starts */

void main (void)
{
   int test_id;
   char *tab [10] = {"Date Equal", "Date Not Equal", "Date Greater",
                    "Date Less", "Date Greater Or Equal", 
                    "Date Less Or Equal", "Year Equal", "Month Equal",
                    "Day Equal", "Day-Month Equal"};

   for (test_id = 0; test_id < 10; test_id++)
       {
       printf ("%d. Test of %s.\n", test_id + 1, tab [test_id]);
       printf ("--- Date 1 ---      --- Date 2 ---            \n");
       printf ("Year   Mo   Da      Year   Mo   Da      Result\n");
       printf ("----   --   --      ----   --   --      ------\n\n");

/* Permutations */
   
       print_util (test_id, 1, 2, 2, 2, 2, 2);
       print_util (test_id, 2, 1, 2, 2, 2, 2);
       print_util (test_id, 2, 2, 1, 2, 2, 2);
       print_util (test_id, 2, 2, 2, 2, 2, 2);
   
/* One up */
   
       print_util (test_id, 1994, 1, 1, 1994, 1, 2);
       print_util (test_id, 1994, 1, 2, 1994, 1, 2);
       print_util (test_id, 1994, 1, 3, 1994, 1, 2);

/* Unequal years */   

       print_util (test_id, 1491, 10, 31, 1492, 10, 31);
       print_util (test_id, 1492, 10, 31, 1492, 10, 31);
       print_util (test_id, 1493, 10, 31, 1492, 10, 31);
             
/* Unequal months */

       print_util (test_id, 1856, 1, 3, 1856, 2, 3);
       print_util (test_id, 1856, 2, 3, 1856, 2, 3);
       print_util (test_id, 1856, 3, 3, 1856, 2, 3);
       
/* Unequal days */

       print_util (test_id, 1792, 3, 1, 1792, 3, 2);
       print_util (test_id, 1792, 3, 2, 1792, 3, 2);
       print_util (test_id, 1792, 3, 3, 1792, 3, 2);
       
       printf ("\n");
       }
   
   printf ("\nEnd of date comparison routine tests.\n");
   
   return;
}

void print_util (int id, int yr1, int mo1, int da1, 
                 int yr2, int mo2, int da2)
{
   int status = 0;
   struct DATE_INFO d1, d2;

   d1.year  = yr1;
   d1.month = mo1;
   d1.day   = da1;
   d2.year  = yr2;
   d2.month = mo2;
   d2.day   = da2;

   switch (id)
          {
          case EQ: status = date_equal (&d1, &d2); break;
          case NE: status = date_not_equal (&d1, &d2); break;
          case GT: status = date_greater (&d1, &d2); break;
          case LT: status = date_less (&d1, &d2); break;
          case GE: status = date_greater_or_equal (&d1, &d2); break;
          case LE: status = date_less_or_equal (&d1, &d2); break;
          case YE: status = year_equal (&d1, &d2); break;
          case ME: status = month_equal (&d1, &d2); break;
          case DE: status = day_equal (&d1, &d2); break;
          case DM: status = day_and_month_equal (&d1, &d2);
          }
          
   printf ("%4d   %2d   %2d      %4d   %2d   %2d",
           d1.year, d1.month, d1.day, d2.year, d2.month, d2.day);
 
   if (status == 0)
      printf ("        No\n");
   else
      printf ("        Yes\n");
         
   return;
}
