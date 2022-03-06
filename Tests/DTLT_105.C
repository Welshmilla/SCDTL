/* dtlt_105.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'Nth_full_weekend ()' function.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void main (void)
{
   double jd;
   int y, year, n, month, index;
   int year_array_1 [14] = {1989, 1990, 1991, 1986, 1987, 1993, 1994,
                            1984, 1968, 1980, 1992, 1976, 1988, 1972};
   int year_array_2 [14] = {702, 703, 709, 710, 705, 706, 707,
                            708, 720, 704, 716, 728, 712, 724};
   struct DATE_INFO date;

   printf ("Test of Nth full weekend routine.\n\n");
   printf ("1. Test of invalid N for selected dates.\n");
   printf ("                          -Starting date of-\n");
   printf ("                   Year   -Nth full weekend-\n");
   printf ("N   Month   Year   Type   Year   Month   Day   Day of Week\n");
   printf ("-   -----   ----   ----   ----   -----   ---   -----------\n\n");
   
   n = 0;

   for (y = 0; y < 12; y++)
       {
       month = y + 1;
       year = year_array_1 [y];
       date = Nth_full_weekend (n, month, year);
       jd = date_to_JD0 (&date);
       index = day_of_week_index_JD0 (jd);
       printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
               n, month, year, month, date.year, date.month, date.day,
               day_of_week_name (index));
       }      

   n = 6;

   for (y = 0; y < 12; y++)
       {
       month = y + 1;
       year = year_array_1 [y];
       date = Nth_full_weekend (n, month, year);
       jd = date_to_JD0 (&date);
       index = day_of_week_index_JD0 (jd);
       printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
               n, month, year, month, date.year, date.month, date.day,
               day_of_week_name (index));
       }

   n = 4;
   month = 2;
   y = 4;
   year = year_array_1 [y];
   date = Nth_full_weekend (n, month, year);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
           n, month, year, (y + 1), date.year, date.month, date.day,
           day_of_week_name (index));

   n = 5;
   month = 8;
   y = 5;
   year = year_array_1 [y];
   date = Nth_full_weekend (n, month, year);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
           n, month, year, (y + 1), date.year, date.month, date.day,
           day_of_week_name (index));

   n = 5;
   month = 5;
   y = 12;
   year = year_array_1 [y];
   date = Nth_full_weekend (n, month, year);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
           n, month, year, (y + 1), date.year, date.month, date.day,
           day_of_week_name (index));

   printf ("\n2. Test of invalid months.\n");
   printf ("                          -Starting date of-\n");
   printf ("                   Year   -Nth full weekend-\n");
   printf ("N   Month   Year   Type   Year   Month   Day   Day of Week\n");
   printf ("-   -----   ----   ----   ----   -----   ---   -----------\n\n");

   n = 1;
   month = 0;
   y = 0;
   year = year_array_1 [y];
   date = Nth_full_weekend (n, month, year);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
           n, month, year, (y + 1), date.year, date.month, date.day,
           day_of_week_name (index));
           
   n = 1;
   month = 13;
   y = 0;
   year = year_array_1 [y];
   date = Nth_full_weekend (n, month, year);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   printf ("%1d   %5d   %4d   %4d   %4d   %5d   %3d   %11s\n", 
           n, month, year, (y + 1), date.year, date.month, date.day,
           day_of_week_name (index));        

   printf ("\n3. Test of Nth full weekend routine - Gregorian dates.\n");
   printf ("Test of Saturday for N = 1 thru 5 for selected years.\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array_1 [y];
       printf ("\nYear : %4d    Year type : %d\n", year, (y + 1));
       
       for (month = 1; month < 13; month++)
           {
           printf ("\nMonth : %2d\n\n", month);
           printf ("    -Starting date of-\n");
           printf ("    -Nth full weekend-\n");
           printf ("N   Year   Month   Day   Day of week\n");
           printf ("-   ----   -----   ---   -----------\n\n");

           for (n = 1; n < 6; n++)
               {
               date = Nth_full_weekend (n, month, year);
               jd = date_to_JD0 (&date);
               index = day_of_week_index_JD0 (jd);
               printf ("%1d   %4d   %5d   %3d   %11s\n", 
                       n, date.year, date.month, date.day,
                       day_of_week_name (index));
               }
           }
       }

   printf ("\n4. Test of Nth full weekend routine - Julian dates.\n");
   printf ("Test of Saturday for N = 1 thru 5 for selected years.\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array_2 [y];
       printf ("\nYear : %4d    Year type : %d\n", year, (y + 1));
       
       for (month = 1; month < 13; month++)
           {
           printf ("\nMonth : %2d\n\n", month);
           printf ("    -Starting date of-\n");
           printf ("    -Nth full weekend-\n");
           printf ("N   Year   Month   Day   Day of week\n");
           printf ("-   ----   -----   ---   -----------\n\n");

           for (n = 1; n < 6; n++)
               {
               date = Nth_full_weekend (n, month, year);
               jd = date_to_JD0 (&date);
               index = day_of_week_index_JD0 (jd);
               printf ("%1d   %4d   %5d   %3d   %11s\n", 
                       n, date.year, date.month, date.day,
                       day_of_week_name (index));
               }
           }
       }


   printf ("\nEnd of Nth full weekend routine test.\n");

   return;
}
