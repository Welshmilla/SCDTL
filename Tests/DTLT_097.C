/* dtlt_097.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_date_time_to_double ()' and 'iso_double_to_date_time ()'
   functions.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   double jd;
   long jdl;
   struct ISO_DATE_TIME dt1, dt2;

   printf ("Test of ISO date/time to/from double conversions.\n");
   printf ("1. Test variation of hours 00-23:00:00.\n");
   printf ("------Input--------                     -------Output------\n");
   printf ("---ISO Date Time---                     ---ISO Date Time---\n");
   printf ("Year Mo Da Hr Mn Se   --Julian Day---   Year Mo Da Hr Mn Se\n");
   printf ("---- -- -- -- -- --   ---------------   ---- -- -- -- -- --\n\n");

   dt1.date.year = 1995;
   dt1.date.month = 1;
   dt1.date.day = 1;   
   dt1.time.seconds = 0;
   dt1.time.minutes = 0;
   
   for (dt1.time.hours = 0; dt1.time.hours < 24; dt1.time.hours++)
       {
       jd = iso_date_time_to_double (&dt1);
       dt2 = iso_double_to_date_time (jd);
       printf ("%4d %2d %2d %2d %2d %2d   ", 
               dt1.date.year, dt1.date.month, dt1.date.day,
               dt1.time.hours, dt1.time.minutes, dt1.time.seconds);
       printf ("%15.7lf   ", jd);        
       printf ("%4d %2d %2d %2d %2d %2d\n", 
               dt2.date.year, dt2.date.month, dt2.date.day,
               dt2.time.hours, dt2.time.minutes, dt2.time.seconds);        
       }

   printf ("\n2. Test variation of minutes 23:00-59:00.\n");
   printf ("------Input--------                     -------Output------\n");
   printf ("---ISO Date Time---                     ---ISO Date Time---\n");
   printf ("Year Mo Da Hr Mn Se   --Julian Day---   Year Mo Da Hr Mn Se\n");
   printf ("---- -- -- -- -- --   ---------------   ---- -- -- -- -- --\n\n");
   
   dt1.time.seconds = 0;
   dt1.time.hours = 23;
   
   for (dt1.time.minutes = 0; dt1.time.minutes < 60; dt1.time.minutes++)
       {
       jd = iso_date_time_to_double (&dt1);
       dt2 = iso_double_to_date_time (jd);
       printf ("%4d %2d %2d %2d %2d %2d   ", 
               dt1.date.year, dt1.date.month, dt1.date.day,
               dt1.time.hours, dt1.time.minutes, dt1.time.seconds);
       printf ("%15.7lf   ", jd);        
       printf ("%4d %2d %2d %2d %2d %2d\n", 
               dt2.date.year, dt2.date.month, dt2.date.day,
               dt2.time.hours, dt2.time.minutes, dt2.time.seconds);        
       }
       
   printf ("\n3. Test variation of seconds 23:59:00-59.\n");
   printf ("------Input--------                     -------Output------\n");
   printf ("---ISO Date Time---                     ---ISO Date Time---\n");
   printf ("Year Mo Da Hr Mn Se   --Julian Day---   Year Mo Da Hr Mn Se\n");
   printf ("---- -- -- -- -- --   ---------------   ---- -- -- -- -- --\n\n");
   
   dt1.time.minutes = 59;
   dt1.time.hours = 23;
   
   for (dt1.time.seconds = 0; dt1.time.seconds < 60; dt1.time.seconds++)
       {
       jd = iso_date_time_to_double (&dt1);
       dt2 = iso_double_to_date_time (jd);
       printf ("%4d %2d %2d %2d %2d %2d   ", 
               dt1.date.year, dt1.date.month, dt1.date.day,
               dt1.time.hours, dt1.time.minutes, dt1.time.seconds);
       printf ("%15.7lf   ", jd);        
       printf ("%4d %2d %2d %2d %2d %2d\n", 
               dt2.date.year, dt2.date.month, dt2.date.day,
               dt2.time.hours, dt2.time.minutes, dt2.time.seconds);        
       }
       
   printf ("\n4. Test negative double values on input.\n");
   printf ("                   -------Output-------\n");
   printf ("                   ---ISO Date Time----\n");
   printf ("---Julian Day---   Year  Mo Da Hr Mn Sc\n");
   printf ("----------------   ----- -- -- -- -- --\n\n");
   
   for (jdl = -5000000L; jdl < 5000001L; jdl += 1000000L)
       {
       jd = (double) jdl;
       dt2 = iso_double_to_date_time (jd);
       printf ("%16.7lf   ", jd);        
       printf ("%5d %2d %2d %2d %2d %2d\n", 
               dt2.date.year, dt2.date.month, dt2.date.day,
               dt2.time.hours, dt2.time.minutes, dt2.time.seconds);        
       }

   printf ("\nEnd of ISO date/time to/from double conversions test.\n");
   
   return;
}
