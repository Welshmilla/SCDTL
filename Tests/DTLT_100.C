/* dtlt_100.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the functions which convert 'complete' Julian Day numbers
   to and from date and time.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   double jd, jd0, frac, frac2;
   int i;
   struct DATE_INFO date1, date2;
   struct TIME_INFO time1, time2, time3;
   
   printf ("\nTest of date_and_time_to_JD and JD part functions.\n");
   printf ("\n1. Test date/time at level of seconds - zero integer part.\n");
   printf ("-------Input--------                   --------Output------\n");
   printf ("---Date---- --Time--                   ---Date---- --Time--\n");
   printf ("Year  Mo Da Hr Mn Sc  Julian Day Nmbr  Year  Mo Da Hr Mn Sc\n");
   printf ("----- -- -- -- -- --  ---------------  ----- -- -- -- -- --\n\n");

   date1 = make_date (-4712, 1, 1);
   
   for (i = 0; i < 60; i++)
       {
       time1 = make_time (12, 0, i);
       jd = date_and_time_to_JD (&date1, &time1);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       date2 = JD0_to_date (jd0);
       time2 = fraction_to_time (frac);
       printf ("%5d %2d %2d %2d %2d %2d  %15.13lf  %5d %2d %2d %2d %2d %2d\n",
               date1.year, date1.month, date1.day, 
               time1.hours, time1.minutes, time1.seconds, jd,
               date2.year, date2.month, date2.day,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\n2. Test date/time at level of seconds - nonzero integer.\n");
   printf ("-------Input--------                   --------Output------\n");
   printf ("---Date---- --Time--                   ---Date---- --Time--\n");
   printf ("Year  Mo Da Hr Mn Sc  Julian Day Nmbr  Year  Mo Da Hr Mn Sc\n");
   printf ("----- -- -- -- -- --  ---------------  ----- -- -- -- -- --\n\n");

   date1 = make_date (1995, 1, 1);
   
   for (i = 0; i < 60; i++)
       {
       time1 = make_time (11, 59, i);
       jd = date_and_time_to_JD (&date1, &time1);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       date2 = JD0_to_date (jd0);
       time2 = fraction_to_time (frac);
       printf ("%5d %2d %2d %2d %2d %2d  %15.7lf  %5d %2d %2d %2d %2d %2d\n",
               date1.year, date1.month, date1.day, 
               time1.hours, time1.minutes, time1.seconds, jd,
               date2.year, date2.month, date2.day,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\n3. Test date/time at level of seconds - maximum integer.\n");
   printf ("-------Input--------                     --------Output------\n");
   printf ("---Date---- --Time--                     ---Date---- --Time--\n");
   printf ("Year  Mo Da Hr Mn Sc  Julian Day Number  Year  Mo Da Hr Mn Sc\n");
   printf ("----- -- -- -- -- --  -----------------  ----- -- -- -- -- --\n");
   printf ("\n");
   
   date1 = make_date (32767, 12, 31);
   
   for (i = 0; i < 60; i++)
       {
       time1 = make_time (11, 59, i);
       jd = date_and_time_to_JD (&date1, &time1);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       date2 = JD0_to_date (jd0);
       time2 = fraction_to_time (frac);
       printf ("%5d %2d %2d %2d %2d %2d  %17.7lf  %5d %2d %2d %2d %2d %2d\n",
               date1.year, date1.month, date1.day, 
               time1.hours, time1.minutes, time1.seconds, jd,
               date2.year, date2.month, date2.day,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\n4. Round trip time to/from fraction, 11:59:00-59.\n");
   printf ("-Input--                     -Output-\n");
   printf ("--Time--                     --Time--\n");
   printf ("Hr Mn Sc      Fraction       Hr Mn Sc\n");
   printf ("-- -- --  -----------------  -- -- --\n");
   printf ("\n");
   
   for (i = 0; i < 60; i++)
       {
       time1 = make_time (11, 59, i);
       frac = time_to_fraction (&time1);
       time2 = fraction_to_time (frac);
       printf ("%2d %2d %2d  %17.7lf  %2d %2d %2d\n",
               time1.hours, time1.minutes, time1.seconds, frac,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\n5. Round trip time to/from fraction, 01:00:00-59.\n");
   printf ("-Input--                     -Output-\n");
   printf ("--Time--                     --Time--\n");
   printf ("Hr Mn Sc      Fraction       Hr Mn Sc\n");
   printf ("-- -- --  -----------------  -- -- --\n");
   printf ("\n");
   
   for (i = 0; i < 60; i++)
       {
       time1 = make_time (1, 0, i);
       frac = time_to_fraction (&time1);
       time2 = fraction_to_time (frac);
       printf ("%2d %2d %2d  %17.7lf  %2d %2d %2d\n",
               time1.hours, time1.minutes, time1.seconds, frac,
               time2.hours, time2.minutes, time2.seconds);
       }
       
   printf ("\n6. Test JD_time_part, JD0 = 0.\n");
   printf ("-Input--                  Frac to   ---Frac2-------  Frac2 as\n");
   printf ("--Time-- ----Time to----  --Time--  --JD time part-  --Time--\n");
   printf ("Hr Mn Sc ---Fraction----  Hr Mn Sc  --of Fraction--  Hr Mn Sc\n");
   printf ("-- -- -- ---------------  -- -- --  ---------------  -- -- --\n");
   printf ("\n");

   jd0 = 0.0;
         
   for (i = 0; i < 24; i++)
       {
       time1 = make_time (i, 0, 0);
       frac = time_to_fraction (&time1);
       time2 = fraction_to_time (frac);
       jd = jd0 + frac;
       frac2 = JD_time_part (jd);
       time3 = fraction_to_time (frac2);
       printf ("%2d %2d %2d %15.12lf  %2d %2d %2d  %15.12lf %2d %2d %2d\n",
               time1.hours, time1.minutes, time1.seconds, frac,
               time2.hours, time2.minutes, time2.seconds, frac2,
               time3.hours, time3.minutes, time3.seconds);
       }
       
   printf ("\n7. Test JD_time_part, JD0 = 2449719.\n");
   printf ("-Input--                  Frac to   ---Frac2-------  Frac2 as\n");
   printf ("--Time-- ----Time to----  --Time--  --JD time part-  --Time--\n");
   printf ("Hr Mn Sc ---Fraction----  Hr Mn Sc  --of Fraction--  Hr Mn Sc\n");
   printf ("-- -- -- ---------------  -- -- --  ---------------  -- -- --\n");
   printf ("\n");

   jd0 = 2449719.0;
         
   for (i = 0; i < 24; i++)
       {
       time1 = make_time (i, 0, 0);
       frac = time_to_fraction (&time1);
       time2 = fraction_to_time (frac);
       jd = jd0 + frac;
       frac2 = JD_time_part (jd);
       time3 = fraction_to_time (frac2);
       printf ("%2d %2d %2d %15.12lf  %2d %2d %2d  %15.12lf %2d %2d %2d\n",
               time1.hours, time1.minutes, time1.seconds, frac,
               time2.hours, time2.minutes, time2.seconds, frac2,
               time3.hours, time3.minutes, time3.seconds);
       }
       
   printf ("\n8. Test JD_time_part, JD0 = 13689325 (year 32767).\n");
   printf ("-Input--                  Frac to   ---Frac2-------  Frac2 as\n");
   printf ("--Time-- ----Time to----  --Time--  --JD time part-  --Time--\n");
   printf ("Hr Mn Sc ---Fraction----  Hr Mn Sc  --of Fraction--  Hr Mn Sc\n");
   printf ("-- -- -- ---------------  -- -- --  ---------------  -- -- --\n");
   printf ("\n");

   jd0 = 13689325.0;
         
   for (i = 0; i < 24; i++)
       {
       time1 = make_time (i, 0, 0);
       frac = time_to_fraction (&time1);
       time2 = fraction_to_time (frac);
       jd = jd0 + frac;
       frac2 = JD_time_part (jd);
       time3 = fraction_to_time (frac2);
       printf ("%2d %2d %2d %15.12lf  %2d %2d %2d  %15.12lf %2d %2d %2d\n",
               time1.hours, time1.minutes, time1.seconds, frac,
               time2.hours, time2.minutes, time2.seconds, frac2,
               time3.hours, time3.minutes, time3.seconds);
       }    
       
   printf ("\nEnd of test of date_and_time_to_JD and JD part functions.\n");
       
   return;  
}
