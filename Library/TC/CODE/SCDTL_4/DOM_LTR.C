/* dom_ltr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the single dominical letter (for common years) or the two
   dominical letters (for leap years) for any year in the Julian or
   Gregorian calendar.
   
   INPUTS:
   1. year, type int, the year (A.D.) in the Western calendar for which
      the dominical letter is desired.
      
   OUTPUTS:
   1. returned by routine, string containing the one or two dominical 
      letters for the input year. 

      Condition     Routine returns
      ---------     ---------------
            
      Error         NULL
      Common year   2-character string. First character is the single
                    dominical letter for the year.
      Leap year     2-character string. First character is the dominical
                    letter for January-February. Second character is the
                    dominical letter for the remainder of the year.
   
   NOTES:
   1. Each common year is associated in the ecclesiastical calendar with a
   letter of the alphabet, 'A' through 'G', which defines the set of dates
   on which Sunday occurs. 
   
   E.g., the letter 'A' (returned as string "A ") denotes a year in which 
   the Sundays occur on:
   
   1, 8, 15, 22, 29 January
   5, 12, 19, 26 February
   5, 12, 19, 26 March
   
   and so on.
   
   Each leap year is associated with two letters of the alphabet, which 
   define the set of dates on which Sunday occurs, with the first letter 
   indicating the Sunday date set for January and February and the second 
   letter indicating the date set for the rest of the year.
   
   E.g., the string "AG" denote a year in which the Sundays occur on:
   
   1, 8, 15, 22, 29 January  - from the 'A' set
   5, 12, 19, 26 February    - from the 'A' set
   4, 11, 18, 25 March       - from the 'G' set
   
   and so on.
   
   2. The routine uses the fact that dominical letters are related to the
      'year type' as defined by the 'year_type ()' routine, as follows:
      
      Year type   Dominical letter(s)   Common/Leap Year
      ---------   -------------------   ----------------
      
       1           A                       Common
       2           G                       Common
       3           F                       Common
       4           E                       Common
       5           D                       Common
       6           C                       Common
       7           B                       Common
       8           AG                      Leap
       9           GF                      Leap  
      10           FE                      Leap
      11           ED                      Leap
      12           DC                      Leap
      13           CB                      Leap
      14           BA                      Leap
      
      Hence, if the year type is treated as an index, 'y', then we may
      observe that the expression (8 - y) modulo 7 supplies an offset
      of 0 through 6 which may be added to 'A' to obtain the first letter,
      as follows:
      
           y         w        x
      Year Type    8 - y   w mod 7   'A'+ x
      ---------   ------   -------   ------
         1           7        0        'A'
         2           6        6        'G'
         3           5        5        'F'
         4           4        4        'E'
         5           3        3        'D'
         6           2        2        'C'
         7           1        1        'B'
       
       The year types 8 through 14 are simply 'folded over' into types
       1 through 7 by subtraction.

       The second letter is always 'one less' than the first letter, if
       the letters are treated as a cyclic permutation, 'A' through 'G',
       with 'A' following 'G'.
       
       The fact that the letters normally follow one another in a cycle
       is due to the fact that a common year contains 365 days, which 
       causes the following year to start with the next DOW, since 365
       = (52 * 7) + 1. The intercalation of a 'leap day' causes this 
       normal 'one-up' cycle to 'leap' an additional letter in the cycle. 
       This 'leap' of a letter in the ecclesiastical tables is the original 
       source of the term 'leap' year.
       
       The routine uses these facts, but for the sake of execution speed 
       and maintainability, simply incorporates the relationships into two
       arrays, saving the unnecessary repetition of the mathematical 
       operations.
       
   3. In the event of an error, the length of the string returned by the
      routine is zero. This condition may be tested by the 'strlen ()'
      function.
      
   4. Adequate space should be allowed in the calling routine for storage
      of the returned string. This length is 3 characters, including the
      terminating null returned as part of a string.
*/                                         

#include <stdio.h>
#include "scdtl_2.h"

char *dominical_letter (int year)
{
   char *letter_1 [7] = {"A ", "G ", "F ", "E ", "D ", "C ", "B "};
   char *letter_2 [7] = {"AG", "GF", "FE", "ED", "DC", "CB", "BA"};
   int y;
   
   y = year_type (year);
   
   if ((y > 0) && (y < 8))             /* common year */
      return (letter_1 [y - 1]);
   else
      {
      if ((y > 7) && (y < 15))         /* leap year */
         return (letter_2 [y - 8]);
      else
         return (NULL);                /* error */
      }   
}
