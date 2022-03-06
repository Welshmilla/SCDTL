/* dtlt_119.c

   Test of 'days_in_month_for_year ()' routine.

*/

#include <stdio.h>
#include "scdtl_2.h"

void print_util_1 (void);
void print_util_2 (int year, int month);

void main (void)
{
   int month;
   
   printf ("Test of days in month for year routine.\n");
   printf ("1. Test of month validation.\n");
   print_util_1 ();
   
   for (month = 0; month < 14; month++)
       print_util_2 (1995, month);

   printf ("\n2. Test of February.\n");
   print_util_1 ();
   
   print_util_2 (1800, 2);
   print_util_2 (1804, 2);
   print_util_2 (703, 2);
   print_util_2 (704, 2);
   
   printf ("\n3. Test of B.C. dates - common year.\n");
   print_util_1 ();

   for (month = 1; month < 13; month++)
       print_util_2 (-3, month);
       
   printf ("\n4. Test of B.C. dates - leap year.\n");
   print_util_1 ();

   for (month = 1; month < 13; month++)
       print_util_2 (0, month);    
   
   printf ("\n5. Test of October 1582.\n");
   print_util_1 ();
   
   print_util_2 (1582, 10);
      
   printf ("\nEnd of days in month for year routine tests.\n");
         
   return;
}

void print_util_1 (void)
{
   printf ("Year    Month   Days   Valid\n");
   printf ("-----   -----   ----   -----\n\n");
   
   return;
}

void print_util_2 (int year, int month)
{
   int days;
   
   days = days_in_month_for_year (year, month);
   printf ("%5d   %5d   %4d   ", year, month, days);
       
   if (days == 0)
      printf ("%5s\n", "No");
   else
      printf ("%5s\n", "Yes");
       
   return;   
}
