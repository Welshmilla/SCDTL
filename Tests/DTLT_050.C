/* dtlt_050.c
     
   +-------------------------------------------+ 
   |   Copyright (C) 1995 by Lance W. Latham.  | 
   |         All rights reserved.              | 
   +-------------------------------------------+
     
   Test of Julian to Gregorian conversion routine.
     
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
   struct DATE_INFO jdate;
     
/* Test the Julian / Gregorian boundary */
     
   printf ("1. Test the Julian/Gregorian boundary.\n\n"); 
   print_util_2 ();
     
   for (jdate.day = 1; jdate.day < 32; jdate.day++)
       print_util (1583, 10, jdate.day);
     
/* Test against selected published table dates in Burnaby */
     
   printf ("\n2. Test selected dates in Burnaby, page 327.\n\n"); 
   print_util_2 ();
     
   print_util (1583, 9,  7);  /* Sep 17 */ 
   print_util (1584, 8, 27);  /* Sep  6 */ 
   print_util (1585, 9, 14);  /* Sep 24 */ 
   print_util (1586, 9,  3);  /* Sep 13 */ 
   print_util (1587, 9, 23);  /* Oct  3 */
     
   printf ("\n3. Test selected dates in Burnaby, page 329.\n\n"); 
   print_util_2 ();
     
   print_util (1655, 9, 22);  /* Oct  2 */ 
   print_util (1656, 9,  9);  /* Sep 19 */ 
   print_util (1657, 8, 29);  /* Sep  8 */ 
   print_util (1658, 9, 18);  /* Sep 28 */ 
   print_util (1659, 9,  8);  /* Sep 18 */
     
   printf ("\n4. Test selected dates in Burnaby, page 331.\n\n"); 
   print_util_2 ();
     
   print_util (1731, 9, 20);  /* Oct  1 */ 
   print_util (1732, 9,  9);  /* Sep 20 */ 
   print_util (1733, 8, 30);  /* Sep 10 */ 
   print_util (1734, 9, 17);  /* Sep 28 */ 
   print_util (1735, 9,  6);  /* Sep 17 */
     
   printf ("\n5. Test selected dates in Burnaby, page 333.\n\n"); 
   print_util_2 ();
     
   print_util (1807, 9, 21);  /* Oct  3 */ 
   print_util (1808, 9, 10);  /* Sep 22 */ 
   print_util (1809, 8, 30);  /* Sep 11 */ 
   print_util (1810, 9, 17);  /* Sep 29 */ 
   print_util (1811, 9,  7);  /* Sep 19 */
     
   printf ("\n6. Test selected dates in Burnaby, page 337.\n\n"); 
   print_util_2 ();
     
   print_util (1959, 9, 20);  /* Oct  3 */ 
   print_util (1960, 9,  9);  /* Sep 22 */ 
   print_util (1961, 8, 29);  /* Sep 11 */ 
   print_util (1962, 9, 16);  /* Sep 29 */ 
   print_util (1963, 9,  6);  /* Sep 19 */
     
   printf ("\n7. Test selected dates in Burnaby, page 339.\n\n"); 
   print_util_2 ();
     
   print_util (2035, 9, 21);  /* Oct  4 */ 
   print_util (2036, 9,  9);  /* Sep 22 */ 
   print_util (2037, 8, 28);  /* Sep 10 */ 
   print_util (2038, 9, 17);  /* Sep 30 */ 
   print_util (2039, 9,  6);  /* Sep 19 */
     
   printf ("\n8. Test selected dates in Burnaby, page 343.\n\n"); 
   print_util_2 ();
     
   print_util (2187, 9, 20);  /* Oct  4 */ 
   print_util (2188, 9,  8);  /* Sep 22 */ 
   print_util (2189, 8, 29);  /* Sep 12 */ 
   print_util (2190, 9, 16);  /* Sep 30 */ 
   print_util (2191, 9,  5);  /* Sep 19 */
     
   printf ("\n9. Test selected dates in Burnaby, page 345.\n\n"); 
   print_util_2 ();
     
   print_util (2263, 9, 20);  /* Oct  5 */ 
   print_util (2264, 9,  7);  /* Sep 22 */ 
   print_util (2265, 8, 27);  /* Sep 11 */ 
   print_util (2266, 9, 16);  /* Oct  1 */ 
   print_util (2267, 9,  6);  /* Sep 21 */
     
   printf ("\n10. Test selected dates in Burnaby, page 347.\n\n"); 
   print_util_2 ();
     
   print_util (2339, 9, 19);  /* Oct  5 */ 
   print_util (2340, 9,  7);  /* Sep 23 */ 
   print_util (2341, 8, 28);  /* Sep 13 */ 
   print_util (2342, 9, 15);  /* Oct  1 */ 
   print_util (2343, 9,  4);  /* Sep 20 */
     
   printf ("\n11. Test selected dates in Burnaby, page 349.\n\n"); 
   print_util_2 ();   
     
   print_util (2397, 3, 28);  /* Apr 13 */ 
   print_util (2398, 3, 17);  /* Apr  2 */ 
   print_util (2399, 4,  6);  /* Apr 22 */ 
   print_util (2400, 3, 26);  /* Apr 11 */ 
   print_util (2401, 3, 15);  /* Mar 31 */
     
   printf ("\n12. Test selected dates in Burnaby, page 364.\n\n"); 
   print_util_2 ();
     
   print_util (2999, 4,  3);  /* Apr 23 */ 
   print_util (3000, 3, 22);  /* Apr 12 */ 
   print_util (3001, 3, 10);  /* Mar 31 */ 
   print_util (3002, 3, 30);  /* Apr 20 */ 
   print_util (3003, 3, 19);  /* Apr  9 */
     
   printf ("\n13. Test Table W in Spier, page 228.\n\n"); 
   print_util_2 ();   
     
   print_util (934, 4,  3);  /* Apr  8 */ 
   print_util (935, 3, 22);  /* Mar 27 */ 
   print_util (936, 4,  9);  /* Apr 14 */ 
   print_util (937, 3, 30);  /* Apr  4 */ 
   print_util (938, 3, 20);  /* Mar 25 */ 
   print_util (939, 4,  7);  /* Apr 12 */ 
   print_util (940, 3, 26);  /* Mar 31 */ 
   print_util (941, 4, 15);  /* Apr 20 */ 
   print_util (942, 4,  5);  /* Apr 10 */ 
   print_util (943, 3, 25);  /* Mar 30 */ 
   print_util (944, 4, 11);  /* Apr 16 */ 
   print_util (945, 4,  1);  /* Apr  6 */ 
   print_util (946, 3, 21);  /* Mar 26 */ 
   print_util (947, 4,  8);  /* Apr 13 */ 
   print_util (948, 3, 28);  /* Apr  2 */ 
   print_util (949, 3, 17);  /* Mar 22 */ 
   print_util (950, 4,  6);  /* Apr 11 */ 
   print_util (951, 3, 25);  /* Mar 30 */ 
   print_util (952, 4, 13);  /* Apr 18 */
     
   printf ("\n14. Test zero offset in 3rd century.\n\n"); 
   print_util_2 ();
     
   print_util (200, 2, 27);  /* offset = -1 */ 
   print_util (200, 2, 28);  /* offset = -1 */ 
   print_util (200, 2, 29);  /* offset = -1 */ 
   print_util (200, 3,  1);  /* offset = 0  */ 
   print_util (200, 3,  2);  /* offset = 0  */
     
   print_util (300, 2, 27);  /* offset = 0  */ 
   print_util (300, 2, 28);  /* offset = 0  */ 
   print_util (300, 2, 29);  /* offset = 1  */ 
   print_util (300, 3,  1);  /* offset = 1  */ 
   print_util (300, 3,  2);  /* offset = 1  */
     
   printf ("\n15. Test offsets for start of Julian Day period.\n\n"); 
   print_util_3 ();
     
   print_util_4 (-4713, 12, 29);
   print_util_4 (-4713, 12, 30);
   print_util_4 (-4713, 12, 31);
   print_util_4 (-4712,  1,  1);
   print_util_4 (-4712,  1,  2);
     
   print_util_4 (-4712,  2,  7);
   print_util_4 (-4712,  2,  8);
   print_util_4 (-4712,  2,  9);
     
   printf ("\n16. Test offsets for years evenly divisible by 100.\n\n"); 
   print_util_3 ();   
     
   for (jdate.year = -4800; jdate.year < 3201; jdate.year += 100)
       print_util_4 (jdate.year, 3, 1);
     
   printf ("\n17. Test INT_MAX Julian year less 4712 offset.\n\n"); 
   print_util_3 ();   
     
   print_util_4 (28055, 12, 30);
   print_util_4 (28055, 12, 31);
   print_util_4 (28056, 1, 1);
   print_util_4 (28056, 1, 2);    
   print_util_4 (28056, 1, 3);
     
   printf ("\n18. Test INT_MAX Julian year.\n\n"); 
   print_util_3 ();   
     
   print_util_4 (32767, 12, 29);
   print_util_4 (32767, 12, 30);
   print_util_4 (32767, 12, 31);
     
   printf ("\nEnd of Julian to Gregorian conversion tests.\n");
     
   return;
}
     
void print_util (int year, int month, int day) 
{
   struct DATE_INFO jdate, gdate;
     
   jdate.year = year;
   jdate.month = month;
   jdate.day = day;
     
   gdate = julian_to_gregorian (&jdate); 
   printf ("%4d %2d %2d   %4d %2d %2d\n", 
           jdate.year, jdate.month, jdate.day,
           gdate.year, gdate.month, gdate.day);
     
   return;          
}
     
void print_util_2 (void)
{
   printf ("- Julian -   Gregorian \n"); 
   printf ("Year Mo Da   Year Mo Da\n"); 
   printf ("---- -- --   ---- -- --\n\n");
     
   return;
}
     
void print_util_3 (void)
{
     
   printf ("- Julian --    Gregorian \n"); 
   printf ("Year  Mo Da   Year  Mo Da\n"); 
   printf ("----- -- --   ----- -- --\n\n");
     
   return;
}
     
void print_util_4 (int year, int month, int day) 
{
   struct DATE_INFO jdate, gdate;
     
   jdate.year = year;
   jdate.month = month;
   jdate.day = day;
     
   gdate = julian_to_gregorian (&jdate); 
   printf ("%5d %2d %2d   %5d %2d %2d\n", 
           jdate.year, jdate.month, jdate.day,
           gdate.year, gdate.month, gdate.day);
     
   return;          
}
