/* dtlt_078.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of French Revolutionary calendar (FRC).

   Sources used for this calendar are:
   
   Parisot, J.P.; "Additif to the Paper of D. A. Hatcher: 'Generalized 
   Equations for Julian Day Numbers and Calendar Dates' "; Quarterly
   Journal of the Royal Astronomical Society, v27, n3, pp 506-7.
   
   Parise, Frank (editor), "The Book of Calendars", Facts on File, Inc.,
   1982, New York, NY, ISBN 0-98196-467-8, p 376.
   
   "The French Revolutionary Calendar", New York Zoetrope, Inc., 1982,
   New York, NY, ISBN 0-918432-43-X.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "frc_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days, decade, day;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of French Revolutionary calendar functions.\n");
   printf ("\n1. Test of JD# / FRC date conversion.\n");
   printf ("- Input --   --    FRC   Date --   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 2375839L; jdl < 2376208L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_frc_date (jd);
       jd2 = frc_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of FRC / JD# date conversion.\n");
   printf ("-- FRC Date --                Gregorian Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
     
   date.year = 1;
     
   for (date.month = 1; date.month < 13; date.month++)
       {
       for (date.day = 1; date.day < 31; date.day++)
           {
           jd = frc_date_to_JD0 (&date);
           date2 = JD0_to_date (jd);
           printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
                   date.year, date.month, date.day, 
                   jd, date2.year, date2.month, date2.day);
           }    
       }
       
   date.month = 13;    
       
   for (date.day = 1; date.day < 6; date.day++)
       {
       jd = frc_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
                   date.year, date.month, date.day, 
                   jd, date2.year, date2.month, date2.day);
       }    

   printf ("\n3.Test for FRC leap year.\n");
   printf ("-- FRC Date --                Gregorian Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
   
   date.year = 7;
   date.month = 13;

   for (date.day = 1; date.day < 7; date.day++)
       {
       jd = frc_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
                   date.year, date.month, date.day, 
                   jd, date2.year, date2.month, date2.day);
       }   

   printf ("\n4.Test for FRC end date.\n");
   printf ("-- FRC Date --                Gregorian Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");

   date.year = 14;
   date.month = 4;

   for (date.day = 1; date.day < 31; date.day++)
       {
       jd = frc_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
               date.year, date.month, date.day, 
               jd, date2.year, date2.month, date2.day);
       }
       
   printf ("\n5. Test of days in French Revolutionary month.\n");
   printf ("Common year, 1\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 20; month++)
       {
       days = frc_days_in_month (month, 1);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\nLeap year, 7\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 16; month++)
       {
       days = frc_days_in_month (month, 7);
       printf ("%5d         %2d\n", month, days);
       }    
       
   printf ("\n6. Test of French Revolutionary month names.\n");
   printf ("Index   Month name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 16; month++)
       printf ("%5d   %10s\n", month, frc_month_name (month));
       
   printf ("\n7. Test of date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   print_util_1 (0, 1, 1);
   print_util_1 (1, 1, 1);
   print_util_1 (1, 12, 30);
   print_util_1 (1, 13, 5);
   print_util_1 (1, 13, 6);
   print_util_1 (3, 12, 30);
   print_util_1 (3, 13, 6);
   print_util_1 (7, 13, 6);
   print_util_1 (11, 13, 6);
   print_util_1 (14, 1, 1);
   print_util_1 (14, 4, 1);
   print_util_1 (14, 4, 10);
   print_util_1 (14, 4, 11);
   print_util_1 (14, 4, 12);
   print_util_1 (14, 12, 30);
   print_util_1 (14, 13, 5);

   printf ("\n8. Test for FRC start of year.\n");
   printf ("-- FRC Date --                Gregorian Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
   
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 15; date.year++)
       {
       jd = frc_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %10.1lf  %4d %5d %3d\n",
               date.year, date.month, date.day, jd,
               date2.year, date2.month, date2.day);
       }
       
   printf ("\n9. Test for Gregorian start of year.\n");
   printf ("Gregorian Date                -- FRC Date --\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
   
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1792; date.year < 1807; date.year++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_frc_date (jd);
       printf ("%4d %5d %3d   %10.1lf  %4d %5d %3d\n",
               date.year, date.month, date.day, jd,
               date2.year, date2.month, date2.day);
       }    

   printf ("\n10. Test of epagomenal day names.\n");
   printf ("Index   -----  Day Name ----\n");
   printf ("-----   --------------------\n\n");   
   for (days = 0; days < 8; days++)
       printf ("%5d   %20s\n", days, frc_epagomenal_day_name (days));

/* 
   Different authorities give different dates for the start of the
   use of the FRC. The New York Zoetrope source states 05 OCT 1793. 
   Parisot gives 06 OCT 1793 as the equivalent of '15 Vendemiaire An II'.
   Parise gives 24 NOV 1793, with a later text stating that 'the first
   day of the Revolutionary calendar would be written Decade I, Sexidi
   of Frimaire, Year One of the Revolution'. The Parisot equivalence
   is the correct one.
*/   

   printf ("\n11. Test for FRC start date.\n");
   printf ("Gregorian Date                -- FRC Date --\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");

   date.year = 1793;
   date.month = 10;
   date.day = 5;

   jd = date_to_JD0 (&date);
   date2 = JD0_to_frc_date (jd);
   printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
           date.year, date.month, date.day, 
           jd, date2.year, date2.month, date2.day);
           
   date.day = 6;

   jd = date_to_JD0 (&date);
   date2 = JD0_to_frc_date (jd);
   printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
           date.year, date.month, date.day, 
           jd, date2.year, date2.month, date2.day);
      
   date.month = 11;
   date.day = 24;

   jd = date_to_JD0 (&date);
   date2 = JD0_to_frc_date (jd);
   printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
           date.year, date.month, date.day, 
           jd, date2.year, date2.month, date2.day);      

   printf ("\n12. Test of Decade day names.\n");
   printf ("Index   -----  Day Name ----\n");
   printf ("-----   --------------------\n\n");   
   for (days = 0; days < 11; days++)
       printf ("%5d   %20s\n", days, frc_decade_day_name (days));
       
   printf ("\n13. Test of day to Decade and day of Decade.\n");
   printf ("Day   Decade   Day\n");
   printf ("---   ------   ---\n\n");   
   for (days = 1; days < 31; days++)
       printf ("%3d   %6d   %3d\n", days, frc_day_to_decade_number (days),
               frc_day_to_decade_day (days));    

   printf ("\n14. Test of Decade and day to day of month.\n");
   printf ("Decade   Day   Day\n");
   printf ("------   ---   ---\n\n");
   
   for (decade = 0; decade < 5; decade++)
       {
       for (day = 0; day < 12; day++)
           {
           days = frc_decade_and_day_to_day (decade, day);
           printf ("%6d   %3d   %3d\n", decade, day, days);
           }
       }
      
   printf ("\nEnd of French Revolutionary calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_frc (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}
