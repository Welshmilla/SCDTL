/* dtlt_151.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Tests of the Persian Solar calendar routine for date validation
   and checks against equivalent Gregorian dates.

   The original code for the Persian Solar calendar was supplied by
   Mr. Hamed Eshraghian. It has been modified for consistency with
   the general SCDTL system.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "persis_2.h" 

void print_util_1 (int year, int month, int day);
void print_util_2 (int year, int month, int day);
void print_util_3 (int year, int month, int day);

void main (void)
{
   int year, month, day;
      
   printf ("Tests of Persian Solar calendar routines.\n");
   printf ("1. Test of date validation routine.\n");
   printf ("-Persian Solar-\n");
   printf ("Year  Month Day   Valid\n");
   printf ("----- ----- ---   -----\n\n");

   print_util_1 (0, 1, 1);             /* invalid year  */
   print_util_1 (1, 0, 1);             /* invalid month */
   print_util_1 (1, 1, 0);             /* invalid day   */

   year = 1;                           /* common year   */

   for (month = 1; month < 13; month++)
       {
       day = persis_days_in_month (year, month);
       print_util_1 (year, month, day);
       day++;
       print_util_1 (year, month, day);
       }
   
   year = 4;                           /* leap year     */

   for (month = 1; month < 13; month++)
       {
       day = persis_days_in_month (year, month);
       print_util_1 (year, month, day);
       day++;
       print_util_1 (year, month, day);
       }

   print_util_1 (32767, 12, 29);       /* Valid, last date         */    
   print_util_1 (32767, 12, 30);       /* Invalid, not a leap year */

   printf ("\n2. Test of conversion to Western date.\n");
   printf ("-Persian Solar-   --- Western ---\n");
   printf ("Year  Month Day   Year  Month Day   Julian Day\n");
   printf ("----- ----- ---   ----- ----- ---   ----------\n\n");

   for (year = 1; year < 11; year++)
       print_util_2 (year, 1, 1);

   printf ("\n");
   
   for (year = 1304; year < 1381; year++)
       print_util_2 (year, 1, 1);

   printf ("\n");
   print_util_2 (32767, 12, 29);       /* Over-runs Gregorian limit */
   
   printf ("\n3. Test of conversion from Western date.\n");
   printf ("--- Western ---   -Persian Solar-\n");
   printf ("Year  Month Day   Year  Month Day   Julian Day\n");
   printf ("----- ----- ---   ----- ----- ---   ----------\n\n");

   print_util_3 (   1, 1,  1);         /* Before PS epoch   */
   print_util_3 ( 622, 3, 18);         /* PS epoch date - 1 */
   print_util_3 ( 622, 3, 19);         /* PS epoch date     */
   print_util_3 ( 622, 3, 20);         /* PS epoch date + 1 */
   print_util_3 (1925, 3, 30);         /* PS start date - 1 */
   print_util_3 (1925, 3, 31);         /* PS start date     */
   print_util_3 (1925, 4,  1);         /* PS start date + 1 */
   printf ("\n");
   
   for (year = 1925; year < 2002; year++)
       print_util_3 (year, 1, 1);

   printf ("\n");
   print_util_3 (32767, 12, 31);       /* Last PS date convertible */

   printf ("\nEnd of Persian Solar calendar tests.\n");

   return;
}

void print_util_1 (int year, int month, int day)
{
   int status;
   struct DATE_INFO date1;
   
   date1 = make_date (year, month, day);
   status = valid_date_persis (&date1);

   printf ("%5d %5d %3d   ", date1.year, date1.month, date1.day);

   if (status)
      printf ("Yes\n");
   else
      printf ("No\n");
          
   return;
}

void print_util_2 (int year, int month, int day)
{   
   double jd;
   struct DATE_INFO date1, date2;
   
   date1 = make_date (year, month, day);
   jd = persis_date_to_JD0 (&date1);
   date2 = JD0_to_date (jd);
   
   printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n", 
           date1.year, date1.month, date1.day,
           date2.year, date2.month, date2.day, jd);
   
   return;
}

void print_util_3 (int year, int month, int day)
{   
   double jd;
   struct DATE_INFO date1, date2;
   
   date1 = make_date (year, month, day);
   jd = date_to_JD0 (&date1);
   date2 = JD0_to_persis_date (jd);
   
   printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n", 
           date1.year, date1.month, date1.day,
           date2.year, date2.month, date2.day, jd);
   
   return;
}
