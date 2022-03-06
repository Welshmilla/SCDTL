/* dtlt_052.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of Julian Day number to Julian proleptic calendar date 
   conversion routine.

   References are to "Elements of the Jewish and Muhammadan Calendars",
   Sherrard Burnaby, London, George Bells & Sons, 1901.
      
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_6.h"

void print_util (long jdl);
void print_util_2 (void);
void print_util_3 (void);
void print_util_4 (int year, int month, int day);
void print_util_5 (int year, int month, int day);
void print_util_6 (void);

void main (void)
{
   long jdl;
   struct DATE_INFO gdate;

/* Test the first 2 years */

   printf ("1a. Test the first two years.\n\n");
   print_util_2 ();

   print_util (-2L);
   print_util (-1L);
   print_util (0L);
   print_util (1L);
   print_util (2L);
   print_util (180L);
   print_util (365L);
   print_util (366L);
   print_util (367L);
   print_util (730L);
   print_util (731L);
   print_util (732L);
   print_util (1095L);
   print_util (1096L);
   print_util (1097L);
   print_util (1460L);
   print_util (1461L);
   print_util (1462L);
   print_util (2921L);
   print_util (2922L);
   print_util (2923L);

/* Test the Julian / Gregorian boundary */

   printf ("\n1b. Test the Julian/Gregorian boundary.\n\n");
   print_util_2 ();
      
   for (jdl = 2299150L; jdl < 2299171L; jdl++)
       print_util (jdl);
       
/* Test against selected published table dates in Burnaby */

   printf ("\n2. Test selected dates in Burnaby, page 327.\n\n");
   print_util_3 ();
   
   print_util_4 (1584, 9,  6);  /* Aug 27 */
   print_util_4 (1585, 9, 24);  /* Sep 14 */
   print_util_4 (1586, 9, 13);  /* Sep  3 */
   print_util_4 (1587, 10, 3);  /* Sep 23 */
   
   printf ("\n3. Test selected dates in Burnaby, page 329.\n\n");
   print_util_3 ();
   
   print_util_4 (1655, 10, 2);  /* Sep 22 */
   print_util_4 (1656, 9, 19);  /* Sep  9 */
   print_util_4 (1657, 9,  8);  /* Aug 29 */
   print_util_4 (1658, 9, 28);  /* Sep 18 */
   print_util_4 (1659, 9, 18);  /* Sep  8 */
   
   printf ("\n4. Test selected dates in Burnaby, page 331.\n\n");
   print_util_3 ();
   
   print_util_4 (1731, 10, 1);  /* Sep 20 */
   print_util_4 (1732, 9, 20);  /* Sep  9 */
   print_util_4 (1733, 9, 10);  /* Aug 30 */
   print_util_4 (1734, 9, 28);  /* Sep 17 */
   print_util_4 (1735, 9, 17);  /* Sep  6 */
 
   printf ("\n5. Test selected dates in Burnaby, page 333.\n\n");
   print_util_3 ();
      
   print_util_4 (1807, 10, 3);  /* Sep 21 */
   print_util_4 (1808, 9, 22);  /* Sep 10 */
   print_util_4 (1809, 9, 11);  /* Aug 30 */
   print_util_4 (1810, 9, 29);  /* Sep 17 */
   print_util_4 (1811, 9, 19);  /* Sep  7 */
 
   printf ("\n6. Test selected dates in Burnaby, page 337.\n\n");
   print_util_3 ();
   
   print_util_4 (1959, 10, 3);  /* Sep 20 */
   print_util_4 (1960, 9, 22);  /* Sep  9 */
   print_util_4 (1961, 9, 11);  /* Aug 29 */
   print_util_4 (1962, 9, 29);  /* Sep 16 */
   print_util_4 (1963, 9, 19);  /* Sep  6 */
 
   printf ("\n7. Test selected dates in Burnaby, page 339.\n\n");
   print_util_3 ();
   
   print_util_4 (2035, 10, 4);  /* Sep 21 */
   print_util_4 (2036, 9, 22);  /* Sep  9 */
   print_util_4 (2037, 9, 10);  /* Aug 28 */
   print_util_4 (2038, 9, 30);  /* Sep 17 */
   print_util_4 (2039, 9, 19);  /* Sep  6 */
 
   printf ("\n8. Test selected dates in Burnaby, page 343.\n\n");
   print_util_3 ();
      
   print_util_4 (2187, 10, 4);  /* Sep 20 */
   print_util_4 (2188, 9, 22);  /* Sep  8 */
   print_util_4 (2189, 9, 12);  /* Aug 29 */
   print_util_4 (2190, 9, 30);  /* Sep 16 */
   print_util_4 (2191, 9, 19);  /* Sep  5 */
   
   printf ("\n9. Test selected dates in Burnaby, page 345.\n\n");
   print_util_3 ();
      
   print_util_4 (2263, 10, 5);  /* Sep 20 */
   print_util_4 (2264, 9, 22);  /* Sep  7 */
   print_util_4 (2265, 9, 11);  /* Aug 27 */
   print_util_4 (2266, 10, 1);  /* Sep 16 */
   print_util_4 (2267, 9, 21);  /* Sep  6 */
   
   printf ("\n10. Test selected dates in Burnaby, page 347.\n\n");
   print_util_3 ();
   
   print_util_4 (2339, 10, 5);  /* Sep 19 */
   print_util_4 (2340, 9, 23);  /* Sep  7 */
   print_util_4 (2341, 9, 13);  /* Aug 28 */
   print_util_4 (2342, 10, 1);  /* Sep 15 */
   print_util_4 (2343, 9, 20);  /* Sep  4 */
   
   printf ("\n11. Test selected dates in Burnaby, page 349.\n\n");
   print_util_3 ();   
   
   print_util_4 (2397, 4, 13);  /* Mar 28 */
   print_util_4 (2398, 4,  2);  /* Mar 17 */
   print_util_4 (2399, 4, 22);  /* Apr  6 */
   print_util_4 (2400, 4, 11);  /* Mar 26 */
   print_util_4 (2401, 3, 31);  /* Mar 15 */
 
   printf ("\n12. Test selected dates in Burnaby, page 364.\n\n");
   print_util_3 ();
   
   print_util_4 (2999, 4, 23);  /* Apr  3 */
   print_util_4 (3000, 4, 12);  /* Mar 22 */
   print_util_4 (3001, 3, 31);  /* Mar 10 */
   print_util_4 (3002, 4, 20);  /* Mar 30 */
   print_util_4 (3003, 4,  9);  /* Mar 19 */
   
   printf ("\n13. Test offsets for years evenly divisible by 100.\n\n");
   print_util_6 ();   
   
   for (gdate.year = -4800; gdate.year < 3201; gdate.year += 100)
       print_util_5 (gdate.year, 3, 1);
   
   printf ("\nEnd of Julian Day to Julian proleptic conversion tests.\n");
   
   return;
}

void print_util (long jdl)
{
   double jd;
   struct DATE_INFO jdate;
 
   jd = (double) jdl; 
   jdate = JD0_to_julian_proleptic (jd);
   printf ("%10.1lf   %5d %2d %2d\n", 
           jd, jdate.year, jdate.month, jdate.day);
           
   return;          
}

void print_util_2 (void)
{
   printf ("             Julian Pro.\n");
   printf ("Julian Day   Year  Mo Da\n");
   printf ("----------   ----- -- --\n\n");
   
   return;
}

void print_util_3 (void)
{
   printf (" Gregorian                 Julian Pro.\n");
   printf ("Year  Mo Da   Julian Day   Year  Mo Da\n");
   printf ("----- -- --   ----------   ----- -- --\n\n");
   
   return;
}

void print_util_4 (int year, int month, int day)
{
   double jd;
   struct DATE_INFO jdate, gdate;
 
   gdate.year = year;
   gdate.month = month;
   gdate.day = day;
   
   jd = date_to_JD0 (&gdate);  
   jdate = JD0_to_julian_proleptic (jd);
   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d\n", 
           gdate.year, gdate.month, gdate.day, jd,
           jdate.year, jdate.month, jdate.day);
           
   return;          
}

void print_util_5 (int year, int month, int day)
{
   double jd;
   struct DATE_INFO jdate, date;
 
   date.year = year;
   date.month = month;
   date.day = day;
   
   jd = date_to_JD0 (&date);  
   jdate = JD0_to_julian_proleptic (jd);
   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d\n", 
           date.year, date.month, date.day, jd, 
           jdate.year, jdate.month, jdate.day);
           
   return;          
}

void print_util_6 (void)
{
   printf ("-- Input --                Julian Pro.\n");
   printf ("Year  Mo Da   Julian Day   Year  Mo Da\n");
   printf ("----- -- --   ----------   ----- -- --\n\n");
   
   return;
}
