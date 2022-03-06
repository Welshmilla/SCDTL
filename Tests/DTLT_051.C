/* dtlt_051.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of Gregorian to Julian conversion routine.

   References are to "Elements of the Jewish and Muhammadan Calendars",
   Sherrard Burnaby, London, George Bells & Sons, 1901 and to "The
   Comprehensive Hebrew Calendar", Arthur Spier, Behrman House, New York,
   1952.
      
*/

#include <stdio.h>
#include "scdtl_6.h"

void print_util (int year, int month, int day);
void print_util_2 (void);
void print_util_3 (void);
void print_util_4 (int year, int month, int day);

void main (void)
{
   struct DATE_INFO gdate;

/* Test the Julian / Gregorian boundary */

   printf ("1. Test the Julian/Gregorian boundary.\n\n");
   print_util_2 ();
      
   for (gdate.day = 1; gdate.day < 32; gdate.day++)
       print_util (1583, 10, gdate.day);
       
/* Test against selected published table dates in Burnaby */

   printf ("\n2. Test selected dates in Burnaby, page 327.\n\n");
   print_util_2 ();
   
   print_util (1583, 9, 17);  /* Sep  7 */
   print_util (1584, 9,  6);  /* Aug 27 */
   print_util (1585, 9, 24);  /* Sep 14 */
   print_util (1586, 9, 13);  /* Sep  3 */
   print_util (1587, 10, 3);  /* Sep 23 */
   
   printf ("\n3. Test selected dates in Burnaby, page 329.\n\n");
   print_util_2 ();
   
   print_util (1655, 10, 2);  /* Sep 22 */
   print_util (1656, 9, 19);  /* Sep  9 */
   print_util (1657, 9,  8);  /* Aug 29 */
   print_util (1658, 9, 28);  /* Sep 18 */
   print_util (1659, 9, 18);  /* Sep  8 */
   
   printf ("\n4. Test selected dates in Burnaby, page 331.\n\n");
   print_util_2 ();
   
   print_util (1731, 10, 1);  /* Sep 20 */
   print_util (1732, 9, 20);  /* Sep  9 */
   print_util (1733, 9, 10);  /* Aug 30 */
   print_util (1734, 9, 28);  /* Sep 17 */
   print_util (1735, 9, 17);  /* Sep  6 */
 
   printf ("\n5. Test selected dates in Burnaby, page 333.\n\n");
   print_util_2 ();
      
   print_util (1807, 10, 3);  /* Sep 21 */
   print_util (1808, 9, 22);  /* Sep 10 */
   print_util (1809, 9, 11);  /* Aug 30 */
   print_util (1810, 9, 29);  /* Sep 17 */
   print_util (1811, 9, 19);  /* Sep  7 */
 
   printf ("\n6. Test selected dates in Burnaby, page 337.\n\n");
   print_util_2 ();
   
   print_util (1959, 10, 3);  /* Sep 20 */
   print_util (1960, 9, 22);  /* Sep  9 */
   print_util (1961, 9, 11);  /* Aug 29 */
   print_util (1962, 9, 29);  /* Sep 16 */
   print_util (1963, 9, 19);  /* Sep  6 */
 
   printf ("\n7. Test selected dates in Burnaby, page 339.\n\n");
   print_util_2 ();
   
   print_util (2035, 10, 4);  /* Sep 21 */
   print_util (2036, 9, 22);  /* Sep  9 */
   print_util (2037, 9, 10);  /* Aug 28 */
   print_util (2038, 9, 30);  /* Sep 17 */
   print_util (2039, 9, 19);  /* Sep  6 */
 
   printf ("\n8. Test selected dates in Burnaby, page 343.\n\n");
   print_util_2 ();
      
   print_util (2187, 10, 4);  /* Sep 20 */
   print_util (2188, 9, 22);  /* Sep  8 */
   print_util (2189, 9, 12);  /* Aug 29 */
   print_util (2190, 9, 30);  /* Sep 16 */
   print_util (2191, 9, 19);  /* Sep  5 */
   
   printf ("\n9. Test selected dates in Burnaby, page 345.\n\n");
   print_util_2 ();
      
   print_util (2263, 10, 5);  /* Sep 20 */
   print_util (2264, 9, 22);  /* Sep  7 */
   print_util (2265, 9, 11);  /* Aug 27 */
   print_util (2266, 10, 1);  /* Sep 16 */
   print_util (2267, 9, 21);  /* Sep  6 */
   
   printf ("\n10. Test selected dates in Burnaby, page 347.\n\n");
   print_util_2 ();
   
   print_util (2339, 10, 5);  /* Sep 19 */
   print_util (2340, 9, 23);  /* Sep  7 */
   print_util (2341, 9, 13);  /* Aug 28 */
   print_util (2342, 10, 1);  /* Sep 15 */
   print_util (2343, 9, 20);  /* Sep  4 */
   
   printf ("\n11. Test selected dates in Burnaby, page 349.\n\n");
   print_util_2 ();   
   
   print_util (2397, 4, 13);  /* Mar 28 */
   print_util (2398, 4,  2);  /* Mar 17 */
   print_util (2399, 4, 22);  /* Apr  6 */
   print_util (2400, 4, 11);  /* Mar 26 */
   print_util (2401, 3, 31);  /* Mar 15 */
 
   printf ("\n12. Test selected dates in Burnaby, page 364.\n\n");
   print_util_2 ();
   
   print_util (2999, 4, 23);  /* Apr  3 */
   print_util (3000, 4, 12);  /* Mar 22 */
   print_util (3001, 3, 31);  /* Mar 10 */
   print_util (3002, 4, 20);  /* Mar 30 */
   print_util (3003, 4,  9);  /* Mar 19 */
   
   printf ("\n13. Test Table W in Spier, page 228.\n\n");
   print_util_2 ();   
   
   print_util (934, 4,  8);  /* Apr  3 */
   print_util (935, 3, 27);  /* Mar 22 */
   print_util (936, 4, 14);  /* Apr  9 */
   print_util (937, 4,  4);  /* Mar 30 */
   print_util (938, 3, 25);  /* Mar 20 */
   print_util (939, 4, 12);  /* Apr  7 */
   print_util (940, 3, 31);  /* Mar 26 */
   print_util (941, 4, 20);  /* Apr 15 */
   print_util (942, 4, 10);  /* Apr  5 */
   print_util (943, 3, 30);  /* Mar 25 */
   print_util (944, 4, 16);  /* Apr 11 */
   print_util (945, 4,  6);  /* Apr  1 */
   print_util (946, 3, 26);  /* Mar 21 */
   print_util (947, 4, 13);  /* Apr  8 */
   print_util (948, 4,  2);  /* Mar 28 */
   print_util (949, 3, 22);  /* Mar 17 */
   print_util (950, 4, 11);  /* Apr  6 */
   print_util (951, 3, 30);  /* Mar 25 */
   print_util (952, 4, 18);  /* Apr 13 */

   printf ("\n14. Test zero offset in 3rd century.\n\n");
   print_util_2 ();
   
   print_util (200, 2, 27);  /* offset = -1 */
   print_util (200, 2, 28);  /* offset = -1 */
   print_util (200, 3,  1);  /* offset = 0  */
   print_util (200, 3,  2);  /* offset = 0  */
   
   print_util (300, 2, 27);  /* offset = 0  */
   print_util (300, 2, 28);  /* offset = 0  */
   print_util (300, 3,  1);  /* offset = 1  */
   print_util (300, 3,  2);  /* offset = 1  */
   
   printf ("\n15. Test offsets for start of Julian Day period.\n\n");
   print_util_3 ();
   
   print_util_4 (-4713, 11, 22);
   print_util_4 (-4713, 11, 23);
   print_util_4 (-4713, 11, 24);
   print_util_4 (-4713, 11, 25);
   print_util_4 (-4713, 11, 26);
   
   printf ("\n16. Test offsets for years evenly divisible by 100.\n\n");
   print_util_3 ();   
   
   for (gdate.year = -4800; gdate.year < 3201; gdate.year += 100)
       print_util_4 (gdate.year, 3, 1);
   
   printf ("\nEnd of Gregorian to Julian conversion tests.\n");
   
   return;
}

void print_util (int year, int month, int day)
{
   struct DATE_INFO jdate, gdate;
 
   gdate.year = year;
   gdate.month = month;
   gdate.day = day;
     
   jdate = gregorian_to_julian (&gdate);
   printf ("%4d %2d %2d   %4d %2d %2d\n", 
           gdate.year, gdate.month, gdate.day,
           jdate.year, jdate.month, jdate.day);
           
   return;          
}

void print_util_2 (void)
{
   printf (" Gregorian   - Julian -\n");
   printf ("Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ---- -- --\n\n");
   
   return;
}

void print_util_3 (void)
{
   printf (" Gregorian    -- Julian -\n");
   printf ("Year  Mo Da   Year  Mo Da\n");
   printf ("----- -- --   ----- -- --\n\n");
   
   return;
}

void print_util_4 (int year, int month, int day)
{
   struct DATE_INFO jdate, gdate;
 
   gdate.year = year;
   gdate.month = month;
   gdate.day = day;
     
   jdate = gregorian_to_julian (&gdate);
   printf ("%5d %2d %2d   %5d %2d %2d\n", 
           gdate.year, gdate.month, gdate.day,
           jdate.year, jdate.month, jdate.day);
           
   return;          
}
