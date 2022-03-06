/* dtlt_120.c

   Test of 'month_type ()' routine.

*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"

void print_util_1 (void);
void print_util_2 (int year, int month);

void main (void)
{
   int month;
   
   printf ("Test of month type routine.\n");
   printf ("1. Test of month validation.\n");
   print_util_1 ();
   
   for (month = 0; month < 14; month++)
       print_util_2 (1995, month);

   printf ("\n2. Test of February.\n");
   print_util_1 ();
   print_util_2 (1800, 2);     /* Gregorian, common */
   print_util_2 (1804, 2);     /* Gregorian, leap   */
   print_util_2 (703, 2);      /* Julian, common    */
   print_util_2 (704, 2);      /* Julian, leap      */
   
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
      
   printf ("\nEnd of month type routine tests.\n");
         
   return;
}

void print_util_1 (void)
{
   printf ("                Day of Wk   Month\n");
   printf ("Year    Month   on  Day 1   Type    Valid\n");
   printf ("-----   -----   ---------   -----   -----\n\n");
   
   return;
}

void print_util_2 (int year, int month)
{
   double jd;
   int index, type;
   struct DATE_INFO date;
   
   date = make_date (year, month, 1);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   type = month_type (year, month);
   printf ("%5d   %5d   %9s   %5d   ", 
           year, month, day_of_week_name (index), type);
       
   if (type == 0)
      printf ("%5s\n", "No");
   else
      printf ("%5s\n", "Yes");
       
   return;   
}
