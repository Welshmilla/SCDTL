/* dtlt_183.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of the 'same_day_N_months_after ()' routine.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

struct DATE_INFO same_day_N_months_after (struct DATE_INFO *today, int n);

void print_util_1 (int y, int m, int d, int n);
void print_util_2 (void);

void main (void)
{
   int i;
   
   printf ("Test of same_day_N_months_after () routine.\n");
   printf ("\nTest 1. Julian/Gregorian boundary.\n");
   print_util_2 ();
   print_util_1 (1582, 1, 31, 0);
   print_util_1 (1582, 1, 31, 1);
   print_util_1 (1582, 1, 31, 2);
   print_util_1 (1582, 1, 31, 3);
   print_util_1 (1582, 1, 31, 4);
   print_util_1 (1582, 1, 31, 5);
   print_util_1 (1582, 1, 31, 6);
   print_util_1 (1582, 1, 31, 7);
   print_util_1 (1582, 1, 31, 8);
   print_util_1 (1582, 1, 31, 9);
   print_util_1 (1582, 1, 31, 10);
   print_util_1 (1582, 1, 31, 11);
   print_util_1 (1582, 1, 31, 12);
   
   printf ("\nTest 2. Gregorian leap years and exceptions.\n");
   print_util_2 ();
   print_util_1 (1596, 2, 29, 12);
   print_util_1 (1596, 2, 29, 24);
   print_util_1 (1596, 2, 29, 36);
   print_util_1 (1596, 2, 29, 48);
   print_util_1 (1596, 2, 29, 60);
   print_util_1 (1596, 2, 29, 120);
   print_util_1 (1596, 2, 29, 240);
   print_util_1 (1596, 2, 29, 360);
   print_util_1 (1596, 2, 29, 600);
   print_util_1 (1596, 2, 29, 1200);
   print_util_1 (1596, 2, 29, 1248);
   print_util_1 (1596, 2, 29, 2448);
   print_util_1 (1596, 2, 29, 3648);
   print_util_1 (1596, 2, 29, 4848);
   
   printf ("\nTest 3. Julian leap years.\n");
   print_util_2 ();
   print_util_1 (1096, 2, 29, 12);
   print_util_1 (1096, 2, 29, 24);
   print_util_1 (1096, 2, 29, 36);
   print_util_1 (1096, 2, 29, 48);
   print_util_1 (1096, 2, 29, 60);
   print_util_1 (1096, 2, 29, 120);
   print_util_1 (1096, 2, 29, 240);
   print_util_1 (1096, 2, 29, 360);
   print_util_1 (1096, 2, 29, 600);
   print_util_1 (1096, 2, 29, 1200);
   print_util_1 (1096, 2, 29, 1248);
   print_util_1 (1096, 2, 29, 2448);
   print_util_1 (1096, 2, 29, 3648);
   print_util_1 (1096, 2, 29, 4848);
   
   printf ("\nTest 4. All months and year wrapping.\n");
   print_util_2 ();
   print_util_1 (1900, 1, 1, 0);
   print_util_1 (1900, 1, 1, 1);
   print_util_1 (1900, 2, 1, 1);
   print_util_1 (1900, 3, 1, 1);   
   print_util_1 (1900, 4, 1, 1);
   print_util_1 (1900, 5, 1, 1);   
   print_util_1 (1900, 6, 1, 1);
   print_util_1 (1900, 7, 1, 1);
   print_util_1 (1900, 8, 1, 1);
   print_util_1 (1900, 9, 1, 1);
   print_util_1 (1900, 10, 1, 1);
   print_util_1 (1900, 11, 1, 1);
   print_util_1 (1900, 12, 1, 1);
   
   printf ("\nTest 5. All days in one month.\n");
   print_util_2 ();
   
   for (i = 1; i < 32; i++)
       print_util_1 (1811, 3, i, 1);
       
   printf ("\nTest 6. All days in OCT 1582 as output.\n");
   print_util_2 ();
   
   for (i = 1; i < 32; i++)
       print_util_1 (1582, 8, i, 2);
       
   printf ("\nTest 7. All days in OCT 1582 as input.\n");
   print_util_2 ();
   
   for (i = 1; i < 32; i++)
       print_util_1 (1582, 10, i, 2);    

   printf ("\nTest 8. Error values.\n");
   print_util_2 ();
   print_util_1 (1700, 1, 1, -1);
   print_util_1 (1700, -1, 1, 1);
   print_util_1 (1700, 1, -1, 1);
   print_util_1 (1700, 2, 29, 1);
   print_util_1 (1700, 12, 32, 1);
   
   printf ("\nTest 7. Maximum N value.\n");
   print_util_2 ();
   print_util_1 (-731, 5, 31, 32767);
   
   printf ("\nEnd of 'same_day_N_months_after ()' routine tests.\n");
   
   return;
}

void print_util_1 (int y, int m, int d, int n)
{
   struct DATE_INFO date1, date2;
   
   date1.year = y;
   date1.month = m;
   date1.day = d;
 
   date2 = same_day_N_months_after (&date1, n);
   
   printf ("%5d %5d %3d   %6d   %5d %5d %3d\n", y, m, d, n, 
           date2.year, date2.month, date2.day);
   
   return;
}

void print_util_2 (void)
{
   printf ("- Input Date  -     N      - Output Date -\n");
   printf ("Year  Month Day   Months   Year  Month Day\n");
   printf ("----- ----- ---   ------   ----- ----- ---\n\n");
   
   return;
}

/* smdynmoa.c

   This routine returns the date which is 'N' calendar months later
   than a given input date. 
   
   INPUTS:
   1. today, a pointer to a DATE_INFO structure containing the input date.
   2. n, type int, the number of months to advance the date. Valid values
      are 0 <= n <= INT_MAX.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date 'N'
      calendar months after the input date contained in 'today'.
      
   NOTES:
   1. The routine returns {0, 0, 0} for 'N' less than zero. The routine
      returns {0, 0, 0} for dates which are invalid in both the Gregorian
      and Julian calendars.

   2. For most dates, the output date is the same day, 'N' months later. 
      If the output month is shorter than the input month, then the
      output date is truncated to the maximum length of the output
      month. E.g., if 'today' is 31 JAN 1997, and 'N' = 1, then the 
      routine returns 28 FEB 1997.
      
   3. The routine adjusts for years, as well as months.
   
   4. The month of OCT 1582 is a special case, since the Gregorian reform
      removed 10 days from it The days 5 OCT 1582 through 14 OCT 1582 do 
      not exist in the Gregorian calendar. These dates are intercepted on
      input as invalid dates, and return {0, 0, 0}. On output, these dates
      are all set to 15 OCT 1582, the first available valid date.
*/

#include "scdtl_2.h"

struct DATE_INFO same_day_N_months_after (struct DATE_INFO *today, int n)
{
   int dt, mt, yt, dn, mn, yn, dmax;
   long mtn, mtn1, ql;
   struct DATE_INFO next;
   
   next = make_date (0, 0, 0);
   
   if (n < 0)
      return (next);

   if (!valid_date_gregorian (today))
      {
      if (!valid_date_julian (today))
         return (next);
      }

   dt = today->day;
   mt = today->month;
   yt = today->year;

   mtn = (long) mt + (long) n;
   mn = (int) (mtn % 12L);
   
   if (mn == 0)
      mn = 12;

   mtn1 = (mtn - 1L);
   ql = mtn1 / 12L;
   ql += (long) yt;
   
   if (ql > 32767L)
      ql = 32767L;
         
   yn = (int) ql;
   
   dn = dt;
   dmax = days_in_month_for_year (yn, mn);

/* Reverse the effect of the special case of OCT 1582 - has 21 days,
   but the last counting DOM is still 31. */
 
   if ((yn == 1582) && (mn == 10))
      dmax = 31;
      
   if (dn > dmax)
      dn = dmax;
         
   next = make_date (yn, mn, dn);

/* On output, set 5->14 OCT 1582 to 15 OCT 1582. */

   if (next.year == 1582)
      {
      if (next.month == 10)
         {
         if ((next.day > 4) && (next.day < 15))
            next.day = 15;
         }
      }
   
   return (next);   
}
