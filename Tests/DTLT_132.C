/* dtlt_132.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the International Fixed Calendar (IFC).

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_6.h"
#include "ifc_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int year, month, days, end, n, x;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of International Fixed Calendar basic functions.\n");
   
   printf ("\n1. Test of Gregorian proleptic to IFC date conversion.\n");
   printf ("- Input --   Gregorian  Date   --- IFC Date --\n");
   printf ("Julian Day   Year  Month Day   Year  Month Day\n");
   printf ("----------   ----- ----- ---   ----- ----- ---\n\n");
   
   for (jdl = 2449719L; jdl < 2450450L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_gregorian_proleptic (jd);
       date2 = gregorian_proleptic_to_ifc_date (&date);
       printf ("%10.1lf   %5d %5d %3d   %5d %5d %3d\n", 
               jd, date.year, date.month, date.day, 
               date2.year, date2.month, date2.day);
       }
       
   printf ("\n2. Test of IFC date to Gregorian proleptic conversion.\n");
   printf ("--- IFC Date --   Gregorian Date    - Output -\n");
   printf ("Year  Month Day   Year  Month Day   Julian Day\n");
   printf ("----- ----- ---   ----- ----- ---   ----------\n\n");
   
   for (year = 1995; year < 1997; year++)
       {
       for (month = 1; month < 14; month++)
           {
           end = ifc_days_in_month_conv (year, month) + 1;
           
           for (days = 1; days < end; days++)
               {
               date.year = year;
               date.month = month;
               date.day = days;
               date2 = ifc_date_to_gregorian_proleptic (&date);
               jd = gregorian_proleptic_to_JD0 (&date2);
               printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n",
                       date.year, date.month, date.day,
                       date2.year, date2.month, date2.day, jd);
               }
           }
       }

   printf ("\n3. Test of JD / IFC date conversion.\n");
   printf ("- Input --   --- IFC Date --   - Output -\n");
   printf ("Julian Day   Year  Month Day   Julian Day   Difference\n");
   printf ("----------   ----- ----- ---   ----------   ----------\n\n");

   for (jdl = 2449719L; jdl < 2450450L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_ifc_date (jd);
       jd2 = ifc_date_to_JD0 (&date);
       printf ("%10.1lf   %5d %5d %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n4. Test of days in IFC month - true.\n");
   printf ("Month   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = ifc_days_in_month_true (month);
       printf ("%5d   %2d\n", month, days);
       }
       
   printf ("\n5. Test of days in IFC month - convention.\n");
   printf ("Year   Month   Days in month\n");
   printf ("----   -----   -------------\n\n");
    
   year = 1995;  
     
   for (month = -2; month < 15; month++)
       {
       days = ifc_days_in_month_conv (year, month);
       printf ("%4d   %5d   %2d\n", year, month, days);
       }    
           
   printf ("\n");
   
   year = 1996;  
     
   for (month = -2; month < 15; month++)
       {
       days = ifc_days_in_month_conv (year, month);
       printf ("%4d   %5d   %2d\n", year, month, days);
       }        
           
   printf ("\n6. Test of IFC date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   print_util_1 (1582, 12, 31);
   print_util_1 (1583, 1, 1);
   
   year = 1995;
   
   for (month = 1; month < 14; month++)
       {
       print_util_1 (year, month, 1);
       days = ifc_days_in_month_conv (year, month);
       print_util_1 (year, month, days);
       print_util_1 (year, month, (days + 1));
       }
       
   year = 1996;
   
   for (month = 1; month < 14; month++)
       {
       print_util_1 (year, month, 1);
       days = ifc_days_in_month_conv (year, month);
       print_util_1 (year, month, days);
       print_util_1 (year, month, (days + 1));
       }

   printf ("\n7. Test of IFC month names and abbreviations.\n");
   printf ("Index   Month Name   Abv\n");
   printf ("-----   ----------   ---\n\n");
     
   for (month = -2; month < 15; month++)
       printf ("%5d   %10s   %3s\n", month, ifc_month_name (month), 
               ifc_month_abbreviation (month));
   
   printf ("\n8. Test of day numbers and day of week.\n");
   printf ("IFC Date         Day    DOW\n");
   printf ("Year Month Day    #    Index   Day of Week\n");
   printf ("---- ----- ---   ---   -----   -----------\n\n");

   for (date.year = 1995; date.year < 1997; date.year++)
       {
       for (date.month = 1; date.month < 14; date.month++)
           {
           end = ifc_days_in_month_conv (date.year, date.month) + 1;
           
           for (date.day = 1; date.day < end; date.day++)
               {
               n = ifc_date_to_day_number (&date);
               x = day_number_to_ifc_DOW_index (date.year, n);
               printf ("%4d %5d %3d   %3d   %5d   %11s\n",
                       date.year, date.month, date.day, n, x, 
                       day_of_week_name (x));
               }
           }
       }   
   
   printf ("\nEnd of International Fixed Calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_ifc (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}
