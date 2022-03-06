/* dtlt_010.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the functions which convert 'complete' Julian Day to and
   from date and time.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   char d_buff [12];
   char t_buff [9];
   int d;
   double jd, jd0, frac;
   struct DATE_INFO date;
   struct TIME_INFO time;
   
   printf ("\nTest of date_and_time_to_JD and JD part functions.\n");
   printf ("\n1. Test of Gregorian-Julian calendar interface.\n\n");
   printf ("-- Date --- - Time -  JD Equivalent  -- JD0 --- Fraction \n");
   printf ("----------- -------- --------------- ---------- ---------\n\n");

   for (d = 1; d < 5; d++)
       {
       date = make_date (1582, 10, d);
       time = make_time (d, d, d);
       format_date_military (&date, d_buff);
       format_time_24 (&time, ':', t_buff);
       jd = date_and_time_to_JD (&date, &time);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       printf ("%11s %8s %15.6lf %10.1lf %9.6lf\n",
               d_buff, t_buff, jd, jd0, frac); 
       }
       
   for (d = 15; d < 24; d++)
       {
       date = make_date (1582, 10, d);
       time = make_time (d, d, d);
       format_date_military (&date, d_buff);
       format_time_24 (&time, ':', t_buff);
       jd = date_and_time_to_JD (&date, &time);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       printf ("%11s %8s %15.6lf %10.1lf %9.6lf\n",
               d_buff, t_buff, jd, jd0, frac);
       }
       
   printf ("\n2. Test of crossing Gregorian year boundary.\n\n");
   printf ("-- Date --- - Time -  JD Equivalent  -- JD0 --- Fraction \n");
   printf ("----------- -------- --------------- ---------- ---------\n\n");

   for (d = 25; d < 32; d++)
       {
       date = make_date (1999, 12, d);
       time = make_time (d - 12, d, d);
       format_date_military (&date, d_buff);
       format_time_24 (&time, ':', t_buff);
       jd = date_and_time_to_JD (&date, &time);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       printf ("%11s %8s %15.6lf %10.1lf %9.6lf\n",
               d_buff, t_buff, jd, jd0, frac); 
       }
       
   for (d = 1; d < 11; d++)
       {
       date = make_date (2000, 1, d);
       time = make_time (d, d, d);
       format_date_military (&date, d_buff);
       format_time_24 (&time, ':', t_buff);
       jd = date_and_time_to_JD (&date, &time);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       printf ("%11s %8s %15.6lf %10.1lf %9.6lf\n",
               d_buff, t_buff, jd, jd0, frac);
       }
 
   printf ("\n3. Test of crossing B.C. - A.D. boundary.\n\n");
   printf ("-- Date --- - Time -  JD Equivalent  -- JD0 --- Fraction \n");
   printf ("----------- -------- --------------- ---------- ---------\n\n");

   for (d = 25; d < 32; d++)
       {
       date = make_date (0, 12, d);
       time = make_time (d - 12, d, d);
       format_date_military (&date, d_buff);
       format_time_24 (&time, ':', t_buff);
       jd = date_and_time_to_JD (&date, &time);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       printf ("%11s %8s %15.6lf %10.1lf %9.6lf\n",
               d_buff, t_buff, jd, jd0, frac); 
       }
       
   for (d = 1; d < 11; d++)
       {
       date = make_date (1, 1, d);
       time = make_time (d, d, d);
       format_date_military (&date, d_buff);
       format_time_24 (&time, ':', t_buff);
       jd = date_and_time_to_JD (&date, &time);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       printf ("%11s %8s %15.6lf %10.1lf %9.6lf\n",
               d_buff, t_buff, jd, jd0, frac);
       }
       
   printf ("\nEnd of test of complete JD and date-time convert functions.\n");
       
   return;  
}
