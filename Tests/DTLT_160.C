/* dtlt_160.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Tests the various functions which are the interface between ANSI C
   date/time functions and SCDTL functions.   

*/

#include <stdio.h>
#include <time.h>
#include "scdtl_2.h"
#include "scdtl_7.h"

/* big_time.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Header file containing the definition of the BIG_TIME data structure.
   This structure contains the information which is represented in the
   'tm' structure defined for ANSI C, and constitutes the bulk of the 
   data interface between ANSI C and SCDTL.
   
   The variable 'dst_on' is a 'Daylight Savings Time' (DST) indicator. 
   It has two values:
   
   1 = DST IS in effect on the date.
   0 = DST is NOT in effect on the date.
   
   This variable carries information which is determined by historical
   events, and is therefore not calculable in general. It is the only
   variable which is not contained in the duo of DATE_INFO and TIME_INFO,
   or cannot be derived from one or both by calculation. Its presence
   is required by the presence of the variable 'tm_isdst' in the 'tm'
   structure, and its values are directly compatible with the values
   assumed by 'tm_isdst'.

   The 'tm' structure is not explicitly designed to deal with historical
   calendric time, and thus does not address the question of 'War Time'
   or other systems which are functionally equivalent to DST, but concern
   historical times which pre-date computer usage. The SCDTL system is
   concerned with such matters, and thus explicitly uses the convention
   that 'War Time' is equivalent to DST for the purposes of setting the
   DST indicator variable to a value of '1'. Likewise, any rule in any
   nation or place which advances the clock time by one hour for certain
   periods of the year is treated as functionally equivalent to DST for
   this purpose.
   
   The 'tm' structure in ANSI C is the one which represents 'unitized
   calendar time', and is thus most closely related to the concerns of
   the SCDTL system.
   
   ANSI C defines the 'tm' structure in a general way which specifies
   the component variables and their ranges and general functions, but 
   does NOT specify their ORDER. An ANSI C 'tm' contains AT LEAST the
   variables shown below. For the purposes of discussion, the following 
   'tm' will be assumed:

   Structure             Meaning and valid values
   ---------------       ---------------------------------------
   
   struct tm
   {
   int tm_sec;           seconds after the minute, 0 - 61.
   int tm_min;           minutes after the hour, 0 - 59.
   int tm_hour;          hours since midnight, 0 - 23.
   int tm_mday;          the day of the month, 1 - 31.
   int tm_mon;           months since January, 0 - 11.
   int tm_year;          years since 1900, signed integers.
   int tm_wday;          days since Sunday, 0 - 6.
   int tm_yday;          days since 1 January, 0 - 365.
   int tm_isdst;         DST indicator, signed integers.
   };
   
   The DST indicator value has the following significance: 
   
   > 0, DST in effect
   = 0, DST not in effect
   < 0, DST information unknown.
*/

#ifndef __BIG_TIME_H
#define __BIG_TIME_H

#include "dateinfo.h"
#include "timeinfo.h"

struct BIG_TIME
{  
   struct DATE_INFO date;   /* year, month, day */
   struct TIME_INFO time;   /* hours, minutes, seconds */
   int dst_on;              /* Daylight Savings Time indicator */
};

#endif


struct BIG_TIME make_big_time (struct DATE_INFO *date, 
                               struct TIME_INFO *time, int dst_on);
struct tm big_time_to_tm (struct BIG_TIME *bt);
struct BIG_TIME tm_to_big_time (struct tm *ptm);
struct DATE_INFO big_time_to_date (struct BIG_TIME *bt);
struct TIME_INFO big_time_to_time (struct BIG_TIME *bt);
int valid_big_time (struct BIG_TIME *bt);
int valid_ansi_tm (struct tm *ptm);
int big_time_equal (struct BIG_TIME *bt1, struct BIG_TIME *bt2);

void print_1 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1, 
              int y2, int m2, int d2, int h2, int mn2, int s2, int i2);
void print_2 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1);
void print_3 (struct DATE_INFO *date, struct TIME_INFO *time, int dst);
void print_4 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1);
void print_5 (int y1, int m1, int d1, int h1, int mn1, int s1, 
              int i1, int w1, int n1);
void print_6 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1);
void print_7 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1);
void print_8 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1);

void main (void)
{
   int dst_indicator, i;
   struct DATE_INFO date;
   struct TIME_INFO time;
   struct BIG_TIME bt, bt2;
   struct tm stm;
   
   printf ("Test 1. Building a BIG_TIME structure from parts.\n");
   printf ("Year   Mo   Da   Hr   Mn   Sc   DST   DOW   DOY\n");
   printf ("----   --   --   --   --   --   ---   ---   ---\n\n");
   
   date = make_date (1996, 12, 31);
   time = make_time (23, 59, 0);
   dst_indicator = 0;
   
   for (i = 0; i < 12; i++)
       {
       print_3 (&date, &time, dst_indicator);
       date.year += 3;
       date.month--;
       date.day -= 2;
       time.hours -= 2;
       time.minutes -= 3;
       time.seconds += 4;        
       dst_indicator = (dst_indicator + 1) % 2;            
       }
       
   printf ("\nTest 2. Converting to an equivalent 'tm' structure.\n");
   printf ("Year   Mo   Da   Hr   Mn   Sc   DST   DOW   DOY\n");
   printf ("----   --   --   --   --   --   ---   ---   ---\n\n");
   
   date = make_date (1996, 12, 31);
   time = make_time (23, 59, 0);
   dst_indicator = 0;
   
   for (i = 0; i < 12; i++)
       {
       bt = make_big_time (&date, &time, dst_indicator);
       stm = big_time_to_tm (&bt);       
       printf ("%4d   %2d   %2d   %2d   %2d   %2d   %3d   %3s   %3d\n",
               stm.tm_year + 1900, stm.tm_mon + 1, stm.tm_mday,
               stm.tm_hour, stm.tm_min, stm.tm_sec, stm.tm_isdst,
               day_of_week_abbreviation (stm.tm_wday), stm.tm_yday + 1);
       date.year += 3;
       date.month--;
       date.day -= 2;
       time.hours -= 2;
       time.minutes -= 3;
       time.seconds += 4;        
       dst_indicator = (dst_indicator + 1) % 2;            
       }

   printf ("\nTest 3. Checking the 'tm' to BIG_TIME conversion.\n");
   printf ("Year   Mo   Da   Hr   Mn   Sc   DST   Equal\n");
   printf ("----   --   --   --   --   --   ---   -----\n\n");
   
   date = make_date (1800, 12, 31);
   time = make_time (23, 59, 0);
   dst_indicator = 0;
   
   for (i = 0; i < 12; i++)
       {
       bt = make_big_time (&date, &time, dst_indicator);
       stm = big_time_to_tm (&bt);
       bt2 = tm_to_big_time (&stm);
       printf ("%4d   %2d   %2d   %2d   %2d   %2d   %3d   ",
               bt2.date.year, bt2.date.month, bt2.date.day,
               bt2.time.hours, bt2.time.minutes, bt2.time.seconds,
               bt2.dst_on);
               
       if (big_time_equal (&bt, &bt2))
          printf ("Yes\n");
       else
          printf ("No\n");
          
       date.year += 3;
       date.month--;
       date.day -= 2;
       time.hours -= 2;
       time.minutes -= 3;
       time.seconds += 4;        
       dst_indicator = (dst_indicator + 1) % 2;            
       }
       
   printf ("\nTest 4. Test of bt_equal () function.\n");
   printf ("Year   Mo   Da   Hr   Mn   Sc   DST   Equal\n");
   printf ("----   --   --   --   --   --   ---   -----\n\n");

   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 1, 31, 11, 59, 0, 0);   /* Equal */
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1749, 1, 31, 11, 59, 0, 0);   /* Year unequal */
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 2, 31, 11, 59, 0, 0);   /* Month unequal */         
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 1, 30, 11, 59, 0, 0);   /* Day unequal */         
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 1, 31, 10, 59, 0, 0);   /* Hour unequal */            
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 1, 31, 11, 58, 0, 0);   /* Minute unequal */
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 1, 31, 11, 59, 1, 0);   /* Seconds unequal */
   print_1 (1750, 1, 31, 11, 59, 0, 0,
            1750, 1, 31, 11, 59, 0, 1);   /* DST indicator unequal */
   
   printf ("\nTest 5. Out-of-range BIG_TIME inputs for 'tm' conversion.\n");
   printf (" Year    Mo   Da   Hr   Mn   Sc   DST     DOW    DOY\n");
   printf ("------   --   --   --   --   --   ---   ------   ---\n\n");

   print_2 (1990, 12, 31, 23, 59, 59, 0);        /* Valid */
   print_2 (-30866, 12, 31, 23, 59, 59, 0);      /* Valid */
   print_2 (-30867, 12, 31, 23, 59, 59, 0);      /* Valid */
   print_2 (-30868, 12, 31, 23, 59, 59, 0);      /* Invalid year */
   print_2 (1899, 12, 31, 23, 59, 59, 0);        /* Valid, check for -1 */
   print_2 (1990, 0, 31, 23, 59, 59, 0);         /* Invalid month 0 */
   print_2 (1990, 13, 31, 23, 59, 59, 0);        /* Invalid month 13 */
   print_2 (1990, 12, 0, 23, 59, 59, 0);         /* Invalid day 0 */
   print_2 (1990, 12, 32, 23, 59, 59, 0);        /* Invalid day 32 */
   print_2 (1990, 12, 31, -1, 59, 59, 0);        /* Invalid hour -1 */
   print_2 (1990, 12, 31, 24, 59, 59, 0);        /* Invalid hour 24 */
   print_2 (1990, 12, 31, 23, -1, 59, 0);        /* Invalid minute -1 */
   print_2 (1990, 12, 31, 23, 60, 59, 0);        /* Invalid minute 60 */
   print_2 (1990, 12, 31, 23, 59, -1, 0);        /* Invalid second -1 */
   print_2 (1990, 12, 31, 23, 59, 60, 0);        /* Valid second 60 */
   print_2 (1990, 12, 31, 23, 59, 61, 0);        /* Valid second 61 */
   print_2 (1990, 12, 31, 23, 59, 62, 0);        /* Invalid second 62 */

   printf ("\nTest 6. Validation of BIG_TIME structures.\n");
   printf (" Year    Mo   Da   Hr   Mn   Sc   DST   Valid\n");
   printf ("------   --   --   --   --   --   ---   -----\n\n");

   print_4 (1990, 12, 31, 23, 59, 59, 0);        /* Valid */
   print_4 (-32767, 12, 31, 23, 59, 59, 0);      /* Valid */
   print_4 (32767, 12, 31, 23, 59, 59, 0);       /* Valid */
   print_4 (1582, 10, 4, 23, 59, 59, 0);         /* Valid */
   print_4 (1582, 10, 5, 23, 59, 59, 0);         /* Invalid */
   print_4 (1582, 10, 14, 23, 59, 59, 0);        /* Invalid */
   print_4 (1582, 10, 15, 23, 59, 59, 0);        /* Valid */
   print_4 (1504,  2, 29, 23, 59, 59, 0);        /* Valid Julian */
   print_4 (1505,  2, 29, 23, 59, 59, 0);        /* Invalid Julian */
   print_4 (1990, 0, 31, 23, 59, 59, 0);         /* Invalid month 0 */
   print_4 (1990, 13, 31, 23, 59, 59, 0);        /* Invalid month 13 */
   print_4 (1990, 12, 0, 23, 59, 59, 0);         /* Invalid day 0 */
   print_4 (1990, 12, 32, 23, 59, 59, 0);        /* Invalid day 32 */
   print_4 (1990, 12, 31, -1, 59, 59, 0);        /* Invalid hour -1 */
   print_4 (1990, 12, 31, 24, 59, 59, 0);        /* Invalid hour 24 */
   print_4 (1990, 12, 31, 23, -1, 59, 0);        /* Invalid minute -1 */
   print_4 (1990, 12, 31, 23, 60, 59, 0);        /* Invalid minute 60 */
   print_4 (1990, 12, 31, 23, 59, -1, 0);        /* Invalid second -1 */
   print_4 (1990, 12, 31, 23, 59, 60, 0);        /* Invalid second 60 */
   print_4 (1990, 12, 31, 23, 59, 59, -1);       /* Invalid DST -1 */
   print_4 (1990, 12, 31, 23, 59, 59, 2);        /* Invalid DST 2 */

   printf ("\nTest 7. Out-of-range 'tm' inputs for BIG_TIME conversion.\n");
   printf (" Year    Mo   Da   Hr   Mn   Sc   DST\n");
   printf ("------   --   --   --   --   --   ---\n\n");

   print_6 (   90, 11, 31, 23, 59, 59, 0);        /* Valid */
   print_6 (30866, 11, 31, 23, 59, 59, 0);        /* Valid */
   print_6 (30867, 11, 31, 23, 59, 59, 0);        /* Valid */
   print_6 (30868, 11, 31, 23, 59, 59, 0);        /* Invalid year      */
   print_6 (-32767, 11, 31, 23, 59, 59, 0);       /* Valid year        */
   print_6 (   90, 12, 31, 23, 59, 59, 0);        /* Invalid month 12  */
   print_6 (   90, -1, 31, 23, 59, 59, 0);        /* Invalid month -1  */
   print_6 (   90, 11,  0, 23, 59, 59, 0);        /* Invalid day 0     */
   print_6 (   90, 10, 32, 23, 59, 59, 0);        /* Invalid day 32    */
   print_6 (   90,  9, 31, -1, 59, 59, 0);        /* Invalid hour -1   */
   print_6 (   90,  8, 31, 24, 59, 59, 0);        /* Invalid hour 24   */
   print_6 (   90,  7, 31, 23, -1, 59, 0);        /* Invalid minute -1 */
   print_6 (   90,  6, 31, 23, 60, 59, 0);        /* Invalid minute 60 */
   print_6 (   90,  5, 31, 23, 59, -1, 0);        /* Invalid second -1 */
   print_6 (   90,  4, 31, 23, 59, 60, 0);        /* Valid second 60   */
   print_6 (   90,  3, 31, 23, 59, 61, 0);        /* Valid second 61   */
   print_6 (   90,  2, 31, 23, 59, 62, 0);        /* Invalid second 62 */
   print_6 (   90,  1, 31, 23, 59, 62, -1);       /* Valid DST -1      */
   print_6 (   90,  0, 31, 23, 59, 62, 1);        /* Valid DST +1      */

   printf ("\nTest 8. Validation of 'tm' structures.\n");
   printf (" Year    Mo   Da   Hr   Mn   Sc   DST   DOW   DOY   Valid\n");
   printf ("------   --   --   --   --   --   ---   ---   ---   -----\n\n");

   print_5 (   90, 11, 31, 23, 59, 59, 0, 0, 0);   /* Valid             */
   print_5 (30866, 11, 31, 23, 59, 59, 1, 1, 1);   /* Valid             */
   print_5 (30867, 11, 31, 23, 59, 59, 0, 2, 2);   /* Valid             */
   print_5 (30868, 11, 31, 23, 59, 59, 1, 3, 3);   /* Valid year        */
   print_5 (   90, 12, 31, 23, 59, 59, 0, 4, 4);   /* Invalid month 12  */
   print_5 (   90, -1, 31, 23, 59, 59, 1, 5, 5);   /* Invalid month -1  */
   print_5 (   90, 11,  0, 23, 59, 59, 0, 6, 6);   /* Invalid day 0     */
   print_5 (   90, 10, 32, 23, 59, 59, 1, 0, 7);   /* Invalid day 32    */
   print_5 (   90,  9, 31, -1, 59, 59, 0, 1, 8);   /* Invalid hour -1   */
   print_5 (   90,  8, 31, 24, 59, 59, 1, 2, 9);   /* Invalid hour 24   */
   print_5 (   90,  7, 31, 23, -1, 59, 0, 3, 0);   /* Invalid minute -1 */
   print_5 (   90,  6, 31, 23, 60, 59, 1, 4, 1);   /* Invalid minute 60 */
   print_5 (   90,  5, 31, 23, 59, -1, 0, 5, 2);   /* Invalid second -1 */
   print_5 (   90,  4, 31, 23, 59, 60, 1, 6, 3);   /* Valid second 60   */
   print_5 (   90,  3, 31, 23, 59, 61, 0, 0, 4);   /* Valid second 61   */
   print_5 (   90,  2, 31, 23, 59, 62, 0, 0, 5);   /* Invalid second 62 */
   print_5 (   90,  1, 31, 23, 59, 59, -1, 0, 6);  /* Valid DST -1      */
   print_5 (   90,  0, 31, 23, 59, 59, 1, 0, 7);   /* Valid DST +1      */
   print_5 (   90,  0, 31, 23, 59, 59, 1, -1, 7);  /* Invalid wday -1   */
   print_5 (   90,  0, 31, 23, 59, 59, 1, 7, 8);   /* Invalid wday 7    */
   print_5 (   90,  0, 31, 23, 59, 59, 1, 0, -1);  /* Invalid yday -1   */
   print_5 (   90,  0, 31, 23, 59, 59, 1, 0, 366); /* Invalid yday 366  */

   printf ("\nTest 9. Extraction of date from BIG_TIME.\n");
   printf (" Year    Mo   Da   Hr   Mn   Sc   DST\n");
   printf ("------   --   --   --   --   --   ---\n\n");

   print_7 (-30868, 12, 31, 23, 59, 59, 0);    /* Valid */
   print_7 (30866, 11, 30, 23, 59, 59, 0);     /* Valid *
   print_7 (-32767, 10, 31, 23, 59, 59, 0);    /* Valid */
   print_7 (32767, 9, 30, 23, 59, 59, 0);      /* Valid */
   print_7 (1995, 8, 31, 23, 59, 59, 0);   /* Valid */
   print_7 (1996, 7, 31, 23, 59, 59, 0);   /* Valid */
   print_7 (1997, 6, 30, 23, 59, 59, 0);   /* Valid */
   print_7 (1998, 5, 31, 23, 59, 59, 0);   /* Valid */   
   print_7 (1999, 4, 30, 23, 59, 59, 0);   /* Valid */
   print_7 (2000, 3, 31, 23, 59, 59, 0);   /* Valid */
   print_7 (2001, 2, 28, 23, 59, 59, 0);   /* Valid */
   print_7 (2002, 1, 31, 23, 59, 59, 0);   /* Valid */
   print_7 (1582, 10, 4, 23, 59, 59, 0);   /* Valid */
   print_7 (1582, 10, 5, 23, 59, 59, 0);   /* Invalid Gregorian date */
   print_7 (1582, 10, 14, 23, 59, 59, 0);  /* Invalid Gregorian date */
   print_7 (1582, 10, 15, 23, 59, 59, 0);  /* Valid */
   print_7 (1504,  2, 29, 23, 59, 59, 0);  /* Valid Julian date */
   print_7 (1505,  2, 29, 23, 59, 59, 0);  /* Invalid Julian date */

   printf ("\nTest 10. Extraction of time from BIG_TIME.\n");
   printf (" Year    Mo   Da   Hr   Mn   Sc   DST\n");
   printf ("------   --   --   --   --   --   ---\n\n");

   print_8 (1990, 12, 31, 23, 59, 59, 0);   /* Valid */
   print_8 (1990, 12, 31, 22, 49,  3, 0);   /* Valid */
   print_8 (1990, 12, 31, 21, 39, 13, 0);   /* Valid */
   print_8 (1990, 12, 31, 20, 29, 23, 0);   /* Valid */
   print_8 (1990, 12, 31, 19, 19, 33, 0);   /* Valid */
   print_8 (1990, 12, 31, 18,  9, 43, 0);   /* Valid */
   print_8 (1990, 12, 31, 17,  1, 53, 0);   /* Valid */
   print_8 (1990, 12, 31, 16,  0, 52, 0);   /* Valid */
   print_8 (1990, 12, 31, 15, 50, 42, 0);   /* Valid */
   print_8 (1990, 12, 31, 14, 40, 32, 0);   /* Valid */
   print_8 (1990, 12, 31, 13, 30, 22, 0);   /* Valid */
   print_8 (1990, 12, 31, 12, 20, 12, 0);   /* Valid */
   print_8 (1990, 12, 31, 11, 10,  2, 0);   /* Valid */
   print_8 (1990, 12, 31, 10, 55, 54, 0);   /* Valid */
   print_8 (1990, 12, 31,  9, 45, 44, 0);   /* Valid */
   print_8 (1990, 12, 31,  8, 35, 34, 0);   /* Valid */
   print_8 (1990, 12, 31,  7, 25, 24, 0);   /* Valid */
   print_8 (1990, 12, 31,  6, 15, 14, 0);   /* Valid */
   print_8 (1990, 12, 31,  5,  5,  4, 0);   /* Valid */
   print_8 (1990, 12, 31,  4, 53, 55, 0);   /* Valid */
   print_8 (1990, 12, 31,  3, 43, 45, 0);   /* Valid */
   print_8 (1990, 12, 31,  2, 33, 35, 0);   /* Valid */
   print_8 (1990, 12, 31,  1, 23, 25, 0);   /* Valid */
   print_8 (1990, 12, 31,  0, 13, 15, 0);   /* Valid */
   print_8 (1990, 12, 31,  -1, 13, 15, 0);  /* Invalid hour   */
   print_8 (1990, 12, 31,  99, 13, 15, 0);  /* Invalid hour   */
   print_8 (1990, 12, 31,  23, -1, 15, 0);  /* Invalid minute */
   print_8 (1990, 12, 31,  23, 99, 15, 0);  /* Invalid minute */
   print_8 (1990, 12, 31,  23, 13, -1, 0);  /* Invalid second */
   print_8 (1990, 12, 31,  23, 13, 99, 0);  /* Invalid second */
   
   printf ("\n\nEnd of ANSI C / SCDTL interface tests.\n");
   
   return;
}

/* Auxiliary print routine for main () */

void print_1 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1, 
              int y2, int m2, int d2, int h2, int mn2, int s2, int i2)
{
   struct DATE_INFO date;
   struct TIME_INFO time;
   struct BIG_TIME bt, bt2;   

   date = make_date (y1, m1, d1);
   time = make_time (h1, mn1, s1);
   bt = make_big_time (&date, &time, i1);
   printf ("%4d   %2d   %2d   %2d   %2d   %2d   %3d\n",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds, 
           bt.dst_on);
   date = make_date (y2, m2, d2);
   time = make_time (h2, mn2, s2);
   bt2 = make_big_time (&date, &time, i2);
   printf ("%4d   %2d   %2d   %2d   %2d   %2d   %3d   ",
           bt2.date.year, bt2.date.month, bt2.date.day,
           bt2.time.hours, bt2.time.minutes, bt2.time.seconds, 
           bt2.dst_on);
   
   if (big_time_equal (&bt, &bt2))
      printf ("Yes\n");
   else
      printf ("No\n");
      
   return;   
}

/* Auxiliary print routine for main () */

void print_2 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1)
{
   int dow, doy;
   double jd;
   struct DATE_INFO date;
   struct TIME_INFO time;
   struct BIG_TIME bt;
   struct tm stm;

   date = make_date (y1, m1, d1);
   time = make_time (h1, mn1, s1);
   bt = make_big_time (&date, &time, i1);
   jd = date_to_JD0 (&date);
   dow = day_of_week_index_JD0 (jd);
   doy = date_to_day_number (&date);
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d   %6s   %3d\n",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds,
           bt.dst_on, day_of_week_abbreviation (dow), doy);
   stm = big_time_to_tm (&bt);
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d   %6s   %3d\n\n",
           stm.tm_year + 1900, stm.tm_mon + 1, stm.tm_mday,
           stm.tm_hour, stm.tm_min, stm.tm_sec, stm.tm_isdst,
           day_of_week_abbreviation (stm.tm_wday), stm.tm_yday + 1);

   return;   
}

/* Auxiliary print routine for main () */

void print_3 (struct DATE_INFO *date, struct TIME_INFO *time, int dst)
{
   int dow, doy;
   double jd;
   struct BIG_TIME bt;

   bt = make_big_time (date, time, dst);
   jd = date_to_JD0 (date);
   dow = day_of_week_index_JD0 (jd);
   doy = date_to_day_number (date);
   printf ("%4d   %2d   %2d   %2d   %2d   %2d   %3d   %3s   %3d\n",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds,
           bt.dst_on, day_of_week_abbreviation (dow), doy);
   
   return;   
}

/* Auxiliary print routine for main () */

void print_4 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1)
{
   struct DATE_INFO date;
   struct TIME_INFO time;
   struct BIG_TIME bt;

   date = make_date (y1, m1, d1);
   time = make_time (h1, mn1, s1);
   bt = make_big_time (&date, &time, i1);
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d   ",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds, bt.dst_on);

   if (valid_big_time (&bt))
      printf ("Yes\n");
   else
      printf ("No\n");
         
   return;   
}

/* Auxiliary print routine for main () */

void print_5 (int y1, int m1, int d1, int h1, int mn1, int s1, 
              int i1, int w1, int n1)
{
   struct tm stm;

   stm.tm_year = y1;
   stm.tm_mon = m1;
   stm.tm_mday = d1;
   stm.tm_hour = h1;
   stm.tm_min = mn1;
   stm.tm_sec = s1;
   stm.tm_isdst = i1;
   stm.tm_wday = w1;
   stm.tm_yday = n1;
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d   %3d   %3d   ",
           stm.tm_year, stm.tm_mon, stm.tm_mday,
           stm.tm_hour, stm.tm_min, stm.tm_sec, stm.tm_isdst,
           stm.tm_wday, stm.tm_yday);

   if (valid_ansi_tm (&stm))
      printf ("Yes\n");
   else
      printf ("No\n");
      
   return;   
}

/* Auxiliary print routine for main () */

void print_6 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1)
{
   struct tm stm;
   struct BIG_TIME bt;

   stm.tm_year = y1;
   stm.tm_mon = m1;
   stm.tm_mday = d1;
   stm.tm_hour = h1;
   stm.tm_min = mn1;
   stm.tm_sec = s1;
   stm.tm_isdst = i1;
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d\n",
           stm.tm_year, stm.tm_mon, stm.tm_mday,
           stm.tm_hour, stm.tm_min, stm.tm_sec, stm.tm_isdst);
   bt = tm_to_big_time (&stm);
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d\n",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds, bt.dst_on);   
         
   return;   
}

/* Auxiliary print routine for main () */

void print_7 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1)
{
   struct DATE_INFO date, date2;
   struct TIME_INFO time;
   struct BIG_TIME bt;

   date = make_date (y1, m1, d1);
   time = make_time (h1, mn1, s1);
   bt = make_big_time (&date, &time, i1);
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d\n",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds, bt.dst_on);
   date2 = big_time_to_date (&bt);
   printf ("%6d   %2d   %2d\n\n", date2.year, date2.month, date2.day);

   return;   
}

/* Auxiliary print routine for main () */

void print_8 (int y1, int m1, int d1, int h1, int mn1, int s1, int i1)
{
   char *blank = " ";
   struct DATE_INFO date;
   struct TIME_INFO time, time2;
   struct BIG_TIME bt;

   date = make_date (y1, m1, d1);
   time = make_time (h1, mn1, s1);
   bt = make_big_time (&date, &time, i1);
   printf ("%6d   %2d   %2d   %2d   %2d   %2d   %3d\n",
           bt.date.year, bt.date.month, bt.date.day,
           bt.time.hours, bt.time.minutes, bt.time.seconds, bt.dst_on);
   time2 = big_time_to_time (&bt);
   printf ("%6s   %2s   %2s   %2d   %2d   %2d\n", blank, blank, blank,
           time2.hours, time2.minutes, time2.seconds);

   return;   
}

/* make_bt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Routine creates a BIG_TIME data structure from individual
   components.
   
   INPUTS:
   1. date, pointer to DATE_INFO structure containing date to be
      used in creating the composite BIG_TIME structure.
   2. time, pointer to TIME_INFO structure containing time to be
      used in creating the composite BIG_TIME structure.   
   3. dst_on, type int, an indicator for Daylight Savings Time, with
      values:
      
      0 = DST is NOT in use with this date
      1 = DST IS in use with this date    
         
   OUTPUTS:
   1. Returned by routine, a BIG_TIME structure containing the
      date, time and DST indicator for the date.
         
   NOTES:
   1. This routine does not validate the inputs. Use the function
      'valid_big_time ()' in this series to validate the components
      of a BIG_TIME structure.
*/

/*
#include "big_time.h"
*/

struct BIG_TIME make_big_time (struct DATE_INFO *date, 
                               struct TIME_INFO *time, int dst_on)
{
   struct BIG_TIME bt;
   
   bt.date.year = date->year;
   bt.date.month = date->month;
   bt.date.day = date->day;
   bt.time.hours = time->hours;
   bt.time.minutes = time->minutes;
   bt.time.seconds = time->seconds;
   bt.dst_on = dst_on;
   
   return (bt);
}

/* bt2anstm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts an SCDTL 'BIG_TIME' structure to its equivalent
   ANSI C 'tm' structure.

   INPUTS:
   1. bt, pointer to a BIG_TIME structure containing the date and time
      to be converted to an equivalent ANSI C 'tm' structure.
         
   OUTPUTS:
   1. Returned by routine, an ANSI C 'tm' structure containing the
      equivalent date and time information in the input BIG_TIME 
      structure.
      
   NOTES:
   1. The variable 'tm_mon' carries the month as the number of months 
      since January, giving a range of 0 - 11, not 1 - 12. The value
      of this variable is therefore offset by 1 from the normal calendric
      month number.
      
   2. The variable 'tm_year' carries the year as an offset from 1900.
      Therefore, years less than -30867 in SCDTL may not be represented
      meaningfully in a 'tm' structure, assuming a 16-bit signed integer. 
      Several compilers do not implement the value of -32768 properly,
      so the value -32767 is chosen as the last 'safe' negative value in
      two's complement arithmetic for a 16-bit integer. Hence, -32767+1900,
      or -30867, is the smallest SCDTL year which can be assumed to produce
      a 'safely' converted year in the 'tm' structure. Smaller values of
      'bt->date.year' are converted to -32767.
   
   3. The variable 'tm_yday' carries the day of the year (DOY) as the 
      number of days since 1 January, hence the range is 0 to 365, and
      the value is offset by 1 from the actual DOY, or day number.
*/

#include <time.h>
#include "scdtl_2.h"
/*
#include "big_time.h"
*/

struct tm big_time_to_tm (struct BIG_TIME *bt)
{
   double jd;
   struct tm stm;
   
   stm.tm_sec = bt->time.seconds;
   stm.tm_min = bt->time.minutes;
   stm.tm_hour = bt->time.hours;
   stm.tm_mday = bt->date.day;
   stm.tm_mon = (bt->date.month) - 1;
   
   if (bt->date.year < -30867)
      stm.tm_year = -32767;
   else
      stm.tm_year = (bt->date.year) - 1900;
      
   jd = date_to_JD0 (&(bt->date));
   stm.tm_wday = day_of_week_index_JD0 (jd);
   stm.tm_yday = date_to_day_number (&(bt->date)) - 1;
   stm.tm_isdst = bt->dst_on;
 
   return (stm);  
}

/* anstm2bt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts an ANSI C 'tm' structure  to its equivalent SCDTL 
   'BIG_TIME' structure.

   INPUTS:
   1. ptm, pointer to a 'tm' structure, containing the unitized date and
      time information which is to be converted to its corresponding
      BIG_TIME structure in SCDTL.
      
   OUTPUTS:
   1. Returned by routine, a BIG_TIME structure containing the equivalent
      date and time information in the input 'tm' structure.
      
   NOTES:
   1. This routine performs validations and corrections on the inputs,
      to prevent the entry of out-of-range data into SCDTL functions 
      from 'tm' structures. Specifically:
      
      1.1. The 'tm' structure carries the year as an offset from 1900.
           The intent of this convention is to allow a system to carry
           'small' integers, assumed to represent system dates. When
           ported to SCDTL, however, these values must be assumed to be
           calendar integer years with a 1900 year offset. Hence, the
           'tm_year' can represent years as large as 32767+1900 = 34667,
           in a 16-bit integer representation. Such a year can be valid
           in the 'tm' structure, but is out-of-range in SCDTL. Therefore,
           'tm_year' is tested against 32767-1900 = 30867, and is set to
           the maximum allowable 32767 if this value is exceeded. No
           warning is issued in this case.
           
      1.2. Month is tested for the range 1 - 12. Values less than 1 are
           set to 1, and values greater than 12 are set to 12.
           
      1.3. Day is tested for the range of 1 to maxday, where 'maxday' is
           the last day of the month for the given year and month. Values
           less than 1 are set to 1, and values greater than maxday are
           set to maxday. 
           
      1.4. Hours are tested for the range of 0 - 23. Values less than 0
          are set to 0, and values greater than 23 are set to 23. That is,
          the SCDTL 24-hour clock is enforced.
      
      1.5. Minutes are tested for the range of 0 - 59. Values less than 0
          are set to 0, and values greater than 59 are set to 59.
      
      1.6. Seconds are tested for the range of 0 - 59. Values less than 0
          are set to 0, and values greater than 59 are set to 59. 
          
          NOTE that values of 60 or 61 are VALID in the 'tm' structure, 
          where they represent 'leap seconds', but are strictly excluded 
          from SCDTL, and are converted into values of '59'.
      
      1.7. Any positive values for 'tm_isdst' are converted to a value of '1'
           for the BIG_TIME structure. Values of zero are converted to '0'.
           Negative values, which represent a 'data unknown' situation in
           the 'tm' structure are converted to '0'. The argument for this 
           conversion strategy is epistemological. Negative values for
           'tm_isdst' indicate either a "don't care" or a "don't know" 
           situation. In neither case is it desirable to perform a DST 
           adjustment to the indicated time, since the datum indicates
           either that DST is irrelevant or that the time values are 
           dirty data. Setting the SCDTL DST indicator to '0' indicates
           that DST adjustments to the time are not required.
*/

#include <time.h>
#include "scdtl_2.h"
/*
#include "big_time.h"
*/

struct BIG_TIME tm_to_big_time (struct tm *ptm)
{
   int yr, maxday;
   struct BIG_TIME bt;
   
   yr = ptm->tm_year;
   
   if (yr > 30867)
      bt.date.year = 32767;
   else
      bt.date.year = yr + 1900;
      
   bt.date.month = ptm->tm_mon + 1;
   
   if (bt.date.month > 12)
      bt.date.month = 12;
   
   if (bt.date.month < 1)
      bt.date.month = 1;
   
   bt.date.day = ptm->tm_mday;
   maxday = days_in_month_for_year (bt.date.year, bt.date.month);
   
   if (bt.date.day > maxday)
      bt.date.day = maxday;
   
   if (bt.date.day < 1)
      bt.date.day = 1;
   
   bt.time.hours = ptm->tm_hour;
   
   if (bt.time.hours > 23)
      bt.time.hours = 23;
   
   if (bt.time.hours < 0)
      bt.time.hours = 0;
   
   bt.time.minutes = ptm->tm_min;
   
   if (bt.time.minutes > 59)
      bt.time.minutes = 59;
   
   if (bt.time.minutes < 0)
      bt.time.minutes = 0;
   
   bt.time.seconds = ptm->tm_sec;
   
   if (bt.time.seconds > 59)
      bt.time.seconds = 59;
   
   if (bt.time.seconds < 0)
      bt.time.seconds = 0;
   
   bt.dst_on = ptm->tm_isdst;
 
   if (bt.dst_on > 0)
      bt.dst_on = 1;
   else
      bt.dst_on = 0;
         
   return (bt);  
}

/* bt2date.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   This routine extracts and returns the 'date' portion of a BIG_TIME
   structure, used to communicate with ANSI C functions.

   INPUTS:
   1. bt, pointer to a BIG_TIME structure, containing the DATE_INFO
      time desired.
         
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure representing the date
      contained in the BIG_TIME structure input.
      
   NOTES:
   1. This routine extracts the date from the BIG_TIME structure. It does
      not validate it. Use the 'valid_date_gregorian ()' or the 
      'valid_date _julian ()' routines to validate DATE_INFO structures 
      in SCDTL. Use the 'valid_big_time ()' routine to validate BIG_TIME 
      structures.   
   
*/

#include "dateinfo.h"
/*
#include "big_time.h"
*/

struct DATE_INFO big_time_to_date (struct BIG_TIME *bt)
{
   struct DATE_INFO date;
   
   date.year = bt->date.year;
   date.month = bt->date.month;
   date.day = bt->date.day;
   
   return (date);
}

/* bt2time.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   This routine extracts and returns the 'time' portion of a BIG_TIME
   structure, used to communicate with ANSI C functions.
   
   INPUTS:
   1. bt, pointer to a BIG_TIME structure, containing the TIME_INFO
      time desired.
         
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure representing the time
      contained in the BIG_TIME structure input.
      
   NOTES:
   1. This routine extracts the time from the BIG_TIME structure. It does
      not validate it. Use the 'valid_time_24 ()' routine to validate
      TIME_INFO structures in SCDTL. Use the 'valid_big_time ()' routine
      to validate BIG_TIME structures.
*/

#include "timeinfo.h"
/*
#include "big_time.h"
*/

struct TIME_INFO big_time_to_time (struct BIG_TIME *bt)
{
   struct TIME_INFO time;
   
   time.hours = bt->time.hours;
   time.minutes = bt->time.minutes;
   time.seconds = bt->time.seconds;
   
   return (time);
}

/* val_bt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether the various parts of an SCDTL BIG_TIME structure
   are valid, by the rules adopted for each constituent part.

   INPUTS:
   1. bt, pointer to a BIG_TIME structure.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator with the following 
      possible values:
      
      0 = at least one of the variables in the components of 'bt' is 
          invalid.
      1 = all of the variables of the components of 'bt' are valid.
      
   NOTES:
   1. To validate the 'time' portion of 'bt', this routine uses the 
      routine 'valid_time_24 ()'.
      
   2. To validate the 'date' portion of 'bt', this routine uses the
      routines 'valid_date_julian ()' and 'valid_date_gregorian ()'.
      This routine enforces the same strict validation rules used
      in these two routines. The last valid Julian date is 04 OCT 1582.
      The first valid Gregorian date is 15 OCT 1582.
      
   3. The 'dst_on' portion of 'bt' is validated for values '0' and '1'.   
*/

#include "scdtl_2.h"
/*
#include "big_time.h"
*/

int valid_big_time (struct BIG_TIME *bt)
{
   int y, m, d;
   struct DATE_INFO dt;

   if (bt->dst_on < 0)
      return (0);
      
   if (bt->dst_on > 1)
      return (0);   
   
   if (!valid_time_24 (&(bt->time)))
      return (0);

/* At this point, validation depends upon the date */

   y = bt->date.year;
   m = bt->date.month;
   d = bt->date.day;
   
   dt.year = y;
   dt.month = m;
   dt.day = d;
   
   if (y < 1582)
      return (valid_date_julian (&dt));
      
   if (y > 1582)
      return (valid_date_gregorian (&dt));
   
/* Year = 1582 */
         
   if (m < 10)
      return (valid_date_julian (&dt));
      
   if (m > 10)
      return (valid_date_gregorian (&dt));

/* Month is OCT 1582 */

   if (d < 5)
      return (valid_date_julian (&dt));

   if (d > 14)
      return (valid_date_gregorian (&dt));

/* Day is in range 05 OCT 1582 to 14 OCT 1582, all invalid dates */
   
   return (0);
}

/* valanstm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether the various parts of a minimum ANSI C 'tm' 
   structure are valid, by the rules adopted for each constituent part.

   INPUTS:
   1. ptm, pointer to a 'tm' structure.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator with the following 
      possible values:
      
      0 = at least one of the variables in the components of 'ptm' is 
          invalid.
      1 = all of the variables of the components of 'ptm' are valid.
      
   NOTES:
   1. Validation follows the guide lines for valid values for a minimum 
      'tm' structure outlined in section 7.12.1. of the ANSI standard,
      or see 'The Standard C Library', P.J. Plauger, page 416.

      Validations are implemented for the following variables:
      
      1.1. tm_sec   : 0 - 61.  
      1.2. tm_min   : 0 - 59.     
      1.3. tm_hour  : 0 - 23.        
      1.4. tm_mday  : 1 - 31. Note that the more restrictive SCDTL
           validation is not applied. The date of '31 February', e.g.,
           is valid by the ANSI C definition of 'tm', and permitted here.
      1.5. tm_mon   : 0 - 11.       
      1.6. tm_year  : none, any signed integer is valid.
      1.7. tm_wday  : 0 - 6.           
      1.8. tm_yday  : 0 - 365.
      1.9. tm_isdst : none, any signed integer is valid.
   
*/

#include <time.h>

int valid_ansi_tm (struct tm *ptm)
{
   if ((ptm->tm_sec < 0) || (ptm->tm_sec > 61))
      return (0);
      
   if ((ptm->tm_min < 0) || (ptm->tm_min > 59))
      return (0);   
      
   if ((ptm->tm_hour < 0) || (ptm->tm_hour > 23))
      return (0);
 
   if ((ptm->tm_mday < 1) || (ptm->tm_mday > 31))
      return (0);
 
   if ((ptm->tm_mon < 0) || (ptm->tm_mon > 11))
      return (0);

   if ((ptm->tm_wday < 0) || (ptm->tm_wday > 6))
      return (0);

   if ((ptm->tm_yday < 0) || (ptm->tm_yday > 365))
      return (0);
      
   return (1);   
}

/* bt_eq.c

   Routine determines whether two BIG_TIME structures are equal.
   
   INPUTS:
   1. bt1, pointer to first BIG_TIME structure to be compared.
   2. bt2, pointer to second BIG_TIME structure to be compared.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the two
      BIG_TIME structures are equal, in all of their respective components,
      with the following values:
      
      0 = one or more components are not equal,
      1 = all components are equal.
      
   NOTES:
   1. The standard SCDTL functions for date and time inequality are used.
*/

#include "scdtl_5.h"
/* 
#include "big_time.h" 
*/

int big_time_equal (struct BIG_TIME *bt1, struct BIG_TIME *bt2)
{
   if (bt1->dst_on != bt2->dst_on)
      return (0);
      
   if (date_not_equal (&(bt1->date), &(bt2->date)))
      return (0);
      
   if (time_not_equal (&(bt1->time), &(bt2->time)))
      return (0);
      
   return (1);         
}
