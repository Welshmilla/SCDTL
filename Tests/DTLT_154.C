/* dtlt_154.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Demonstration of a problem and its solution.
   
   The problem: An unidentified source provides the following rule:
   
   "To tell the day of the week of any date, take the last two figures 
   of the year, add a quarter of this disregarding the fraction;
   add the date of the month and to this add the figure in the following,
   one figure standing for each month: 3,6,6,2,4,0,2,5,1,3,6,1. Divide
   the sum by seven and the remainder will give the number of the day
   in the week, and when there is no remainder, the day will be Saturday."
   
   Question: Is this true? 
   Answer:   No, it is not true for 'any date'. 
   
   Question: Is it true for some dates? 
   Answer:   Yes.
   
   Question: For which dates is it true? 
   Answer:   The years 1800 - 1899, except leap years.
   
   Question: Can it be modified to be true for years 1900-1999?
   Answer:   Yes.
   
   Question: Can it be modified to be true for years 2000-2099?
   Answer:   Yes.
   
   Note that it is extremely unlikely that a rule of this simplicity 
   would be correct for 'any date'. Even Zeller's Congruence, which
   is valid only for Gregorian dates, is more complex.
   
   The rule proposes an indexing scheme for the day of week (DOW). The
   phrase 'number of the day of the week' would imply that '1' is intended
   to be Sunday, the traditional first day of the week. This deduction
   is confirmed, since a remainder of zero denotes Saturday. So, the rule 
   is:
   
   Index   DOW            Index (SCDTL equivalent)
   -----   ---            ------------------------
     
     1     Sunday           0
     2     Monday           1
     3     Tuesday          2
     4     Wednesday        3
     5     Thursday         4
     6     Friday           5
     0     Saturday         6

   The equivalent SCDTL index is obtained by subtracting 1 and converting
   -1 to 6 (or converting 0 to 7, and subtracting 1).

   The test sequence proceeds as follows:
   
   1. Does it work for 'any year'? Try the first of the month for the
      months in 1995. The bad news is, no, it does not. The good news
      is, there is a pattern to the errors. The predicted DOW is
      always 2 days later than the actual.
      
   2. Does it work for a leap year the same way? Try 1996. The bad news
      is, we have another kind of error. For January and February, the
      predicted DOW is 3 days later, not 2. The good news is, this error
      is really predictable - it occurs in January and February, the
      time period between the beginning of the calendar year and the
      intercalary day at the end of the 'computational' year. 'Julian' 
      type calendar algorithms often display this pattern.
      
   3. Let's think for a moment. What do we know? There is a pattern to
      the errors, so the rule is not just gibberish. On the other hand, 
      it is ALWAYS wrong for the dates tested, and we can assume that
      whoever produced the rule would have tested it to at least SOME
      degree. This suggests that the rule works for some other time period
      than the one we are using, and is being used outside its range of
      validity. 
      
      Since the text claims that the rule is valid for 'any date', we
      can believe that the time period of validity must be fairly large,
      and is probably a century. For someone living in the middle of a 
      century, that century pretty well constitutes all the dates there
      are. Ruling out the possibility that the rule was somehow sent 
      from the future, we might believe that the rule could have been
      true in the PAST, but is not valid now. Let's drop back one century,
      and try 1895. Bingo. Now we have found dates for which the rule
      DOES work.
      
   4. Now let's see if the rule works for leap years in the last century.
      Try 1896. No. Now we see the problem. The January-February error
      is still with us. The rule seems to work for the nineteenth century,
      but never did work for leap years. 
      
      At this point, we can deduce:
      
      4.1. Whoever produced the rule lived in the nineteenth century. This
           person probably lived in the middle of that century, since the
           boundary with the twentieth (or eighteenth) century did not
           occur as a test case, or was not considered important. People
           living within the confines of one century develop a kind of 
           temporal insularity in these matters. 
           
           A familiarity with the literature suggests this solution, also. 
           Producing mathematical rules for calendar calculations was a
           relatively more popular pastime in the 19th century. Layman 
           writers contributed them to periodicals, and mathematicians
           played with them as well, in the style of Gauss.
           
      4.2. Whoever produced the rule either ignored the case of leap years,
           did not think to test for them, or was not aware of the usual
           problem presented by January and February. Thus, we cannot be
           sure, but we can guess that the author of the rule was someone
           with some mathematical ability, but not familiar with calendric
           applications. Note that the error affects 2 months of the 12,
           or 1/6 of all months, and essentially 1/4 of all years, so the
           average error is 1/6 * 1/4 = 1/24 of all dates, which is a bit
           more than 4%. The rule is, therefore, accurate about 96% of the
           time, so the possibility exists that the error cases simply were
           not tested.

   5. Now let's determine the range of years for which the rule is valid.
      First, let's try the end points around the beginning and end of the
      nineteenth century. Start with 1796 - 1804. Here, we see that the
      rule seems to apply to the 1800's, not necessarily the 19th century.
      The rule gets 1800 right, and 1800 is NOT a leap year, by the 
      Gregorian calendar rule.
      
   6. Now the other end of the range. Try 1896 - 1904. Again, we see
      the same pattern. We are bang on, in the 1800's, except for leap 
      years. As soon as we hit 1900, the routine runs out of gas. This
      test concludes our outline of the time range of validity. It is
      NOT a complete test, but is intended to sketch in the general
      features.
      
   7. Now that we understand the range, and understand the leap year
      wrinkle, let's try to produce a corrected rule which is always
      right for 1800-1899. We call this 'rule_18XX'. It is just the
      original rule, with a correction by 1 for January and February
      in leap years. Run against 1895, it works and adds no new errors.
      
   8. Running the corrected 'rule_18XX' against 1896, a leap year, shows
      that we have fixed the leap year problem in the original.
      
   9. Now, can we change the 18XX rule to supply a rule for 1900-1999?
      We see that the original rule is off by 2 for this period, so we
      believe that correcting the array of 'fudge factors' by (-2) should
      supply correct values. If we use 'rule_18XX' as a template, the 
      leap year problem should be corrected as well. We encounter one
      problem with the months of June, September and December. The 
      original table shows '0' or '1' for these months, and subtracting 
      2 from either of these values gives a negative number. Does this
      matter? Not terribly, but we can keep things simpler, and also
      use the table in its originally intended 'paper and pencil' mode
      by keeping the numbers positive. That way, the non-mathematically 
      inclined will not panic. The fix is simple. Since the DOW is formed
      via modulo 7 arithmetic, we need only adjust array values modulo 7,
      so any value 'N' less than zero is set to 'N + 7'. So, the original
      June entry of '0' becomes '-2' which in turn becomes '5'. Likewise,
      the September and December entries of '1' are set to '6'.
      
      Now, we test with 1995 again. The corrected rule gives correct
      DOW indices.
      
   10. We test 1996, a leap year, again, to see if we have licked the 
       leap year problem. Looks like we have.

   11. Since the current date (1995) is so close to the end of the 
       useful range for the 19XX rule, it would also be useful to 
       produce a 'rule_20XX' along the same lines. We can produce
       such a rule easily by altering the array again, once we know
       what the error is for a given rule. Using the original rule, 
       we saw that the 17XX years showed errors of 5 (and 6 for the 
       leap year case). That result suggests that moving to the previous 
       century causes an error of -2 (5 = 7 + (-2)) in the table. The 
       leap year case seems to consistently add 1 to the error. Going 
       forward to the 19XX years adds +2, to the error, as we have seen, 
       so it MAY be true that the difference between each set of 100 years 
       is simply 2 days. 
       
       We choose to use the 19XX rule as a base, since we might guess 
       that the error will be smaller than it would be with the 18XX rule, 
       but we do not actually have a good analytical reason for picking 
       it, at this point. We run the year 2000 (a very special case in the 
       Gregorian calendar, which occurs only once every 400 years, and 
       which exercises ALL of the leap year rules), 2001 (a common year), 
       2004 (a 'garden variety' leap year case) and 2099 (just to check 
       that the 20XX rule extends to '99').
       
       We have a mild surprise. The 19XX rules show a consistent error,
       but of 1 day, not 2. The generalization of 2 days per 100 years
       is not valid. We suspect a more complex pattern.
       
   12. Now we produce the 20XX rule routine, and test the same set of 
       years against it. We again make the adjustment to the array
       values. This time, however, we do not escape so easily.  The
       altered array values are such that the January value, which
       may be decremented, is '0', so we must add a bit of code to
       detect this situation, and restore the '-1' to '6' when this
       happens. We can avoid repeated references to the indexed array 
       by using a simple variable to store the value. The February value,
       at '3', is safe in this instance. In general, we would need this
       check and correction for this sort of code. We just got lucky
       with the 19XX rule.
       
   13. Now we have to get serious. We have poked around the 18XX rule
      with several cases, and built up analogous rules for 19XX and 20XX,
      but we have not PROVED that these rules work for 'any' date within
      the ranges that are claimed. We need a complete test of all dates
      for each rule. We'll start with the 18XX rule. The basic idea is
      simple - identify the starting and ending dates, and loop through
      all dates in between, one day at a time, testing each DOW produced
      by the rule against the actual DOW. We will convert dates to Julian 
      Day numbers, and use the JD# for loop control. And, we will put a
      limit of 50 on the number of errors that we want to see before we
      decide that we missed something important.
      
      WARNING - this test consumes more time than the previous tests, 
      since we are looking at all days for about a century, roughly
      365.25 * 100 = 36525 days.
      
   14. Play the same game with the 19XX rule. Again, a time consumer.
   
   15. And again, with the 20XX rule.   
*/

#include <stdio.h>
#include "scdtl_2.h"

void print_util_1 (void);
void print_util_2 (struct DATE_INFO *date);
void print_util_3 (struct DATE_INFO *date);
void print_util_4 (struct DATE_INFO *date);
void print_util_5 (struct DATE_INFO *date);
void print_util_6 (void);
void print_util_7 (void);
void print_util_8 (void);
int original_rule_18XX (struct DATE_INFO *date);
int rule_18XX (struct DATE_INFO *date);
int rule_19XX (struct DATE_INFO *date);
int rule_20XX (struct DATE_INFO *date);
int index_convert (int dow_in);

void main (void)
{
   int year, month;
   struct DATE_INFO date;
   
   printf ("Tests of a rule for finding day of week from date.\n");
   
   printf ("\n1. Test of original rule - 1995, a common year.\n");
   print_util_1 ();
   year = 1995;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_2 (&date);
       }
       
   printf ("\n2. Test of original rule - 1996, a leap year.\n");
   print_util_1 ();
   year = 1996;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_2 (&date);
       }

   printf ("\n3. Test of original rule - 1895, a common year.\n");
   print_util_1 ();
   year = 1895;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_2 (&date);
       }
       
   printf ("\n4. Test of original rule - 1896, a leap year.\n");
   print_util_1 ();
   year = 1896;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_2 (&date);
       }
       
   printf ("\n5. Test of original rule, 1796 - 1804, start of 19th cent.\n");
   print_util_1 ();

   for (year = 1796; year < 1805; year++)
       {
       for (month = 1; month < 13; month++)
           {
           date = make_date (year, month, 1);
           print_util_2 (&date);
           }
           
       printf ("\n");    
       }
       
   printf ("\n6. Test of original rule, 1896 - 1904, end of 19th cent.\n");
   print_util_1 ();

   for (year = 1896; year < 1905; year++)
       {
       for (month = 1; month < 13; month++)
           {
           date = make_date (year, month, 1);
           print_util_2 (&date);
           }
           
       printf ("\n");    
       }    

   printf ("\n7. Test of corrected rule - 1895, a common year.\n");
   print_util_1 ();
   year = 1895;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_3 (&date);
       }
       
   printf ("\n8. Test of corrected rule - 1896, a leap year.\n");
   print_util_1 ();
   year = 1896;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_3 (&date);
       }

   printf ("\n9. Test of 19XX rule - 1995, a common year.\n");
   print_util_1 ();
   year = 1995;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_4 (&date);
       }
       
   printf ("\n10. Test of 19XX rule - 1996, a leap year.\n");
   print_util_1 ();
   year = 1996;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_4 (&date);
       }
       
   printf ("\n11. Test of 19XX rule with 20XX years to get error value.\n");
   print_util_1 ();
   year = 2000;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_4 (&date);
       }
       
   printf ("\n");    
   print_util_1 ();
   year = 2001;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_4 (&date);
       }
   
   printf ("\n");    
   print_util_1 ();
   year = 2004;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_4 (&date);
       }    

   printf ("\n");
   print_util_1 ();
   year = 2099;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_4 (&date);
       }
       
   printf ("\n12. Test of 20XX rule - 2000, a leap year.\n");
   print_util_1 ();
   year = 2000;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_5 (&date);
       }

   printf ("\n");       
   print_util_1 ();
   year = 2001;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_5 (&date);
       }

   printf ("\n");       
   print_util_1 ();
   year = 2004;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_5 (&date);
       }    

   printf ("\n");
   print_util_1 ();
   year = 2099;
   
   for (month = 1; month < 13; month++)
       {
       date = make_date (year, month, 1);
       print_util_5 (&date);
       }    

   printf ("\n13. Test of 18XX rule for all dates, 1800-1899.\n");
   print_util_1 ();
   print_util_6 ();
   
   printf ("\n14. Test of 19XX rule for all dates, 1900-1999.\n");
   print_util_1 ();
   print_util_7 ();
   
   printf ("\n15. Test of 20XX rule for all dates, 2000-2099.\n");
   print_util_1 ();
   print_util_8 ();

   printf ("\nEnd of test for day of week rule.\n");
   
   return;
}

void print_util_1 (void)
{
   printf ("Date             --Actual---   -Predicted-\n");
   printf ("Year Month Day   Day of Week   Day of Week   Error\n");
   printf ("---- ----- ---   -----------   -----------   -----\n\n");
 
   return;  
}

void print_util_2 (struct DATE_INFO *date)
{
   double jd;
   int dow1, dow2, dow3, error;
   
   jd = date_to_JD0 (date);
   dow1 = day_of_week_index_JD0 (jd);
   dow2 = original_rule_18XX (date);
   dow3 = index_convert (dow2);
   error = dow3 - dow1;

   if (error < 0)        /* correction for cyclic DOW */
      error += 7;
         
   printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
           date->year, date->month, date->day, dow1, dow3, error);
   
   return;
}

void print_util_3 (struct DATE_INFO *date)
{
   double jd;
   int dow1, dow2, dow3, error;
   
   jd = date_to_JD0 (date);
   dow1 = day_of_week_index_JD0 (jd);
   dow2 = rule_18XX (date);
   dow3 = index_convert (dow2);
   error = dow3 - dow1;

   if (error < 0)        /* correction for cyclic DOW */
      error += 7;
         
   printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
           date->year, date->month, date->day, dow1, dow3, error);
   
   return;
}

void print_util_4 (struct DATE_INFO *date)
{
   double jd;
   int dow1, dow2, dow3, error;
   
   jd = date_to_JD0 (date);
   dow1 = day_of_week_index_JD0 (jd);
   dow2 = rule_19XX (date);
   dow3 = index_convert (dow2);
   error = dow3 - dow1;

   if (error < 0)        /* correction for cyclic DOW */
      error += 7;
         
   printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
           date->year, date->month, date->day, dow1, dow3, error);
   
   return;
}

void print_util_5 (struct DATE_INFO *date)
{
   double jd;
   int dow1, dow2, dow3, error;
   
   jd = date_to_JD0 (date);
   dow1 = day_of_week_index_JD0 (jd);
   dow2 = rule_20XX (date);
   dow3 = index_convert (dow2);
   error = dow3 - dow1;

   if (error < 0)        /* correction for cyclic DOW */
      error += 7;
         
   printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
           date->year, date->month, date->day, dow1, dow3, error);
   
   return;
}

void print_util_6 (void)
{
   double jd;
   int count, dow1, dow2, dow3, error;
   long jdl, jdl_beg, jdl_end;
   struct DATE_INFO date;
   
   count = 0;
   date = make_date (1800, 1, 1);
   jd = date_to_JD0 (&date);
   jdl_beg = (long) jd;
   date = make_date (1900, 1, 1);
   jd = date_to_JD0 (&date);
   jdl_end = (long) jd;
   
   for (jdl = jdl_beg; jdl < jdl_end; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_date (jd);
       dow1 = day_of_week_index_JD0 (jd);
       dow2 = rule_18XX (&date);
       dow3 = index_convert (dow2);
       error = dow3 - dow1;
       
       if (error != 0)
          {
          printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
                  date.year, date.month, date.day, dow1, dow3, error);
          count++;
          
          if (count > 50)
             {
             printf ("\n\nError count is now 50. Test terminated.\n\n");
             jdl = jdl_end;
             }
          }
       }
       
   printf ("\nTotal error count : %d\n", count);   
   
   return;
}

void print_util_7 (void)
{
   double jd;
   int count, dow1, dow2, dow3, error;
   long jdl, jdl_beg, jdl_end;
   struct DATE_INFO date;
   
   count = 0;
   date = make_date (1900, 1, 1);
   jd = date_to_JD0 (&date);
   jdl_beg = (long) jd;
   date = make_date (2000, 1, 1);
   jd = date_to_JD0 (&date);
   jdl_end = (long) jd;
   
   for (jdl = jdl_beg; jdl < jdl_end; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_date (jd);
       dow1 = day_of_week_index_JD0 (jd);
       dow2 = rule_19XX (&date);
       dow3 = index_convert (dow2);
       error = dow3 - dow1;
       
       if (error != 0)
          {
          printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
                  date.year, date.month, date.day, dow1, dow3, error);
          count++;
          
          if (count > 50)
             {
             printf ("\n\nError count is now 50. Test terminated.\n\n");
             jdl = jdl_end;
             }
          }
       }
       
   printf ("\nTotal error count : %d\n", count);   
   
   return;
}

void print_util_8 (void)
{
   double jd;
   int count, dow1, dow2, dow3, error;
   long jdl, jdl_beg, jdl_end;
   struct DATE_INFO date;
   
   count = 0;
   date = make_date (2000, 1, 1);
   jd = date_to_JD0 (&date);
   jdl_beg = (long) jd;
   date = make_date (2100, 1, 1);
   jd = date_to_JD0 (&date);
   jdl_end = (long) jd;
   
   for (jdl = jdl_beg; jdl < jdl_end; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_date (jd);
       dow1 = day_of_week_index_JD0 (jd);
       dow2 = rule_20XX (&date);
       dow3 = index_convert (dow2);
       error = dow3 - dow1;
       
       if (error != 0)
          {
          printf ("%4d %5d %3d   %11d   %11d   %5d\n", 
                  date.year, date.month, date.day, dow1, dow3, error);
          count++;
          
          if (count > 50)
             {
             printf ("\n\nError count is now 50. Test terminated.\n\n");
             jdl = jdl_end;
             }
          }
       }
       
   printf ("\nTotal error count : %d\n", count);   
   
   return;
}

/*  
    The original rule, as proposed. The suffix '18XX' denotes the fact
    that the rule is valid for years 1800 through 1899. 
*/    
    
int original_rule_18XX (struct DATE_INFO *date)
{
   int y, m, d, dow;
   int tab [12] = {3, 6, 6, 2, 4, 0, 2, 5, 1, 3, 6, 1};
   
   y = date->year % 100;
   m = date->month;
   d = date->day;
   dow = (y + (y / 4) + d + tab [m - 1]) % 7;
   
   return (dow);     
}

/* Returns the DOW for any date from A.D. 1800 through 1899. */

int rule_18XX (struct DATE_INFO *date)
{
   int year, y, m, d, dow;
   int tab [12] = {3, 6, 6, 2, 4, 0, 2, 5, 1, 3, 6, 1};
   
   year = date->year;
   y = year % 100;
   m = date->month;
   d = date->day;
   
/* 
   The following logic is a fix for the original rule, to allow correct
   operation for January and February in leap years. The order of the
   two tests reduces the average run time of the routine. The code performs
   the 'in-house' check first, since 'm' is a local variable, and chances
   are 2 in 12 (1 in 6) of a hit, on average; while the leap year check
   requires an external call, and has a hit rate close to 1 in 4. 
*/

   if ((m == 1) || (m == 2))
      {
      if (gregorian_leap_year (year))
         tab [m - 1]--;
      }
   
   dow = (y + (y / 4) + d + tab [m - 1]) % 7;
   
   return (dow);     
}

/* 
   Returns the DOW for any date from A.D. 1900 through 1999. 
   This rule is essentially the same as the 18XX rule, except for the
   change in the 'tab' array. The change subtracts 2 from each 'tab'
   element, to adjust for the error which the original table produces
   for dates in the 19XX range. Where this value is less than 0, 7 is 
   added, to normalize the values to the range of 0 through 6, for
   modulo 7 operations. Note that this adjustment does not have to
   be applied to the leap year check, because the January entry is '1' 
   and the February entry is '4'. The unit decrement produces values
   of '0' and '3', respectively, and these values are in the 0-6 range.
*/

int rule_19XX (struct DATE_INFO *date)
{
   int year, y, m, d, dow;
   int tab [12] = {1, 4, 4, 0, 2, 5, 0, 3, 6, 1, 4, 6};
   
   year = date->year;
   y = year % 100;
   m = date->month;
   d = date->day;
   
   if ((m == 1) || (m == 2))
      {
      if (gregorian_leap_year (year))
         tab [m - 1]--;
      }
   
   dow = (y + (y / 4) + d + tab [m - 1]) % 7;
   
   return (dow);     
}

/* 
   Returns the DOW for any date from A.D. 2000 through 2099. 
   This rule is essentially the same as the 19XX rule, except for the
   change in the 'tab' array. The change subtracts 1 from each 'tab'
   element, to adjust for the error which the original table produces
   for dates in the 20XX range. Where this value is less than 0, 7 is 
   added, to normalize the values to the range of 0 through 6, for
   modulo 7 operations. Note that this adjustment DOES have to
   be applied to the leap year check, because the January entry is '0'. 
   The unit decrement produces a value of '-1' in this case, and this
   value is not in the 0-6 range, and must be corrected to '6'. The 
   algorithm adds another variable, 'x', to the 'rule_19XX ()' code,
   to eliminate the repeated references to an indexed array variable
   which would be created by this additional check.
*/

int rule_20XX (struct DATE_INFO *date)
{
   int year, y, m, d, dow, x;
   int tab [12] = {0, 3, 3, 6, 1, 4, 6, 2, 5, 0, 3, 5};
   
   year = date->year;
   y = year % 100;
   m = date->month;
   d = date->day;
   x = tab [m - 1];
   
   if ((m == 1) || (m == 2))
      {
      if (gregorian_leap_year (year))
         {
         x--;
         
         if (x < 0)
            x += 7;
         }
      }
   
   dow = (y + (y / 4) + d + x) % 7;
   
   return (dow);     
}

/* 
   Routine converts DOW indices returned by the test rule functions into
   standard SCDTL indices.
*/
   
int index_convert (int dow_in)
{
   int dow;
   
   dow = dow_in;
   
   if (dow == 0)
      dow = 7;
   
   dow--;   
   
   return (dow);
}
