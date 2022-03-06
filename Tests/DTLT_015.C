/* dtlt_015.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Initial tests of the Islamic tabular calendar date conversions in Chapter 
   12, pages 604-605, of the 'Explanatory Supplement to the Astronomical 
   Almanac.'

   These algorithms are claimed to be valid for y >= 1, and jd >= JD0, 
   where y is the year of the Hijra era, and JD0 is the Julian Day number 
   of the Hijra epoch.
   
   Two different initial epochs may be used:
   
   1. The astronomical epoch sets A.H. 1 Muharram 1 equivalent to the 
      date 'A.D. 622 July 15', so JD0 = 1948439.
      
   2. The civil epoch sets A.H. 1 Muharram 1 equivalent to the date 
      'A.D. 622 July 16', so JD0 = 1948440.

   The header file, "islam_1.h" defines constants for these epochs.
   The constants are used with the routine 'epoch_start ()', in this
   series to define the epoch used for a particular application.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "islam_2.h"

void main (void)
{
   int i;
   double jd;
   struct DATE_INFO date_1, date_2;
   
   printf ("Test of Islamic calendar conversion functions.\n");
   printf ("Test of conversion of Islamic dates to JD numbers.  \n\n");
   printf ("Date (Anno Hegirae)  Equivalent   - Date (Western) -\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n");
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 1;
   date_1.month = 1;
   
   for (date_1.day = 1; date_1.day < 31; date_1.day++)
       {
       jd = islamic_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d     %02d     %02d   %10.1lf   %4d     %02d     %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day);
       }
       
   printf ("\nTest of conversion of Western dates to Islamic.\n\n");
   printf ("- Date (Western) -   Equivalent   Date (Anno Hegirae)\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n");
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 622;
   date_1.month = 7;
   
   for (date_1.day = 16; date_1.day < 32; date_1.day++)
       {
       jd = date_to_JD0 (&date_1);
       date_2 = JD0_to_islamic_date (jd);
       printf ("%4d     %02d     %02d   %10.1lf   %4d     %02d     %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day);
       }
       
   date_1.month = 8;
   
   for (date_1.day = 1; date_1.day < 16; date_1.day++)
       {
       jd = date_to_JD0 (&date_1);
       date_2 = JD0_to_islamic_date (jd);
       printf ("%4d     %02d     %02d   %10.1lf   %4d     %02d     %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day);
       }    

   printf ("\nTest of Islamic month name.\n");
   printf ("Month index   Islamic name month\n");
   printf ("-----------   ------------------\n\n");
   
   for (i = -2; i < 15; i++)
       printf ("     %2d        %15s\n", i, islamic_month_name (i));
       
   printf ("\nTest of Islamic days in month.\n");
   printf ("Month index   Islamic name month   Days in month\n");
   printf ("-----------   ------------------   -------------\n\n");
   
   for (i = -2; i < 15; i++)
       printf ("     %2d        %15s          %2d\n", 
               i, islamic_month_name (i), islamic_days_in_month (i));
               
   printf ("\nTest of Islamic leap year.\n");
   printf ("Year   Leap Year   Mod-30\n");
   printf ("----   ---------   ------\n\n");
   
   for (i = 1; i < 62; i++)
       {
       if (islamic_leap_year (i))
          printf ("%4d      Yes        %2d\n", i, (i % 30));
       else
          printf ("%4d      No         %2d\n", i, (i % 30));
       }

   printf ("\nTest of beginning dates of Islamic months for modern dates.\n");
   printf ("-- Islamic Date --   Correspond   Equivalent Western\n");
   printf ("Year   Month   Day   Julian Day   Year   Month   Day\n"); 
   printf ("----   -----   ---   ----------   ----   -----   ---\n\n");
   
   date_1.year = 1413;
   date_1.day = 1;
   
   for (date_1.month = 1; date_1.month < 13; date_1.month++)
       {
       jd = islamic_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d    %02d      %02d   %10.1lf   %4d    %02d      %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day
              );
       }
       
   date_1.year = 1414;
   date_1.day = 1;
   
   for (date_1.month = 1; date_1.month < 13; date_1.month++)
       {
       jd = islamic_date_to_JD0 (&date_1);
       date_2 = JD0_to_date (jd);
       printf ("%4d    %02d      %02d   %10.1lf   %4d    %02d      %02d\n",
               date_1.year, date_1.month, date_1.day, jd, 
               date_2.year, date_2.month, date_2.day
              );
       }    
   
   printf ("\nTests of validation of Islamic dates.\n");
   printf ("-- Islamic date --\n");
   printf ("Year   Month   Day   Valid\n");
   printf ("----   -----   ---   -----\n\n");
 
   date_1.year = 1;
   
   for (date_1.month = 0; date_1.month < 14; date_1.month++)
       {
       date_1.day = 0;
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_islamic (&date_1));
       date_1.day = 1;
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_islamic (&date_1));        
       date_1.day = 30 - ((date_1.month - 1) % 2);
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_islamic (&date_1));
       date_1.day = 31 - ((date_1.month - 1) % 2);
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_islamic (&date_1));
       }

   printf ("\n");       
   date_1.month = 12;
   date_1.day = 30;
   
   for (date_1.year = 0; date_1.year < 33; date_1.year++)
       printf ("%4d    %2d      %2d     %d\n", date_1.year, date_1.month,
               date_1.day, valid_date_islamic (&date_1));
           
   return;   
}
