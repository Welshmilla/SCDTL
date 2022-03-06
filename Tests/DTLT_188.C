/* dtlt_188.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests conversion functions for Julian Day number to and from
   Chinese date, using the binary Chinese date file format.
   
*/

#include <stdio.h>
#include "china_2.h"

void print_util_1 (double jd, char *file_name);
void print_util_2 (int dyn, int e, int n, int y, int m, int d, char *fn);
void print_util_3 (double jd, char *file_name);

void main (void)
{
   double jd;
   long jdl;
   char *cd15 = "CHDYN15.DAT";
   
   printf ("Tests of Chinese calendar date conversions to/from JD#.\n");
   printf ("Test 1. Test JD# to Chinese date - sample dates.\n");
   printf ("               ----- Chinese Date ------\n");
   printf ("Julian Day #   Dyn Emp Nh Year Month Day\n");
   printf ("------------   --- --- -- ---- ----- ---\n\n");

   print_util_1 (1801818.0, cd15);
   print_util_1 (1801819.0, cd15);
   print_util_1 (1801848.0, cd15);
   print_util_1 (1802144.0, cd15);
   print_util_1 (1802172.0, cd15);
   print_util_1 (1802173.0, cd15);
   print_util_1 (1810000.0, cd15);
   print_util_1 (1817500.0, cd15);
   print_util_1 (1817528.0, cd15);
   print_util_1 (1817529.0, cd15);
   
   printf ("\nTest 2. Test Chinese date to JD# - sample dates.\n");
   printf ("----- Chinese Date ------\n");
   printf ("Dyn Emp Nh Year Month Day   Julian Day #\n");
   printf ("--- --- -- ---- ----- ---   ------------\n\n");      

   print_util_2 (14, 1, 1, 1, 1, 1, cd15);
   print_util_2 (15, 1, 1, 1, 1, 1, cd15);
   print_util_2 (15, 1, 1, 1, 2, 1, cd15);
   print_util_2 (15, 1, 1, 1, 12, 1, cd15);
   print_util_2 (15, 1, 1, 1, 12, 29, cd15);
   print_util_2 (15, 1, 1, 2, 1, 1, cd15);
   print_util_2 (15, 2, 2, 6, 6, 2, cd15);
   print_util_2 (15, 2, 4, 1, 13, 1, cd15);
   print_util_2 (15, 2, 4, 1, 13, 29, cd15);
   print_util_2 (15, 2, 4, 1, 13, 30, cd15);
   print_util_2 (16, 1, 1, 1, 1, 1, cd15);

   printf ("\nTest 3. Test both conversions across month boundary.\n");
   printf ("               ----- Chinese Date ------\n");
   printf ("Julian Day #   Dyn Emp Nh Year Month Day   Julian Day #\n");
   printf ("------------   --- --- -- ---- ----- ---   ------------\n\n");

   for (jdl = 1806950L; jdl < 1806961L; jdl++)
       {
       jd = (double) jdl;
       print_util_3 (jd, cd15);
       }
       
   printf ("\nTest 5. Test both conversions across year boundary.\n");
   printf ("               ----- Chinese Date ------\n");
   printf ("Julian Day #   Dyn Emp Nh Year Month Day   Julian Day #\n");
   printf ("------------   --- --- -- ---- ----- ---   ------------\n\n");
   
   for (jdl = 1806565L; jdl < 1806576L; jdl++)
       {
       jd = (double) jdl;
       print_util_3 (jd, cd15);
       }
       
   printf ("\nTest 6. Test both conversions across nien hao boundary.\n");
   printf ("               ----- Chinese Date ------\n");
   printf ("Julian Day #   Dyn Emp Nh Year Month Day   Julian Day #\n");
   printf ("------------   --- --- -- ---- ----- ---   ------------\n\n");

   for (jdl = 1808015L; jdl < 1808026L; jdl++)
       {
       jd = (double) jdl;
       print_util_3 (jd, cd15);
       }
       
   printf ("\nTest 7. Test both conversions across emperor boundary.\n");
   printf ("               ----- Chinese Date ------\n");
   printf ("Julian Day #   Dyn Emp Nh Year Month Day   Julian Day #\n");
   printf ("------------   --- --- -- ---- ----- ---   ------------\n\n");

   for (jdl = 1802550L; jdl < 1802561L; jdl++)
       {
       jd = (double) jdl;
       print_util_3 (jd, cd15);
       }    

   printf ("\nEnd of Chinese date conversion function tests.\n");
     
   return;     
}

/* Auxiliary print files */

void print_util_1 (double jd, char *file_name)
{
   struct CHI_DATE_INFO cdate;

   cdate = JD0_to_chinese_date (jd, file_name);
   printf ("%12.1lf   %3d %3d %2d %4d %5d %3d\n", jd, cdate.dynasty,
           cdate.emperor, cdate.nien_hao, cdate.year, cdate.month,
           cdate.day);
   
   return;
}

void print_util_2 (int dyn, int e, int n, int y, int m, int d, char *fn)
{
   double jd;
   struct CHI_DATE_INFO cdate;

   cdate = make_chinese_date (dyn, e, n, y, m, d);
   jd = chinese_date_to_JD0 (&cdate, fn);
   printf ("%3d %3d %2d %4d %5d %3d   %12.1lf\n", cdate.dynasty,
           cdate.emperor, cdate.nien_hao, cdate.year, cdate.month,
           cdate.day, jd);
   
   return;
}

void print_util_3 (double jd, char *file_name)
{
   double jd2;
   struct CHI_DATE_INFO cdate;

   cdate = JD0_to_chinese_date (jd, file_name);
   jd2 = chinese_date_to_JD0 (&cdate, file_name);
   printf ("%12.1lf   %3d %3d %2d %4d %5d %3d   %12.1lf\n", 
           jd, cdate.dynasty, cdate.emperor, cdate.nien_hao, 
           cdate.year, cdate.month, cdate.day, jd2);
   
   return;
}
