/* dtlt_117.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date/time-stamping functions.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_7.h"

void print_util_1 (int y, int m, int d);
void print_util_2 (int h, int m, int s);
void print_util_3 (long stamp);
void print_util_4 (long stamp);
void print_util_5 (int y, int m, int d);
void print_util_6 (int h, int m, int s);
void print_util_7 (int y, int m, int d, char error);

void main (void)
{
   int i;
   
   printf ("Test of date/time stamping routines.\n");
   printf ("1. Test of date stamp routine.\n");
   printf ("----- Date -----       Date\n");
   printf (" Year  Month Day      Stamp\n");
   printf ("------ ----- ---   ----------\n\n");

   print_util_1 (1995, 12, 31);
   print_util_1 (32767, 12, 31);
   print_util_1 (1, 1, 1);
   print_util_1 (0, 1, 1);
   print_util_1 (-1, 1, 1);
   print_util_1 (-1995, 12, 31);
   print_util_1 (-32767, 12, 31);

   printf ("\n2. Test of time stamp routine.\n");
   printf ("--- Time ---   Time\n");
   printf ("Hour Min Sec   Stamp\n");
   printf ("---- --- ---   ------\n\n");

   print_util_2 (0, 0, 0);
   print_util_2 (1, 0, 0);
   print_util_2 (0, 1, 0);
   print_util_2 (0, 0, 1);
   print_util_2 (1, 2, 3);
   print_util_2 (12, 0, 0);
   print_util_2 (12, 59, 59);
   print_util_2 (23, 0, 0);
   print_util_2 (23, 59, 59);

   printf ("\n3. Test of date stamp restoration routine.\n");
   printf ("  Date        ----- Date ----\n");
   printf ("  Stamp       Year  Month Day\n");
   printf ("----------   ------ ----- ---\n\n");

   print_util_3 (19951231L);
   print_util_3 (327671231L);
   print_util_3 (10101L);
   print_util_3 (101L);
   print_util_3 (-10101L);
   print_util_3 (-19951231L);
   print_util_3 (-327671231L);   

   printf ("\n4. Test of time stamp restoration routine.\n");
   printf ("Time     --- Time ---\n");
   printf ("Stamp    Hour Min Sec\n");
   printf ("------   ---- --- ---\n\n");

   print_util_4 (0L);
   print_util_4 (10000L);
   print_util_4 (100L);
   print_util_4 (1L);
   print_util_4 (10203L);
   print_util_4 (120000L);
   print_util_4 (125959L);
   print_util_4 (230000L);
   print_util_4 (235959L);

   printf ("\n5. Test of packed date stamp routines.\n\n");
   printf ("Value of PACK_DATE_YEAR for this system: %d\n\n", 
           PACK_DATE_YEAR);
   printf ("---- Date ----   Packed   Unpacked Date\n");
   printf ("Year Month Day   Stamp    Year Month Day\n");
   printf ("---- ----- ---   ------   ---- ----- ---\n\n");
    
   print_util_5 (PACK_DATE_YEAR - 10, 12, 31);
   print_util_5 (PACK_DATE_YEAR - 1, 12, 31);
   print_util_5 (PACK_DATE_YEAR, 12, 31);
   print_util_5 (PACK_DATE_YEAR + 1, 12, 31);
   print_util_5 (PACK_DATE_YEAR + 5, 12, 31);
   print_util_5 (PACK_DATE_YEAR + 127, 12, 31);
   print_util_5 (PACK_DATE_YEAR + 130, 12, 31);

   printf ("\n");
   
   for (i = -2; i < 18; i++)
       print_util_5 (1995, i, 31);
       
   printf ("\n");
   
   for (i = -2; i < 34; i++)
       print_util_5 (1995, 12, i);    
   
   printf ("\n6. Test of packed time stamp routines.\n");
   printf ("                    Unpacked\n");
   printf ("- Time -   Packed   - Time -\n");
   printf ("Hr Mn Sc   Stamp    Hr Mn Sc\n");
   printf ("-- -- --   ------   -- -- --\n\n");

   print_util_6 (0, 0, 0);
   print_util_6 (0, 0, 1);
   print_util_6 (0, 0, 2);
   print_util_6 (0, 0, 3);
   print_util_6 (0, 1, 0);
   print_util_6 (1, 0, 0);
   print_util_6 (12, 0, 0);
   print_util_6 (12, 59, 59);
   print_util_6 (23, 0, 0);
   print_util_6 (23, 59, 59);
   
   printf ("\n");
   
   print_util_6 (24, 0, 0);
   print_util_6 (31, 0, 0);
   print_util_6 (32, 0, 0);
   print_util_6 (33, 0, 0);
   print_util_6 (-2, 0, 0);
   print_util_6 (0, 65, 0);
   print_util_6 (0, 0, 65);
   print_util_6 (12, -2, 0);
   print_util_6 (12, 0, -2);

   printf ("\n7. Test of day number conversion routines\n");
   printf ("----- Date -----                  -- Converted --\n");
   printf (" Year  Month Day    Year  Day#    Year  Month Day   Error\n");
   printf ("------ ----- ---   ------ ----   ------ ----- ---   -----\n\n");

   print_util_7 (1995,  2, 28, ' ');
   print_util_7 (1995,  2, 29, '*');
   print_util_7 (1995, 12, 31, ' ');
   print_util_7 (1995, 12, 32, '*');
   print_util_7 (1996,  1,  0, '*');
   print_util_7 (1996,  1,  1, ' ');
   print_util_7 (1996,  2, 28, ' ');
   print_util_7 (1996,  2, 29, ' ');
   print_util_7 (1996,  2, 30, '*');
   print_util_7 (1996, 12, 31, ' ');
   print_util_7 (1996, 12, 32, '*');
   print_util_7 (1582,  1,  1, ' ');
   print_util_7 (1582, 10,  3, ' ');
   print_util_7 (1582, 10,  4, ' ');
   print_util_7 (1582, 10,  5, '*');
   print_util_7 (1582, 10, 14, '*');
   print_util_7 (1582, 10, 15, ' ');
   print_util_7 (1582, 12, 31, ' ');
   print_util_7 (  -4,  2, 28, ' ');
   print_util_7 (  -4,  2, 29, ' ');
   print_util_7 (  -4, 12, 31, ' ');
   print_util_7 (  -5,  1,  1, ' ');
   print_util_7 (  -5,  2, 28, ' ');
   print_util_7 (  -5,  2, 29, '*');
   
   printf ("\nEnd of date/time stamping routine test.\n");
   
   return;
}

void print_util_1 (int y, int m, int d)
{
   struct DATE_INFO date;
   long stamp;

   date = make_date (y, m, d);
   stamp = date_to_long (&date);
   printf ("%6d %5d %3d   %10ld\n", 
           date.year, date.month, date.day, stamp);
   
   return;
}

void print_util_2 (int h, int m, int s)
{
   struct TIME_INFO time;
   long stamp;

   time = make_time (h, m, s);
   stamp = time_to_long (&time);
   printf ("%4d %3d %3d   %6ld\n", 
            time.hours, time.minutes, time.seconds, stamp);
   
   return;
}

void print_util_3 (long stamp)
{
   struct DATE_INFO date;

   date = long_to_date (stamp);
   printf ("%10ld   %6d %5d %3d\n", stamp, date.year, date.month, date.day);
   
   return;
}

void print_util_4 (long stamp)
{
   struct TIME_INFO time;

   time = long_to_time (stamp);
   printf ("%6ld   %4d %3d %3d\n", 
           stamp, time.hours, time.minutes, time.seconds);
   
   return;
}

void print_util_5 (int y, int m, int d)
{
   int pack;
   struct DATE_INFO date_1, date_2;

   date_1 = make_date (y, m, d);
   pack = date_to_int (&date_1);
   date_2 = int_to_date (pack);
   printf ("%4d %5d %3d   %6X   %4d %5d %3d\n", 
           date_1.year, date_1.month, date_1.day, pack,
           date_2.year, date_2.month, date_2.day);
   
   return;
}

void print_util_6 (int h, int m, int s)
{
   int pack;
   struct TIME_INFO time_1, time_2;

   time_1 = make_time (h, m, s);
   pack = time_to_int (&time_1);
   time_2 = int_to_time (pack);
   printf ("%2d %2d %2d   %6X   %2d %2d %2d\n", 
           time_1.hours, time_1.minutes, time_1.seconds, pack,
           time_2.hours, time_2.minutes, time_2.seconds);
   
   return;
}

void print_util_7 (int y, int m, int d, char error)
{
   int d1, y1;
   struct DATE_INFO date1, date2;

   date1 = make_date (y, m, d);
   d1 = date_to_day_number (&date1);
   y1 = y;
   date2 = day_number_to_date (y1, d1);
   printf ("%6d %5d %3d   %6d %4d   %6d %5d %3d     %c\n", 
           date1.year, date1.month, date1.day, y1, d1, 
           date2.year, date2.month, date2.day, error);
   
   return;
}
