/* dtlt_084.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of a Syrian calendar.

   Frank Parise describes a 'Syro-Macedonian (Syrian)' calendar, with the
   epoch of 09 OCT -312. Hatcher describes a 'Syrian' calendar, with
   the epoch of 01 OCT -311.
   
   The Parise calendar consists of 365 days, with an extra day every 4 
   years. There are 12 months of 30 days, and an epagomenal period of 5 
   days at the end of the year (6 days in leap years). Parise describes
   this calendar as one established by Seleucus Necator, a general under 
   Alexander the Great, based on an earlier one, used in Syria for several 
   centuries prior to his conquest. The Syrians accepted this calendar, 
   according to Parise, but changed the date of the new year to 9 October,
   in the Julian dating.
   
   Thus, the Parise calendar consists of 12 months of 30 days, and an
   epagomenal period of 5 or 6 days at the end of the year. Leap years
   are those which return 1, modulo 4 (1, 5, 9, etc.).
   
   Hatcher, however, describes the 'Syrian' calendar as being a type of 
   'Julian' calendar, with the Julian pattern of months. The new year
   starts on 1 October, and the intercalated day falls at the end of the
   fifth month. Leap years are those which return 3, modulo 4 (3, 7, etc.).
   
   The Hatcher calendar consists of 12 months in the Julian pattern, of
   5 months of {31, 30, 31, 30, 31} days, with no epagomenal period. The 
   months have the following lengths:
   
   Month   Days in month
   -----   -------------
   6           31 <-+
   7           30   |
   8           31   |
   9           30   |
   10          31 <-+
   11          31 <-+
   12          30   |
   1           31   |
   2           30   |
   3           31 <-+
   4           31
   5           28 (29 in leap years)
   
   The two systems, therefore, disagree on the details of the month 
   structure and leap year, but agree on number of days per year and 
   almost agree on the epoch. Here, we elect to use the Hatcher system.
   
   In his 'Vestiges of the Past', al-Biruni states, "The Christians in 
   Syria, 'Irak, and Khurasan have combined Greek and Jewish months. For
   they use the months of the Greeks, but have adopted the 1st of the 
   Greek October as the beginning of their year, that it might be nearer 
   to the Jewish new-year, because Tishri of the Jews always precedes that
   date a little. And they call their months by Syrian names, some of which
   agree with the Jewish names, whilst others differ."
   
   In his table of Syrian month names, al-Biruni gives the following:
   
      Name              Days          Name              Days       
      -------------     ----          -------------     ----
   I. Tishrin kedim      31       VI. Nisan              30 
      Tishrin hrai       30           Iyar               31 
      Kanun kedim        31           Haziran            30 
      Kanun hrai         31           Tammuz             31 
      Shebat             28           Abh                31 
      Adhar              31           Ilul               30 

   Following the table, al-Biruni adds, "In the month Shebat, they 
   intercalate one day every four years, so that it then has 29 days."
      
   This information confirms the Hatcher information in detail. The
   Hatcher paper cites the al-Biruni work. The above quotes are from
   pages 69-70 in the Sachau translation, under the title 'The Chronology
   of Ancient Nations', William H. Allen and Co., London, 1879.   
      
   Historical information is from "The Book of Calendars", Frank Parise. 
   Calendar structure information is based on the generalized equations
   in D.A. Hatcher, Quarterly Journal of the Royal Astronomical Society, 
   volume 26, number 2, 1985, pages 151-155. The Hatcher equations 
   themselves produce erroneous results for this calendar, but have been
   modified.
   
   Dates are in the Era of Alexander.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "syria_2.h" 

void print_util_1 (int y, int m, int d);
void print_util_2 (struct DATE_INFO *date);

void main (void)
{
   int month, days, year;
   double jd, jd2;
   long jdl, start, end;
   struct DATE_INFO date, date2;

   printf ("Test of Syrian calendar functions.\n");
   printf ("\n1. Test of Julian Day number / Syrian date conversion.\n");
   printf ("- Input --   -- Syrian  Date ---   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");

   start = SYRIAN_EPOCH_H - 5L;
   end = SYRIAN_EPOCH_H + 1461L + 6L;
   
   for (jdl = start;jdl < end; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_syrian_date (jd);
       jd2 = syrian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Syrian month.\n");
   printf ("Year   Month   Days in month\n");
   printf ("----   -----   -------------\n\n");
     
   year = 1;  
     
   for (month = -2; month < 15; month++)
       {
       days = syrian_days_in_month (year, month);
       printf ("%4d   %5d   %2d\n", year, month, days);
       }

   printf ("\n");
   
   year = 3;
     
   for (month = -2; month < 15; month++)
       {
       days = syrian_days_in_month (year, month);
       printf ("%4d   %5d   %2d\n", year, month, days);
       }    
       
   printf ("\n3. Test of Syrian date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);

   for (year = 1; year < 6; year += 2)
       {   
       for (month = 1; month < 13; month++)
           {
           print_util_1 (year, month, 1);
           days = syrian_days_in_month (year, month);
           print_util_1 (year, month, days);
           print_util_1 (year, month, (days + 1));
           }
       }
   
   printf ("\n4. Test of New Year date correspondence, Parise.\n");
   printf ("--Syrian Date--            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 37; date.year++)
       {
       jd = syrian_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }

   printf ("\n5. Test of month names.\n");
   printf ("Month     Month Name \n");
   printf ("-----   -------------\n\n");
   
   for (month = 0; month < 15; month++)
       printf ("%5d   %13s\n", month, syrian_month_name (month));

   printf ("\n6. Test of leap years.\n");
   printf ("Year   Leap Year\n");
   printf ("----   ---------\n\n");
   
   for (year = 1; year < 37; year++)
       {
       if (syrian_leap_year (year))
          printf ("%4d   Yes\n", year);
       else
          printf ("%4d   No\n", year);
       }

   printf ("\n7. Test of equivalent dates for leap year.\n");
   printf ("--Syrian Date--            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
     
   for (date.year = 1; date.year < 9; date.year++)
       {
       date.month = 5;
       
       date.day = 27;
       print_util_2 (&date);
       
       date.day = 28;
       print_util_2 (&date);

       if (syrian_leap_year (date.year))
          {
          date.day = 29;
          print_util_2 (&date);
          }
               
       date.month = 6;
       
       date.day = 1;
       print_util_2 (&date);
               
       date.day = 2;
       print_util_2 (&date);
               
       printf ("\n");
       }
       
   printf ("\n8. Test of year end transitions.\n");
   printf ("--Syrian Date--            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
     
   for (date.year = 1; date.year < 17; date.year++)
       {
       date.month = 12;
       
       date.day = 29;
       print_util_2 (&date);
       
       date.day = 30;
       print_util_2 (&date);

       date2.year = date.year + 1;        
       date2.month = 1;
       
       date2.day = 1;
       print_util_2 (&date2);
               
       date2.day = 2;
       print_util_2 (&date2);
               
       printf ("\n");
       }    
       
   printf ("\nEnd of Syrian calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_syrian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No \n", y, m, d);   
   
   return;
}

void print_util_2 (struct DATE_INFO *date)
{
   double jd;
   struct DATE_INFO date2;
   
   jd = syrian_date_to_JD0 (date);
   date2 = JD0_to_date (jd);
   printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
           date->year, date->month, date->day, jd, 
           date2.year, date2.month, date2.day);
           
   return;        
}
