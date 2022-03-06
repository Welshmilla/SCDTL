/* dtlt_113.c

   Tests of the basic functions of a calendar for the 
   planet Mars.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "mars_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int year, month, days, error;
   double md, md2, diff1, diff2;
   long mdl;
   long tab [18] = {0L, 1L, 668L, 669L, 1337L, 1338L, 6017L, 6018L, 
                    66860L, 133720L, 668600L, 1337199L, 1337200L, 
                    2674398L, 2674399L, 21395184L, 21908000L, 21908801L};
   struct DATE_INFO date;

   printf ("Test of Martian calendar functions.\n");

   printf ("\n1. Test of MD# / Martian date conversion.\n");
   printf ("Test of selected MD#'s.\n");
   printf ("- Input  -   -- Martian Date ---   - Output -\n");
   printf ("   MD0       Year    Month   Day      MD0       Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (year = 0; year < 18; year++)
       {
       md = tab [year];
       date = MD0_to_martian_date (md);
       md2 = martian_date_to_MD0 (&date);
       diff1 = md - md2;
       
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               md, date.year, date.month, date.day, md2, diff1);
       }
       
   printf ("\n2. Test of MD# / Martian date conversion.\n");
   printf ("Test of mard 1 and boundary - MD# 0 through 6687.\n");
   printf ("- Input  -   -- Martian Date ---   - Output -\n");
   printf ("   MD0       Year    Month   Day      MD0       Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   diff1 = 0.0;
   diff2 = 0.0;  
   error = 0;
     
   for (mdl = 0L; mdl < 6688L; mdl++)
       {
       md = (double) mdl;
       date = MD0_to_martian_date (md);
       md2 = martian_date_to_MD0 (&date);
       diff1 = md - md2;
       
       if (diff1 != diff2)
          {
          error++;
          printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
                  md, date.year, date.month, date.day, md2, diff1);
          diff2 = diff1;
          }        
       }
       
   printf ("\nErrors : %d\n", error);

   printf ("\n3. Test of MD# / Martian date conversion.\n");
   printf ("Test of millennium 1 boundary - MD# 668590 through 668610.\n");
   printf ("- Input  -   -- Martian Date ---   - Output -\n");
   printf ("   MD0       Year    Month   Day      MD0       Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
       
   diff1 = 0.0;
   diff2 = 0.0;  
     
   for (mdl = 668590L; mdl < 668611L; mdl++)
       {
       md = (double) mdl;
       date = MD0_to_martian_date (md);
       md2 = martian_date_to_MD0 (&date);
       diff1 = md - md2;
       
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
                md, date.year, date.month, date.day, md2, diff1);
       }

   printf ("\n4. Test of MD# / Martian date conversion.\n");
   printf ("Test of marbimill 1 boundary - MD# 1337190 through 1337210.\n");
   printf ("- Input  -   -- Martian Date ---   - Output -\n");
   printf ("   MD0       Year    Month   Day      MD0       Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
       
   diff1 = 0.0;
   diff2 = 0.0;  
     
   for (mdl = 1337190L; mdl < 1337211L; mdl++)
       {
       md = (double) mdl;
       date = MD0_to_martian_date (md);
       md2 = martian_date_to_MD0 (&date);
       diff1 = md - md2;
       
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               md, date.year, date.month, date.day, md2, diff1);
       }

   printf ("\n5. Test of days in Martian month.\n");
   printf ("Year    Month   Days in month\n");
   printf ("-----   -----   -------------\n\n");

   year = 1;
   
   for (month = 1; month < 13; month++)
       {
       days = martian_days_in_month (year, month);
       printf ("%5d   %5d   %2d\n", year, month, days);
       }
           
   printf ("\n");
   
   month = 12;
   
   for (year = 1; year < 11; year++)
       {
       days = martian_days_in_month (year, month);
       printf ("%5d   %5d   %2d\n", year, month, days);
       }
           
   printf ("\n");
   
   for (year = 1990; year < 2011; year++)
       {
       days = martian_days_in_month (year, month);
       printf ("%5d   %5d   %2d\n", year, month, days);
       }
           
   printf ("\n");
   
   printf ("\n6. Test of Martian date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);

   printf ("\n");
   
   year = 1;   /* a leap year */
   
   for (month = 1; month < 13; month++)
       {
       print_util_1 (year, month, 1);
       days = martian_days_in_month (year, month);
       print_util_1 (year, month, days);
       print_util_1 (year, month, (days + 1));
       }

   printf ("\n");
   
   month = 12;  /* the month in which leap days are added */
   
   for (year = 1; year < 11; year++)
       {
       print_util_1 (year, month, 1);
       days = martian_days_in_month (year, month);
       print_util_1 (year, month, days);
       print_util_1 (year, month, (days + 1));
       }
       
   printf ("\n");
   
   for (year = 1999; year < 2002; year++)
       {
       print_util_1 (year, month, 1);
       days = martian_days_in_month (year, month);
       print_util_1 (year, month, days);
       print_util_1 (year, month, (days + 1));
       }    
   
   printf ("\n7. Test of Martian month names.\n");
   printf ("Index   Month Name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 15; month++)
       printf ("%5d   %10s\n", month, martian_month_name (month));
       
   printf ("\n8. Test of Martian month abbreviations.\n");
   printf ("Index   Abr\n");
   printf ("-----   ---\n\n");
     
   for (month = -2; month < 15; month++)
       printf ("%5d   %3s\n", month, martian_month_abbreviation (month));    
       
   printf ("\n9. Test of Martian decade number.\n");
   printf ("        Decade\n");
   printf ("Year    Number\n");
   printf ("-----   ------\n\n");
     
   for (year = -2; year < 22; year++)
       printf ("%5d   %6d\n", year, martian_decade_number (year));

   for (year = 990; year < 1012; year++)
       printf ("%5d   %6d\n", year, martian_decade_number (year));

   for (year = 1990; year < 2012; year++)
       printf ("%5d   %6d\n", year, martian_decade_number (year));

   for (year = 32000; year < 32012; year++)
       printf ("%5d   %6d\n", year, martian_decade_number (year));

   printf ("\nEnd of Martian calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_martian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}
