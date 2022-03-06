/* dtlt_055.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of routine to convert Julian Day numbers to their corresponding 
   Gregorian proleptic calendar dates.

   Reference is to "The Comprehensive Hebrew Calendar", Arthur A. Spier,
   Behrman House, Inc., New York, 1952.   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_6.h"

void print_util_1 (void);
void print_util_2 (int y, int m, int d);
void print_util_3 (void);
void print_util_4 (int y, int m, int d);
void print_util_5 (long jdl);

void main (void)
{
   long jdl;
   struct DATE_INFO date;
   
   printf ("\nTest of JD0 to Gregorian proleptic conversion routines.\n\n");
   printf ("1. Test for zero point.\n");
   print_util_1 ();
   
   print_util_2 (-4712, 1, 1);
   print_util_2 (-4712, 2, 8);
   
   printf ("\n2. Test of Julian/Gregorian boundary.\n");
   print_util_1 ();
   
   for (jdl = 2299146L; jdl < 2299179L; jdl++)
       print_util_5 (jdl);

   printf ("\n3. Test Table W in Spier, page 228.\n\n");
   print_util_3 ();   
   
   print_util_4 (934, 4,  3);  /* Apr  8 */
   print_util_4 (935, 3, 22);  /* Mar 27 */
   print_util_4 (936, 4,  9);  /* Apr 14 */
   print_util_4 (937, 3, 30);  /* Apr  4 */
   print_util_4 (938, 3, 20);  /* Mar 25 */
   print_util_4 (939, 4,  7);  /* Apr 12 */
   print_util_4 (940, 3, 26);  /* Mar 31 */
   print_util_4 (941, 4, 15);  /* Apr 20 */
   print_util_4 (942, 4,  5);  /* Apr 10 */
   print_util_4 (943, 3, 25);  /* Mar 30 */
   print_util_4 (944, 4, 11);  /* Apr 16 */
   print_util_4 (945, 4,  1);  /* Apr  6 */
   print_util_4 (946, 3, 21);  /* Mar 26 */
   print_util_4 (947, 4,  8);  /* Apr 13 */
   print_util_4 (948, 3, 28);  /* Apr  2 */
   print_util_4 (949, 3, 17);  /* Mar 22 */
   print_util_4 (950, 4,  6);  /* Apr 11 */
   print_util_4 (951, 3, 25);  /* Mar 30 */
   print_util_4 (952, 4, 13);  /* Apr 18 */

   printf ("\n4. Test zero offset in 3rd century.\n\n");
   print_util_3 ();
   
   print_util_4 (200, 2, 27);  /* offset = -1 */
   print_util_4 (200, 2, 28);  /* offset = -1 */
   print_util_4 (200, 2, 29);  /* offset = -1 */
   print_util_4 (200, 3,  1);  /* offset = 0  */
   print_util_4 (200, 3,  2);  /* offset = 0  */
   
   print_util_4 (300, 2, 27);  /* offset = 0  */
   print_util_4 (300, 2, 28);  /* offset = 0  */
   print_util_4 (300, 2, 29);  /* offset = 0  */
   print_util_4 (300, 3,  1);  /* offset = 1  */
   print_util_4 (300, 3,  2);  /* offset = 1  */
   
   printf ("\n5. Test offsets for start of Julian Day period.\n\n");
   print_util_3 ();
   
   print_util_4 (-4713, 12, 30);
   print_util_4 (-4713, 12, 31);
   print_util_4 (-4712,  1,  1);
   print_util_4 (-4712,  1,  2);
   print_util_4 (-4712,  1,  3);
   
   printf ("\n6. Test offsets for years evenly divisible by 100.\n\n");
   print_util_3 ();
   
   for (date.year = -4800; date.year < 3201; date.year += 100)
       print_util_4 (date.year, 3, 1);

   printf ("\nEnd of JD0 to Gregorian proleptic conversion tests.\n");
   
   return;       
}

void print_util_1 (void)
{
   printf ("              Gregorian \n");
   printf ("Julian Day   Year  Mo Da\n");
   printf ("----------   ----- -- --\n\n");
   
   return;
}

void print_util_2 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO date, gdate;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   jd = date_to_JD0 (&date);
   gdate = JD0_to_gregorian_proleptic (jd);
   printf ("%10.1lf   %5d %2d %2d\n", 
           jd, gdate.year, gdate.month, gdate.day);
   
   return;  
}

void print_util_3 (void)
{
   printf (" -- Date --                 Gregorian \n");
   printf ("Year  Mo Da   Julian Day   Year  Mo Da\n");
   printf ("----- -- --   ----------   ----- -- --\n\n");
   
   return;
}

void print_util_4 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO gdate, date;
   
   date.year = y;
   date.month = m;
   date.day = d;

   jd = date_to_JD0 (&date); 
   gdate = JD0_to_gregorian_proleptic (jd);
   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d\n", 
           date.year, date.month, date.day, jd,
           gdate.year, gdate.month, gdate.day);
   
   return;  
}

void print_util_5 (long jdl)
{
   double jd;
   struct DATE_INFO gdate;
   
   jd = (double) jdl;
   gdate = JD0_to_gregorian_proleptic (jd);
   printf ("%10.1lf   %5d %2d %2d\n", 
           jd, gdate.year, gdate.month, gdate.day);
   
   return;  
}
