/* dtlt_161.c
   
   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of ANSI C date/time functions and their relationships
   with corresponding SCDTL functions.
   
*/

#include <stdio.h>
#include <string.h>
#include <time.h>

void print_1 (int y, int m, int d, int h, int dst);

void main (void)
{ 
   char buff [81];
   char *dash_10 = "----------";
   char *dash_24 = "------------------------";
   int i;
   int ytab [3] = {94, 78, 90};  /* 1994, 1978, 1990 for Test 3 */
   struct tm stm;
   struct tm *stm_ptr;
   time_t tt1;

   stm_ptr = &stm;
   
   printf ("Test 1. The strftime () function - day of week.\n");
   printf ("     Date         DOW   Day of Week\n");
   printf ("---------------   ---   -----------\n\n");

/* Start with 'stm' set to 02 JAN 1994, a Sunday. */

   stm.tm_sec = 0;
   stm.tm_min = 0;
   stm.tm_hour = 12;
   stm.tm_mon = 0;
   stm.tm_year = 94;
   stm.tm_isdst = 0;
   
/* 
    The function 'mktime' builds a 'time_t', and also fills in 'tm_wday' 
    and 'tm_yday' in 'stm'. 
*/

   for (stm.tm_mday = 2; stm.tm_mday < 9; stm.tm_mday++)
       {
       tt1 = mktime (&stm);
       strftime (buff, sizeof (buff), "%x   %a   %A", &stm);
       printf ("%s\n", buff);
       }
       
   printf ("\nTest 2. The strftime () function - month.\n");
   printf ("     Date         Mo.   Month Name\n");
   printf ("---------------   ---   -----------\n\n");
   
/* Start with 'stm' set to 02 JAN 1994, a Sunday. */

   stm.tm_mday = 1;
   stm.tm_year = 94;
   
   for (stm.tm_mon = 0; stm.tm_mon < 12; stm.tm_mon++)
       {
       tt1 = mktime (&stm);
       strftime (buff, sizeof (buff), "%x   %b   %B", &stm);
       printf ("%s\n", buff);
       }

/* There are 2 considerations for the idea of a 'week number'.

   1. Weeks do not coincide with years, since neither 365 modulo 7, 
      nor 366 modulo 7, equals 0. 
   
   2. The 'week number' identifies the week as a unit, to which all 
      member days are assigned the same week number.
      
   The consequence of these 2 considerations is that days early in 
   January of a given year may have a week number of 52 or 53, since
   they are part of the last week of the preceding year. Likewise, days
   late in December may have a week number of 1, since they are part of 
   the first week of the following year. The numbers 1, 52 and 53 are
   simply the ordinal numbers of the weeks, in this discussion.

   The year 1994 starts with a Saturday. Hence, for a rule which defines
   the first day of the week as Sunday, this Saturday belongs to the week
   which precedes the week starting with the first Sunday of 1994, and 
   therefore should be assigned a week number which reflects the fact that 
   it is part of the week which begins on Sunday, 26 DEC 1993.
   
   In ANSI C, this does not happen.
   
   The week number assignment code takes the year, not the week, as the
   controlling unit, and counts any fraction of a week, even one day, as
   a week, belonging to the calendar year in which it occurs. The use of 
   these 'fractional weeks' enormously simplifies the week number 
   assignment code, but actually causes the days within a single week
   to be assigned different week numbers. In effect, the YEAR controls
   the beginning and ending of the week, and the week number, regardless 
   of the day of the week stated to be the first day of the week. 
   
   Correct assignment of week number is considerably more complex than
   that used by 'strftime ()'. See the code for the routine in the 'ISO'
   series, 'iso_week_number ()', for an example.
*/   
       
   printf ("\nTest 3. The strftime () function - week number.\n");
   printf ("                  Su   Mo\n");
   printf ("     Date         Wk   Wk\n");
   printf ("---------------   --   --\n\n");
   
/* 
   Use 3 sample years. 1. 01 JAN 1994 = Saturday 
                       2. 01 JAN 1978 = Sunday
                       3. 01 JAN 1990 = Monday
*/

   stm.tm_mon = 0;

   for (i = 0; i < 3; i++)
        {
        stm.tm_year = ytab [i];
   
        for (stm.tm_mday = 1; stm.tm_mday < 9; stm.tm_mday++)
            {
            tt1 = mktime (&stm);
            strftime (buff, sizeof (buff), "%x   %U   %W", &stm);
            printf ("%s\n", buff);
            }
            
        printf ("\n");    
        }

/* 
   Notice that the "%c" conversion specifier for 'strftime ()' formats like
   'asctime ()', by placing a newline ('\n') character at the end of the
   line, in effect automatically assuming that the receiving buffer area 
   is going to be printed immediately, and that no other characters will 
   follow on the line. For any application that needs to control the print
   position of the date/time, this assumption must be defeated. Over-writing
   the penultimate position of the buffer with a space or null accomplishes
   this task.
   
   The 'time_t' type is simply required to be an 'arithmetic' type by 
   ANSI C. In most systems, this is implemented as a 'type long', hence
   it is signed. This type is frequently a 32-bit integer, so its maximum
   positive value is 2,147,483,647. Functions which cannot return a
   legitimate value return a typecast '-1'. Overflow is one of these 
   conditions. As shown in this demonstration, overflow of 'time_t' occurs 
   outside the range of 'type long'. In years, this value is calculated as:
   2147483647 seconds / (86400 seconds / day) = 24855.13 days, and 24855.13 
   days / (365.2422 days / average tropical year) = 68.05 years. Given the 
   offset system for 'tm_year', we would thus expect to see a problem with 
   range around the year 1970 + 68.05 = 2038.05 (i.e., right after the 
   beginning of the year A.D. 2038), assuming a UNIX-type system with an 
   epoch for 'time ()' of 1 January 1970. 
   
   The flip side of this problem may or may not occur with negative numbers,
   depending upon the implementation chosen. The 'mktime ()' function may
   return '-1' for dates prior to the system epoch, in which case the
   resulting 'time_t' is not useful for further processing. If the 
   implementation allows 'mktime ()' to return 'time_t' with a negative
   value, then the consideration of range still applies, and the 68.05 year
   limit will apply. Again, assuming a UNIX-type system with an epoch of
   1 January 1970, the range will be exceeded by negative overflow around
   the year 1970 - 68.05 = 1901.95 (i.e., just before the beginning of the
   year A.D. 1902). The compilers used for this test all returned '-1'
   for dates prior to 1 January 1970.
*/   

   printf ("\nTest 4. Pushing mktime () and time_t.\n");
   printf ("      Date/time              time_t          Equivalent time\n");
   printf ("%s   %s   %s\n\n", dash_24, dash_10, dash_24);
   
   stm.tm_sec = 0;
   stm.tm_min = 0;
   stm.tm_hour = 0;
   stm.tm_mday = 1;
   stm.tm_mon = 0;
   stm.tm_isdst = 0;

   for (stm.tm_year = 70; stm.tm_year < 81; stm.tm_year++)
       {
       tt1 = mktime (&stm);
       strftime (buff, sizeof (buff), "%c", &stm);
       buff [strlen (buff)] = '\0';
       stm_ptr = localtime (&tt1);
       printf ("%20s   %10lld   %s", buff, tt1, asctime (stm_ptr));
       }

   printf ("\n");
          
   for (stm.tm_year = 130; stm.tm_year < 141; stm.tm_year++)
       {
       tt1 = mktime (&stm);
       strftime (buff, sizeof (buff), "%c", &stm);
       buff [strlen (buff)] = '\0';
       stm_ptr = localtime (&tt1);
       printf ("%20s   %10lld   %s", buff, tt1, asctime (stm_ptr));
       }
       
   printf ("\n");        

   for (stm.tm_year = 70; stm.tm_year > 60; stm.tm_year--)
       {
       tt1 = mktime (&stm);
       strftime (buff, sizeof (buff), "%c", &stm);
       buff [strlen (buff)] = '\0';
       stm_ptr = localtime (&tt1);

       if (stm_ptr == NULL)
           printf ("%20s   %10lld\n", buff, tt1);
       else
           printf("%20s   %10lld   %s", buff, tt1, asctime(stm_ptr));
       }

   printf ("\n");

   for (stm.tm_year = 10; stm.tm_year > -1; stm.tm_year--)
       {
       tt1 = mktime (&stm);
       strftime (buff, sizeof (buff), "%c", &stm);
       buff [strlen (buff)] = '\0';
       stm_ptr = localtime (&tt1);

       if (stm_ptr == NULL)
           printf ("%20s   %10lld\n", buff, tt1);
       else
           printf("%20s   %10lld   %s", buff, tt1, asctime(stm_ptr));
       }

/* 
   A look at the production of GMT and the associated time zone information.
   While each implementation should provide a means of setting the time zone,
   typically using environment variables or other 'hidden' means, the set of
   date/time functions provided in ANSI C does not provide a means of directly
   controlling the time zone. Provided that the environment variables (or
   other means of implementation) have not been altered, and provided that
   'EST' is not the correct time zone, this test reveals the limitation by
   displaying the default time zone designator of 'EST'.
   
*/
 
   printf ("\nTest 5. GMT and time zone in ANSI C.\n\n");
   tt1 = time (NULL);
   stm_ptr = gmtime (&tt1);
   printf ("GMT   time : %s\n", asctime (stm_ptr));
   stm_ptr = localtime (&tt1);
   printf ("Local time : %s\n", asctime (stm_ptr));
   strftime (buff, sizeof (buff), "%Z", &stm);
   printf ("Time zone  : %s\n", buff);
   
/*
   The rules governing Daylight Savings Time (DST) are also 'hidden'
   within the implementation. These rules vary considerably with geography
   and history. Many countries do not use it. Among those that do, the rule
   varies. 
   
   Within the U.S., the start and stop dates for DST have been repeatedly 
   re-defined. Not all states within the U.S. recognize, or use, DST. 
   Historically, 'War Time' is functionally equivalent to DST, and moves the
   matter back to the decade of the 1940's. Any DST rules MUST be defined
   for the locale(s) which are relevant to a given application. There is no
   blanket, or generic, set of 'DST rules' which apply to all places. This
   test considers several sample dates which are significant in a correct
   rule set for the U.S.A.
   
   A summary of the relevant legislation follows here. The 'Uniform Time
   Act' of 1966 is the primary legislation which defines time zones and
   DST in the U.S. This act took effect in 1967, and declared that all
   states, the District of Columbia and U.S. possessions were to observe
   DST beginning 2 a.m. on the last Sunday in April and ending at 2 a.m.
   on the last Sunday in October. Provisions in the bill allowed any state 
   to exempt itself, and a 1972 amendment to the bill addressed the matter
   of states split by time zones, authorizing them to consider that fact in
   the matter of exemption. States immediately began bailing out. By 1993, 
   Arizona, Hawaii, Puerto Rico, the Virgin Islands, American Samoa and 
   part of Indiana were all exempt.
   
   In 1974, Congress, faced with the need to make effective and prompt
   decisions regarding the emerging 'energy crisis', decided to posture
   and mandate instead. The nation was placed on a year-around continuous
   DST system for a two-year period, beginning 6 January 1974 and ending
   26 October 1975. An additional bill, signed in October 1974, restored
   Standard Time (ST) from the last Sunday in October 1974 to the last
   Sunday in February 1975. At the end of 1975, Congress then failed to
   act at all, returning the U.S. to the 1967 system.
   
   On 8 July 1986, President Reagan signed legislation moving the start
   of DST from the last Sunday to the first Sunday in April. The end of
   DST was left untouched. This law took effect in 1987.

   Note that this test does not state that ANSI C is incapable of returning
   correct DST values. Rather, it states that a single rule set, as 
   implemented, cannot possibly be correct for all places and times.
   
   The normative DST values reflect those which would be in place for
   MOST, but by no means all, locations in the U.S. during the test period 
   of 1970-1992.
*/   
   
   printf ("\nTest 6. Daylight Savings Time (DST) rules in ANSI C.\n\n");
   printf ("-- Date --        DST     DST\n");
   printf ("Year Mo Da   Hr   Is    Should Be   Equal\n");
   printf ("---- -- --   --   ---   ---------   -----\n\n");

/* 
   Settings for 'stm' for these tests follow these rules:

   tm_sec = 0; any value since this unit is not relevant.
   tm_min = 0; ditto.
   tm_min = 1 or 4; 1 a.m. is 1 hour prior to the conversion hour of 2 a.m.
            to 3 a.m.; 4 a.m. is 1 hour after, so the test hours should
            be safely within the correct 
   tm_mday = the relevant day of the month;
   tm_mon = OCT for end date. Mostly APR for start date, but 1974-75 use
            JAN and FEB.
   tm_year = the relevant year.
   tm_isdst = -1; this setting causes 'mktime ()' to use the DST rules to
                  set this variable.
*/   

/* 1970 is 1st year after 1967 likely to be handled correctly by mktime () */
   print_1 (1970,  4, 26, 1, 0);   /* last Sunday in APR, 1 a.m., OFF */
   print_1 (1970,  4, 26, 4, 1);   /* last Sunday in APR, 4 a.m., ON  */
   print_1 (1970, 10, 25, 1, 1);   /* last Sunday in OCT, 1 a.m., ON  */
   print_1 (1970, 10, 25, 4, 0);   /* last Sunday in OCT, 4 a.m., OFF */
   
/* 1974 tests the Congressional change to year-around DST */   
   print_1 (1974,  1,  6, 1, 0);   /* 1st  Sunday in JAN, 1 a.m., OFF */
   print_1 (1974,  1,  6, 4, 1);   /* 1st  Sunday in JAN, 4 a.m., ON  */
   print_1 (1974, 10, 27, 1, 1);   /* last Sunday in OCT, 1 a.m., ON  */
   print_1 (1974, 10, 27, 4, 0);   /* last Sunday in OCT, 4 a.m., OFF */
   
/* 1975 tests the correction to 1974, switching to FEB 1975 */   
   print_1 (1975,  2, 23, 1, 0);   /* last Sunday in FEB, 1 a.m., OFF */
   print_1 (1975,  2, 23, 4, 1);   /* last Sunday in FEB, 4 a.m., ON  */
   print_1 (1975, 10, 26, 1, 1);   /* last Sunday in OCT, 1 a.m., ON  */
   print_1 (1975, 10, 26, 4, 0);   /* last Sunday in OCT, 4 a.m., OFF */
   
/* 1976 tests the restoration of the 1967 rule */   
   print_1 (1976,  4, 25, 1, 0);   /* last Sunday in APR, 1 a.m., OFF */
   print_1 (1976,  4, 25, 4, 1);   /* last Sunday in APR, 4 a.m., ON  */
   print_1 (1976, 10, 31, 1, 1);   /* last Sunday in OCT, 1 a.m., ON  */
   print_1 (1976, 10, 31, 4, 0);   /* last Sunday in OCT, 4 a.m., OFF */
 
/* 1987 tests the switch from last Sunday to first Sunday in April */   
   print_1 (1987,  4,  5, 1, 0);   /* 1st  Sunday in APR, 1 a.m., OFF */
   print_1 (1987,  4,  5, 4, 1);   /* 1st  Sunday in APR, 4 a.m., ON  */
   print_1 (1987, 10, 25, 1, 1);   /* last Sunday in OCT, 1 a.m., ON  */
   print_1 (1987, 10, 25, 4, 0);   /* last Sunday in OCT, 4 a.m., OFF */
   
/* 1992 is a typical recent year under the latest set of rules */   
   print_1 (1992,  4,  5, 1, 0);   /* 1st  Sunday in APR, 1 a.m., OFF */
   print_1 (1992,  4,  5, 4, 1);   /* 1st  Sunday in APR, 4 a.m., ON  */
   print_1 (1992, 10, 25, 1, 1);   /* last Sunday in OCT, 1 a.m., ON  */
   print_1 (1992, 10, 25, 4, 0);   /* last Sunday in OCT, 4 a.m., OFF */
         
   printf ("\nEnd of ANSI C date/time function tests.\n");
   
   return;
}

void print_1 (int y, int m, int d, int h, int dst)
{
   struct tm stm;
   time_t tt1;

   stm.tm_sec = 0;
   stm.tm_min = 0;
   stm.tm_hour = h;
   stm.tm_mday = d;
   stm.tm_mon = (m - 1);
   stm.tm_year = (y - 1900);
   stm.tm_isdst = -1;
      
   tt1 = mktime (&stm);

   printf ("%4d %2d %2d   %2d   %3d   %9d   ", 
           y, m, d, h, stm.tm_isdst, dst);
   
   if (stm.tm_isdst == dst)
      printf ("Yes\n");
   else
      printf ("No\n");
      
   return;      
}
