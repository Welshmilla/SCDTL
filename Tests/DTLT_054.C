/* dtlt_054.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of routine to convert Gregorian proleptic dates to their
   corresponding Julian Day numbers.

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

void main (void)
{
   struct DATE_INFO gdate;
   
   printf ("\nTest of Gregorian proleptic to JD0 conversion routines.\n\n");
   printf ("1. Test for zero point.\n");
   print_util_1 ();
   
   print_util_2 (-4712, 1, 1);
   print_util_2 (-4713, 11, 24);
   
   printf ("\n2. Test of Julian/Gregorian boundary.\n");
   print_util_3 ();
   
   gdate.year = 1582;
   gdate.month = 10;
   
   for (gdate.day = 1; gdate.day < 32; gdate.day++)
       print_util_4 (gdate.year, gdate.month, gdate.day);
   
   printf ("\n3. Test Table W in Spier, page 228.\n\n");
   print_util_3 ();   
   
   print_util_4 (934, 4,  8);  /* Apr  3 */
   print_util_4 (935, 3, 27);  /* Mar 22 */
   print_util_4 (936, 4, 14);  /* Apr  9 */
   print_util_4 (937, 4,  4);  /* Mar 30 */
   print_util_4 (938, 3, 25);  /* Mar 20 */
   print_util_4 (939, 4, 12);  /* Apr  7 */
   print_util_4 (940, 3, 31);  /* Mar 26 */
   print_util_4 (941, 4, 20);  /* Apr 15 */
   print_util_4 (942, 4, 10);  /* Apr  5 */
   print_util_4 (943, 3, 30);  /* Mar 25 */
   print_util_4 (944, 4, 16);  /* Apr 11 */
   print_util_4 (945, 4,  6);  /* Apr  1 */
   print_util_4 (946, 3, 26);  /* Mar 21 */
   print_util_4 (947, 4, 13);  /* Apr  8 */
   print_util_4 (948, 4,  2);  /* Mar 28 */
   print_util_4 (949, 3, 22);  /* Mar 17 */
   print_util_4 (950, 4, 11);  /* Apr  6 */
   print_util_4 (951, 3, 30);  /* Mar 25 */
   print_util_4 (952, 4, 18);  /* Apr 13 */

   printf ("\n4. Test zero offset in 3rd century.\n\n");
   print_util_3 ();
   
   print_util_4 (200, 2, 27);  /* offset = -1 */
   print_util_4 (200, 2, 28);  /* offset = -1 */
   print_util_4 (200, 3,  1);  /* offset = 0  */
   print_util_4 (200, 3,  2);  /* offset = 0  */
   
   print_util_4 (300, 2, 27);  /* offset = 0  */
   print_util_4 (300, 2, 28);  /* offset = 0  */
   print_util_4 (300, 3,  1);  /* offset = 1  */
   print_util_4 (300, 3,  2);  /* offset = 1  */
   
   printf ("\n5. Test offsets for start of Julian Day period.\n\n");
   print_util_3 ();
   
   print_util_4 (-4713, 11, 22);
   print_util_4 (-4713, 11, 23);
   print_util_4 (-4713, 11, 24);
   print_util_4 (-4713, 11, 25);
   print_util_4 (-4713, 11, 26);
   
   printf ("\n6. Test offsets for years evenly divisible by 100.\n\n");
   print_util_3 ();
   
   for (gdate.year = -4800; gdate.year < 3201; gdate.year += 100)
       print_util_4 (gdate.year, 3, 1);

   printf ("\nEnd of Gregorian proleptic to JD0 conversion tests.\n");
   
   return;       
}

void print_util_1 (void)
{
   printf (" Gregorian\n");
   printf ("Year  Mo Da   Julian Day\n");
   printf ("----- -- --   ----------\n\n");
   
   return;
}

void print_util_2 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   jd = gregorian_proleptic_to_JD0 (&date);
   printf ("%5d %2d %2d   %10.1lf\n", 
           date.year, date.month, date.day, jd);
   
   return;  
}

void print_util_3 (void)
{
   printf (" Gregorian                 --  Date --\n");
   printf ("Year  Mo Da   Julian Day   Year  Mo Da\n");
   printf ("----- -- --   ----------   ----- -- --\n\n");
   
   return;
}

void print_util_4 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO gdate, jdate;
   
   gdate.year = y;
   gdate.month = m;
   gdate.day = d;
 
   jd = gregorian_proleptic_to_JD0 (&gdate);
   jdate = JD0_to_date (jd);
   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d\n", 
           gdate.year, gdate.month, gdate.day, jd,
           jdate.year, jdate.month, jdate.day);
   
   return;  
}
