/* dtlt_141.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of the days of observance functions for the Islamic calendar.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "islam_2.h"
#include "islam_3.h"

void print_util_1 (void);
void print_util_2 (int year);

void main (void)
{
   int year;
   
   printf ("Test of Islamic calendar day of observance functions.\n");
   printf ("Test of days of observance for years A.H. 1411 - 1421.\n");
   
   for (year = 1411; year < 1422; year++)
       { 
       print_util_1 ();
       print_util_2 (year);
       }
       
   return;
}

void print_util_1 (void)
{
   printf ("\n");
   printf ("                       ----- Islamic Date -----");
   printf ("   -- Western Date ---\n");
   printf ("--- Name of Day ----   Year       Month     Day");
   printf ("   Year    Month   Day\n");
   printf ("--------------------   ---- --------------- ---");
   printf ("   ---- ---------- ---\n\n");
     
   return;
}

void print_util_2 (int year)
{
   char *tab [8] = {"Islamic New Year", "Birth of Prophet", 
                    "Night of Ascent", "Night of Ordination",
                    "First Day of Fasting", "Night of Power",
                    "End of Fast", "Pilgrimage"};
   double jd;
   struct DATE_INFO idate, wdate;

   idate = islamic_new_year (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [0], 
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);
           
   idate = birth_of_prophet (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [1],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);
           
   idate = night_of_ascent (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [2],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);        

   idate = night_of_ordination (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [3],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);

   idate = first_fast (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [4],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);
           
   idate = night_of_power (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [5],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);        

   idate = end_of_fast (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [6],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);
           
   idate = pilgrimage (year);
   jd = islamic_date_to_JD0 (&idate);
   wdate = JD0_to_date (jd);
   printf ("%20s   %4d %15s %3d   %4d %10s %3d\n", tab [7],
           idate.year, islamic_month_name (idate.month), idate.day,
           wdate.year, month_name (wdate.month), wdate.day);        
   
   return;
}
