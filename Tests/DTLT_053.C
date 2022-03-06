/* dtlt_053.c
     
   +-------------------------------------------+ 
   |   Copyright (C) 1995 by Lance W. Latham.  | 
   |         All rights reserved.              | 
   +-------------------------------------------+
     
   Test of Julian proleptic calendar date to Julian Day number 
   conversion routine.
     
   References are to "Elements of the Jewish and Muhammadan Calendars", 
   Sherrard Burnaby, London, George Bells & Sons, 1901.
     
*/
     
#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_6.h"
     
void print_util_1 (void);
void print_util_2 (int y, int m, int d); 
void print_util_3 (void);
void print_util_4 (int year, int month, int day);
     
void main (void)
{
   struct DATE_INFO jdate;
     
/* Test the first 2 years */
     
   printf ("1a. Test the Julian start boundary.\n\n"); 
   print_util_1 ();
     
   print_util_2 (-4713, 12, 30);
   print_util_2 (-4713, 12, 31);
   print_util_2 (-4712,  1,  1);
   print_util_2 (-4712,  1,  2);
   print_util_2 (-4712,  1,  3);
     
/* Test the Julian / Gregorian boundary */
     
   printf ("\n1b. Test the Julian/Gregorian boundary.\n\n"); 
   print_util_1 ();
     
   jdate.year = 1582;
   jdate.month = 10;
     
   for (jdate.day = 1; jdate.day < 32; jdate.day++)
       print_util_2 (jdate.year, jdate.month, jdate.day);
     
   /* Test against selected published table dates in Burnaby */
     
   printf ("\n2. Test selected dates in Burnaby, page 327.\n\n"); 
   print_util_3 ();
     
   print_util_4 (1583, 9,  7);  /* Sep 17 */ 
   print_util_4 (1584, 8, 27);  /* Sep  6 */ 
   print_util_4 (1585, 9, 14);  /* Sep 24 */ 
   print_util_4 (1586, 9,  3);  /* Sep 13 */ 
   print_util_4 (1587, 9, 23);  /* Oct  3 */
     
   printf ("\n3. Test selected dates in Burnaby, page 329.\n\n"); 
   print_util_3 ();
     
   print_util_4 (1655, 9, 22);  /* Oct  2 */ 
   print_util_4 (1656, 9,  9);  /* Sep 19 */ 
   print_util_4 (1657, 8, 29);  /* Sep  8 */ 
   print_util_4 (1658, 9, 18);  /* Sep 28 */ 
   print_util_4 (1659, 9,  8);  /* Sep 18 */
     
   printf ("\n4. Test selected dates in Burnaby, page 331.\n\n"); 
   print_util_3 ();
     
   print_util_4 (1731, 9, 20);  /* Oct  1 */ 
   print_util_4 (1732, 9,  9);  /* Sep 20 */ 
   print_util_4 (1733, 8, 30);  /* Sep 10 */ 
   print_util_4 (1734, 9, 17);  /* Sep 28 */ 
   print_util_4 (1735, 9,  6);  /* Sep 17 */
     
   printf ("\n5. Test selected dates in Burnaby, page 333.\n\n"); 
   print_util_3 ();
     
   print_util_4 (1807, 9, 21);  /* Oct  3 */ 
   print_util_4 (1808, 9, 10);  /* Sep 22 */ 
   print_util_4 (1809, 8, 30);  /* Sep 11 */ 
   print_util_4 (1810, 9, 17);  /* Sep 29 */ 
   print_util_4 (1811, 9,  7);  /* Sep 19 */
     
   printf ("\n6. Test selected dates in Burnaby, page 337.\n\n"); 
   print_util_3 ();
     
   print_util_4 (1959, 9, 20);  /* Oct  3 */ 
   print_util_4 (1960, 9,  9);  /* Sep 22 */ 
   print_util_4 (1961, 8, 29);  /* Sep 11 */ 
   print_util_4 (1962, 9, 16);  /* Sep 29 */ 
   print_util_4 (1963, 9,  6);  /* Sep 19 */
     
   printf ("\n7. Test selected dates in Burnaby, page 339.\n\n"); 
   print_util_3 ();
     
   print_util_4 (2035, 9, 21);  /* Oct  4 */ 
   print_util_4 (2036, 9,  9);  /* Sep 22 */ 
   print_util_4 (2037, 8, 28);  /* Sep 10 */ 
   print_util_4 (2038, 9, 17);  /* Sep 30 */ 
   print_util_4 (2039, 9,  6);  /* Sep 19 */
     
   printf ("\n8. Test selected dates in Burnaby, page 343.\n\n"); 
   print_util_3 ();
     
   print_util_4 (2187, 9, 20);  /* Oct  4 */ 
   print_util_4 (2188, 9,  8);  /* Sep 22 */ 
   print_util_4 (2189, 8, 29);  /* Sep 12 */ 
   print_util_4 (2190, 9, 16);  /* Sep 30 */ 
   print_util_4 (2191, 9,  5);  /* Sep 19 */
     
   printf ("\n9. Test selected dates in Burnaby, page 345.\n\n"); 
   print_util_3 ();
     
   print_util_4 (2263, 9, 20);  /* Oct  5 */ 
   print_util_4 (2264, 9,  7);  /* Sep 22 */ 
   print_util_4 (2265, 8, 27);  /* Sep 11 */ 
   print_util_4 (2266, 9, 16);  /* Oct  1 */ 
   print_util_4 (2267, 9,  6);  /* Sep 21 */
     
   printf ("\n10. Test selected dates in Burnaby, page 347.\n\n"); 
   print_util_3 ();
     
   print_util_4 (2339, 9, 19);  /* Oct  5 */ 
   print_util_4 (2340, 9,  7);  /* Sep 23 */ 
   print_util_4 (2341, 8, 28);  /* Sep 13 */ 
   print_util_4 (2342, 9, 15);  /* Oct  1 */ 
   print_util_4 (2343, 9,  4);  /* Sep 20 */
     
   printf ("\n11. Test selected dates in Burnaby, page 349.\n\n"); 
   print_util_3 ();   
     
   print_util_4 (2397, 3, 28);  /* Apr 13 */ 
   print_util_4 (2398, 3, 17);  /* Apr  2 */ 
   print_util_4 (2399, 4,  6);  /* Apr 22 */ 
   print_util_4 (2400, 3, 26);  /* Apr 11 */ 
   print_util_4 (2401, 3, 15);  /* Mar 31 */
     
   printf ("\n12. Test selected dates in Burnaby, page 364.\n\n"); 
   print_util_3 ();
     
   print_util_4 (2999, 4,  3);  /* Apr 23 */ 
   print_util_4 (3000, 3, 22);  /* Apr 12 */ 
   print_util_4 (3001, 3, 10);  /* Mar 31 */ 
   print_util_4 (3002, 3, 30);  /* Apr 20 */ 
   print_util_4 (3003, 3, 19);  /* Apr  9 */
     
   printf ("\n13. Test offsets for years evenly divisible by 100.\n\n"); 
   print_util_3 ();   
     
   for (jdate.year = -4800; jdate.year < 3201; jdate.year += 100)
       print_util_4 (jdate.year, 3, 1);
     
   printf ("\n14. Test INT_MAX year boundary less 4712 offset.\n\n"); 
   print_util_1 ();
     
   print_util_2 (28055, 12, 30);
   print_util_2 (28055, 12, 31);
   print_util_2 (28056,  1,  1);
   print_util_2 (28056,  1,  2);
   print_util_2 (28056,  1,  3);
     
   printf ("\n15. Test INT_MAX boundary.\n\n"); 
   print_util_1 ();
     
   print_util_2 (32767, 12, 29);
   print_util_2 (32767, 12, 30);
   print_util_2 (32767, 12, 31);
     
   printf ("\nEnd of Julian proleptic to Julian Day conversion tests.\n");
     
   return;
}
     
void print_util_1 (void)
{
   printf ("Julian Pro.\n");
   printf ("Year  Mo Da   Julian Day\n"); 
   printf ("----- -- --   ----------\n\n");
     
   return;
}
     
void print_util_2 (int year, int month, int day) 
{
   double jd;
   struct DATE_INFO jdate;
     
   jdate.year = year;
   jdate.month = month;
   jdate.day = day;
     
   jd = julian_proleptic_to_JD0 (&jdate);  
   printf ("%5d %2d %2d   %10.1lf\n", 
           jdate.year, jdate.month, jdate.day, jd);
     
   return;          
}
     
void print_util_3 (void)
{
   printf ("Julian Pro.                 Gregorian \n"); 
   printf ("Year  Mo Da   Julian Day   Year  Mo Da\n"); 
   printf ("----- -- --   ----------   ----- -- --\n\n");
     
   return;
}
     
void print_util_4 (int year, int month, int day) 
{
   double jd;
   struct DATE_INFO jdate, gdate;
     
   jdate.year = year;
   jdate.month = month;
   jdate.day = day;
     
   jd = julian_proleptic_to_JD0 (&jdate);  
   gdate = JD0_to_date (jd);
   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d\n", 
           jdate.year, jdate.month, jdate.day, jd, 
           gdate.year, gdate.month, gdate.day);
     
   return;          
}
