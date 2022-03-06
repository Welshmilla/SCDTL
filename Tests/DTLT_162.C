/* dtlt_162.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the Alexandrian calendar.

   The Alexandrian calendar is basically a modification of the Egyptian 
   calendar, in which a sixth epagomenal day is added every four years, 
   beginning with the third year of the era. The general structure,
   then, is one consisting of 12 uniform months of 30 days, and an epagomenal 
   period of 5 days (6 days in leap years) added at the end of the year. 
   The Alexandrian calendar is historically the first of the group of 
   'Alexandrian' calendars, which includes also the Ethiopic and Coptic 
   calendars.

   The Alexandrian calendar was introduced by the Greeks in the 3rd century
   B.C., in areas conquered by Alexander the Great, including Egypt and
   large parts of the eastern Mediterranean basis area and the Near East.
   
   Frank Parise ('The Book of Calendars') gives the Era of Alexander (p. 126) 
   as 29 August 5502 B.C. (-5501), while Hatcher gives the epoch as JD# 
   -284654, or -5492 AUG 29, a difference of 9 years, and refers to the 
   'Mundane Era'. The Hatcher value is used here. The Hatcher equations 
   are not used, since they do not return correct values, and the repairs
   required to make them do so are more extensive than the code needed
   to perform the computations correctly.

   The Macedonian calendar began in the fall, and this New Year point was
   used in Syria and other areas. In Babylonia, the year began in the spring,
   and the correlation of months to the year began accordingly (i.e.,
   Artemisios was correlated to Nisanu, a spring month, and the year began
   with Artemisios as the first month.).
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "alexan_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int year, month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Alexandrian calendar functions.\n");
   printf ("\n1. Test of JD / Alexandrian date conversion.\n");
   printf ("- Input --   - Alexandrian Date-   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = -284660L; jdl < -283189L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_alexandrian_date (jd);
       jd2 = alexandrian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Alexandrian month.\n");
   printf ("Year   Month   Days in month\n");
   printf ("----   -----   -------------\n\n");
     
   for (year = 1; year < 6; year++)
       {
       for (month = -2; month < 15; month++)
           {
           days = alexandrian_days_in_month (year, month);
           printf ("%4d   %5d   %2d\n", year, month, days);
           }
           
       printf ("\n");    
       }
       
   printf ("\n3. Test of Alexandrian date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   
   for (year = 1; year < 6; year++)
       {
       for (month = 1; month < 14; month++)
           {
           print_util_1 (year, month, 1);
           days = alexandrian_days_in_month (year, month);
           print_util_1 (year, month, days);
           print_util_1 (year, month, (days + 1));
           }
       }

   printf ("\n4. Test of epoch date correspondence.\n");
   printf ("- Julian Date -            Alexandrian Dat\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = -5492;
   date.month = 8;
     
   for (date.day = 25; date.day < 32; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_alexandrian_date (jd);
       jd2 = alexandrian_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   Parise does not publish a table for this calendar. The following test
   checks to see if the epoch month and day drift away from 29 AUG after
   a quad. Since the Alexandrian leap year occurs in the third year of the
   quad, and the Julian leap year occurs in the fourth year, the start of
   each fourth Alexandrian year corresponds to 30 AUG, being shifted forward
   by the intercalary day, relative to the Julian calendar. By the following
   year, the Julian calendar has inserted its leap day, and the two calendars
   are again synchronized at 29 AUG.
*/
   
   printf ("\n5. Test of New Year date correspondence.\n");
   printf ("Alexandrian Dat            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 25; date.year++)
       {
       jd = alexandrian_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }

   printf ("\n6. Test of Alexandrian month names.\n");
   printf ("Index   Month Name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 15; month++)
       printf ("%5d   %10s\n", month, alexandrian_month_name (month));
   
   printf ("\nEnd of Alexandrian calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_alexandrian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}
