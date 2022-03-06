/* dtlt_099.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_begin_and_duration_to_period ()', 
             'iso_duration_and_end_to_period ()',
             'iso_begin_and_end_to_period () functions.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void print_util_1 (void);
void print_util_2 (struct ISO_DATE_TIME *beg, 
                   int y, int mo, int d, int h, int m, int s);
void print_util_3 (struct ISO_DATE_TIME *beg, struct ISO_DATE_TIME *end);
void print_util_4 (int y, int mo, int d, int h, int m, int s,
                   struct ISO_DATE_TIME *end);

void main (void)
{
   int i;
   struct ISO_DATE_TIME beg, end;

   printf ("Test of ISO beg-dur-end to/from period conversions.\n");
   printf ("1. Test begin-duration to period - duration days, 0-10.\n");
   print_util_1 ();
   beg.date = make_date (1995, 1, 1);
   beg.time = make_time (12, 0, 0);
   
   for (i = 0; i < 11; i++)
       print_util_2 (&beg, 1, 0, i, 0, 0, 0);
       
   printf ("\n2. Test begin-duration to period - negative duration.\n");
   print_util_1 ();
   beg.date = make_date (1995, 1, 1);
   beg.time = make_time (0, 0, 0);
   
   for (i = -6; i < 7; i++)
       print_util_2 (&beg, i, i, i, i, i, i);

   printf ("\n3. Test begin-end to period - 7 years, 1995-2002.\n");
   print_util_1 ();
   beg.date = make_date (1995, 1, 1);
   beg.time = make_time (12, 0, 0);
   end.time = make_time (12, 0, 0);
   
   for (i = 1995; i < 2003; i++)
       {
       end.date = make_date (i, 1, 1);
       print_util_3 (&beg, &end);
       }
       
   printf ("\n4. Test begin-end to period - negative durations,1995-2002.\n");
   print_util_1 ();
   beg.date = make_date (1999, 1, 1);
   beg.time = make_time (12, 0, 0);
   end.time = make_time (12, 0, 0);
   
   for (i = 1995; i < 2003; i++)
       {
       end.date = make_date (i, 1, 1);
       print_util_3 (&beg, &end);
       }

   printf ("\n5. Test duration-end to period - 6 years, 1994-1999.\n");
   print_util_1 ();
   end.date = make_date (1999, 1, 1);
   end.time = make_time (12, 0, 0);
   
   for (i = 0; i < 6; i++)
       print_util_4 (i, 0, 0, 12, 0, 0, &end);

   printf ("\n6. Test duration-end to period - negative duration.\n");
   print_util_1 ();
   end.date = make_date (1995, 1, 1);
   end.time = make_time (0, 0, 0);
   
   for (i = -6; i < 7; i++)
       print_util_4 (i, i, i, i, i, i, &end);

   printf ("\nEnd of ISO beg-dur-end to/from period conversions test.\n");
   
   return;
}

void print_util_1 (void)
{
   printf ("------Begin--------  -----Duration------  ---------End-------\n");
   printf ("---ISO Date/Time---  ---ISO Duration----  ---ISO Date/Time---\n");
   printf ("Year Mo Da Hr Mn Sc  Year Mo Da Hr Mn Sc  Year Mo Da Hr Mn Sc\n");
   printf ("---- -- -- -- -- --  ---- -- -- -- -- --  ---- -- -- -- -- --\n");
   printf ("\n");
   
   return;
}

void print_util_2 (struct ISO_DATE_TIME *beg, 
                   int y, int mo, int d, int h, int m, int s)
{
   struct ISO_DURATION dur;
   struct ISO_PERIOD p;
   
   dur.date.year = y;
   dur.date.month = mo;
   dur.date.day = d;   
   dur.time.hours = h;
   dur.time.minutes = m;
   dur.time.seconds = s;
   
   p = iso_begin_and_duration_to_period (beg, &dur);
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           beg->date.year, beg->date.month, beg->date.day,
           beg->time.hours, beg->time.minutes, beg->time.seconds);
   printf ("%4d %2d %2d %2d %2d %2d\n", 
           dur.date.year, dur.date.month, dur.date.day,
           dur.time.hours, dur.time.minutes, dur.time.seconds);
           
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           p.begin.date.year, p.begin.date.month, p.begin.date.day,
           p.begin.time.hours, p.begin.time.minutes, 
           p.begin.time.seconds);
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           p.duration.date.year, p.duration.date.month, 
           p.duration.date.day,
           p.duration.time.hours, p.duration.time.minutes, 
           p.duration.time.seconds);        
   printf ("%4d %2d %2d %2d %2d %2d\n\n", 
           p.end.date.year, p.end.date.month, p.end.date.day,
           p.end.time.hours, p.end.time.minutes, p.end.time.seconds);
           
   return;            
}

void print_util_3 (struct ISO_DATE_TIME *beg, struct ISO_DATE_TIME *end)
{
   struct ISO_PERIOD p;
   
   p = iso_begin_and_end_to_period (beg, end);
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           beg->date.year, beg->date.month, beg->date.day,
           beg->time.hours, beg->time.minutes, beg->time.seconds);
   printf ("                     ");
   printf ("%4d %2d %2d %2d %2d %2d\n", 
           end->date.year, end->date.month, end->date.day,
           end->time.hours, end->time.minutes, end->time.seconds);
           
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           p.begin.date.year, p.begin.date.month, p.begin.date.day,
           p.begin.time.hours, p.begin.time.minutes, 
           p.begin.time.seconds);
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           p.duration.date.year, p.duration.date.month, 
           p.duration.date.day,
           p.duration.time.hours, p.duration.time.minutes, 
           p.duration.time.seconds);        
   printf ("%4d %2d %2d %2d %2d %2d\n\n", 
           p.end.date.year, p.end.date.month, p.end.date.day,
           p.end.time.hours, p.end.time.minutes, p.end.time.seconds);
           
   return;            
}

void print_util_4 (int y, int mo, int d, int h, int m, int s,
                   struct ISO_DATE_TIME *end)
{
   struct ISO_DURATION dur;
   struct ISO_PERIOD p;

   dur.date.year = y;
   dur.date.month = mo;
   dur.date.day = d;   
   dur.time.hours = h;
   dur.time.minutes = m;
   dur.time.seconds = s;
   
   p = iso_duration_and_end_to_period (&dur, end);
   printf ("                     ");
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           dur.date.year, dur.date.month, dur.date.day,
           dur.time.hours, dur.time.minutes, dur.time.seconds);   
   printf ("%4d %2d %2d %2d %2d %2d\n", 
           end->date.year, end->date.month, end->date.day,
           end->time.hours, end->time.minutes, end->time.seconds);
           
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           p.begin.date.year, p.begin.date.month, p.begin.date.day,
           p.begin.time.hours, p.begin.time.minutes, 
           p.begin.time.seconds);
   printf ("%4d %2d %2d %2d %2d %2d  ", 
           p.duration.date.year, p.duration.date.month, 
           p.duration.date.day,
           p.duration.time.hours, p.duration.time.minutes, 
           p.duration.time.seconds);        
   printf ("%4d %2d %2d %2d %2d %2d\n\n",
           p.end.date.year, p.end.date.month, p.end.date.day,
           p.end.time.hours, p.end.time.minutes, p.end.time.seconds);
           
   return;            
}
