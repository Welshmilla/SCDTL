/* dtlt_021.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Initial tests of the Indian civil calendar date conversions in Chapter 
   12, pages 605-606, of the 'Explanatory Supplement to the Astronomical 
   Almanac.'

   These algorithms are claimed to be valid for y >= 1, and jd >= JD0, 
   where 'y' is the year of the Saka Era, and JD0 is 1749995, which
   corresponds to 'A.D. 79 March 24'.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "india_2.h"

void main (void)
{
   int i;
   double jd;
   struct DATE_INFO date_1, date_2;
   
   printf ("Test of Indian calendar conversion functions.\n");
   printf ("Test of conversion of Indian dates to JD numbers.  \n\n");
   printf ("Date (Saka Era)      Equivalent   - Date (Western) -\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n");
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 1;
   date_1.month = 1;
   
   for (date_1.day = 1; date_1.day < 11; date_1.day++)
       {
       jd = indian_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d     %02d     %02d   %10.1lf   %4d     %02d     %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day);
       }
       
   printf ("\nTest of conversion of Western dates to Indian.\n");
   printf ("1. Test start of calendar reform.\n\n");
   printf ("- Date (Western) -   Equivalent   Date (Saka Era)\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n");
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 1957;
   date_1.month = 3;
   
   for (date_1.day = 22; date_1.day < 32; date_1.day++)
       {
       jd = date_to_JD0 (&date_1);
       date_2 = JD0_to_indian_date (jd);
       printf ("%4d     %02d     %02d   %10.1lf   %4d     %02d     %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day);
       }
       
   printf ("\n2. Test Julian-Gregorian boundary.\n\n");
   printf ("- Date (Western) -   Equivalent   Date (Saka Era)\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n");
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 1582;
   date_1.month = 10;
   
   for (date_1.day = 1; date_1.day < 21; date_1.day++)
       {
       jd = date_to_JD0 (&date_1);
       date_2 = JD0_to_indian_date (jd);
       printf ("%4d     %02d     %02d   %10.1lf   %4d     %02d     %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day);
       }    
       
   printf ("\nTest of Indian month name.\n");
   printf ("Month index   Indian name month\n");
   printf ("-----------   ------------------\n\n");
   
   for (i = -2; i < 15; i++)
       printf ("     %2d        %15s\n", i, indian_month_name (i));
       
   printf ("\nTest of Indian days in month.\n");
   printf ("Month index   Indian  name month   Days in month\n");
   printf ("-----------   ------------------   -------------\n\n");
   
   for (i = -2; i < 15; i++)
       printf ("     %2d        %15s          %2d\n", 
               i, indian_month_name (i), indian_days_in_month (i));
               
   printf ("\nTest of Indian leap year.\n");
   printf ("Year   Leap Year   Year + 78\n");
   printf ("----   ---------   ---------\n\n");
   
   for (i = 17; i < 27; i++)
       {
       if (indian_leap_year (i))
          printf ("%4d      Yes      %4d\n", i, (i + 78));
       else
          printf ("%4d      No       %4d\n", i, (i + 78));
       }

   printf ("\n");
   
   for (i = 317; i < 327; i++)
       {
       if (indian_leap_year (i))
          printf ("%4d      Yes      %4d\n", i, (i + 78));
       else
          printf ("%4d      No       %4d\n", i, (i + 78));
       }

   printf ("\n");

   printf ("\nTest of beginning dates of Indian months for modern dates.\n");
   printf ("-- Indian  Date --   Correspond   Equivalent Western\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n"); 
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 1916;
   date_1.day = 1;
   
   for (date_1.month = 1; date_1.month < 13; date_1.month++)
       {
       jd = indian_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d    %02d      %02d   %10.1lf   %4d    %02d      %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day
              );
       }
       
   date_1.year = 1917;
   date_1.day = 1;
   
   for (date_1.month = 1; date_1.month < 13; date_1.month++)
       {
       jd = indian_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d    %02d      %02d   %10.1lf   %4d    %02d      %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day
              );
       }
       
   date_1.year = 1918;
   date_1.day = 1;
   
   for (date_1.month = 1; date_1.month < 13; date_1.month++)
       {
       jd = indian_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d    %02d      %02d   %10.1lf   %4d    %02d      %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day
              );
       }    
   
   printf ("\nTests of validation of Indian dates - a leap year.\n");
   printf ("1. Test of month and day for 1918 - a leap year.\n");
   printf ("-- Indian  date --\n");
   printf ("Year   Month   Day   Valid\n");
   printf ("----   -----   ---   -----\n\n");
 
   date_1.year = 1918;
   
   for (date_1.month = 0; date_1.month < 14; date_1.month++)
       {
       date_1.day = 0;
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_indian (&date_1));
       date_1.day = 1;
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_indian (&date_1));
       date_1.day = 30;
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_indian (&date_1));
       date_1.day = 31;
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_indian (&date_1));
       date_1.day = 32;
       printf ("%4d    %2d      %2d     %d\n\n", date_1.year, date_1.month,
               date_1.day, valid_date_indian (&date_1));        
       }

   printf ("\n2. Test of validity of year for valid month and day.\n");
   printf ("-- Indian  date --\n");
   printf ("Year   Month   Day   Valid\n");
   printf ("----   -----   ---   -----\n\n");

   date_1.month = 1;
   date_1.day = 1; 
   
   for (date_1.year = -2; date_1.year < 4; date_1.year++)
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_indian (&date_1));

   printf ("\nEnd of tests for Indian civil calendar.\n");
              
   return;   
}
