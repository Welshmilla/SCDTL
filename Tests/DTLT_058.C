/* dtlt_058.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test program for Mayan calendar routines. References are to:
    
   1. "Breaking the Maya Code", Michael D. Coe, Thames and Hudson, 
   New York, 1992, ISBN 0-500-05061-9.
   
   2. "The Maya", Michael D. Coe, Frederick A. Praeger, New York,
   1966, no ISBN.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "maya_2.h"
#include "maya_3.h"

void print_util_1 (struct COMBO_DATE *normal_init, struct CR_DATE *crd,
                   struct DATE_INFO *wd);
                   
void main (void)
{
   struct CR_DATE crd;
   struct SC_DATE ahau4;
   struct HAAB_DATE cumhu8;
   struct COMBO_DATE normal_init;
   struct DATE_INFO wd;

   ahau4 = make_sc_date (4, 20);
   cumhu8 = make_haab_date (8, 18);
   normal_init = make_combo_date (&ahau4, &cumhu8);
   
   printf ("1. Test Coe, 'Breaking the Maya Code' date conversions.\n\n");
   
/* Coe says, page 275, Great Cycle began 13 AUG -3113. */   

   printf ("   Page 275, Great Cycle beginning date.\n");
   crd = make_cr_date (0, 0, 0, 0, 0);
   wd = make_date (-3113, 8, 13);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Coe says, page 9, 12.18.16.0.16 12 Cib 14 Uo = 14 MAY 1989. */   

   printf ("   Page 9, Modern date 14 MAY 1989.\n");
   crd = make_cr_date (12, 18, 16, 0, 16);
   wd = make_date (1989, 5, 14);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Coe says, page 275, 13.0.0.0.0 4 Ahau 3 Kankin = 23 DEC 2012. */

   printf ("   Page 275, Cycle ends 23 DEC 2012.\n");
   crd = make_cr_date (13, 0, 0, 0, 0);
   wd = make_date (2012, 12, 23);
   print_util_1 (&normal_init, &crd, &wd);
   
   printf ("\n2. Test Coe, 'The Maya' date conversions.\n\n");
   
/* Coe says, page 59, 7.16.3.2.13 = 09 DEC -35 */

   printf ("   Page 59, Early date 09 DEC 36 B.C.\n");
   crd = make_cr_date (7, 16, 3, 2, 13);
   wd = make_date (-35, 12, 9);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Coe says, pages 83-84, 9.1.1.10.10 = 18 MAR 457. */   

   printf ("   Pages 83-84, Early date 18 MAR 457.\n");
   crd = make_cr_date (9, 1, 1, 10, 10);
   wd = make_date (457, 3, 18);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Coe says, page 149, 13.0.0.0.0 = 24 DEC 2011. */

   printf ("   Page 149, Cycle ends 24 DEC 2011.\n");
   crd = make_cr_date (13, 0, 0, 0, 0);
   wd = make_date (2011, 12, 24);
   print_util_1 (&normal_init, &crd, &wd);
   
   printf ("\nEnd of Coe Maya calendar tests.\n");
     
   return;
}

void print_util_1 (struct COMBO_DATE *normal_init, struct CR_DATE *crd,
                   struct DATE_INFO *wd)
{
   char buff_m [81], buff_w [81];
   double jdm, jdw, diff1, diff2;
   long count;
   struct MAYA_DATE md;
     
   printf ("Offset       : %ld\n", JD_OFFSET);
   md = make_maya_date (normal_init, crd, normal_init);
   md = maya_date_end (&md);
   count = cr_date_to_long (crd);
   jdm = (double) (count + JD_OFFSET);
   format_maya_date_regular (&md, buff_m);
   printf ("Maya Date    : %37s   Julian Day : %10.1lf\n", buff_m, jdm);
   jdw = date_to_JD0 (wd);
   format_date_military (wd, buff_w);
   printf ("Western Date : %37s   Julian Day : %10.1lf\n", buff_w, jdw);
   diff1 = jdm - jdw;
   printf ("Difference     : %10.1lf\n", diff1);
   diff2 = (double) (JD_OFFSET) - diff1;
   printf ("Implied offset : %10.1lf\n\n", diff2); 
   
   return;
}
