/* dtlt_059.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test program for Mayan calendar routines. References are to:
    
   1. "A Forest of Kings", Linda Schele and David Friedel, William Morrow
   & Co., New York, 1990, ISBN 0-688-07456-1.
   
   2. "Maya Cosmos"; David Friedel, Linda Schele, Joy Parker; William
   Morrow and Company, New York, 1993, ISBN 0-688-10081-3. (Note that
   the LC CIP data erroneously gives ISBN "0-888-10081-3".).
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
   
   printf ("1. Test 'Forest of Kings' date conversions.\n\n");
   
/* Page 82, Great Cycle began 11 AUG -3113. */   

   printf ("   Page 82, Great Cycle begins 11 AUG -3113.\n");
   crd = make_cr_date (0, 0, 0, 0, 0);
   wd = make_date (-3113, 8, 11);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Page 82, 13.0.0.0.0 4 Ahau 3 Kankin = 23 DEC 2012. */

   printf ("   Page 82, Cycle ends 23 DEC 2012.\n");
   crd = make_cr_date (13, 0, 0, 0, 0);
   wd = make_date (2012, 12, 23);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Page 83, 12.19.6.15.0 9 Ahau 8 Kankin = 01 JAN 2000. */

   printf ("   Page 83, 01 JAN 2000.\n");
   crd = make_cr_date (12, 19, 6, 15, 0);
   wd = make_date (2000, 1, 1);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Page 141, 8.12.14.8.15 13 Men 3 Zip = 08 JUL 292 */

   printf ("   Page 141, 08 JUL 292.\n");
   crd = make_cr_date (8, 12, 14, 8, 15);
   wd = make_date (292, 7, 8);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Pages 142-3, 8.14.3.1.12 1 Eb ? ? = 17 SEP 320. */

   printf ("   Pages 142-3, 17 SEP 320.\n");
   crd = make_cr_date (8, 14, 3, 1, 12);
   wd = make_date (320, 9, 17);
   print_util_1 (&normal_init, &crd, &wd);

/* Page 144, 8.14.10.13.15 = 11 APR 328 */

   printf ("   Page 144, 11 APR 328.\n");
   crd = make_cr_date (8, 14, 10, 13, 15);
   wd = make_date (328, 4, 11);
   print_util_1 (&normal_init, &crd, &wd);
      
/* Pages 144-5, 8.17.1.4.12 11 Eb 15 Mac = 16 JAN 378. */

   printf ("   Pages 144-5, 16 JAN 378.\n");
   crd = make_cr_date (8, 17, 1, 4, 12);
   wd = make_date (378, 1, 16);
   print_util_1 (&normal_init, &crd, &wd);

/* Page 153, 8.18.0.0.0 = 08 JUL 396 */

   printf ("   Page 153, 08 JUL 396.\n");
   crd = make_cr_date (8, 18, 0, 0, 0);
   wd = make_date (396, 7, 8);
   print_util_1 (&normal_init, &crd, &wd);

/* Page 158, 9.3.10.0.0 = 09 DEC 504 */

   printf ("   Page 158, 09 DEC 504.\n");
   crd = make_cr_date (9, 3, 10, 0, 0);
   wd = make_date (504, 12, 9);
   print_util_1 (&normal_init, &crd, &wd);
   
/* Page 158, 8.18.15.11.0 = 27 NOV 411 */

   printf ("   Page 158, 27 NOV 411.\n");
   crd = make_cr_date (8, 18, 15, 11, 0);
   wd = make_date (411, 11, 27);
   print_util_1 (&normal_init, &crd, &wd);   

/* Page 158, 9.13.3.9.18 = 17 SEP 695 */

   printf ("   Page 158, 17 SEP 695.\n");
   crd = make_cr_date (9, 13, 3, 9, 18);
   wd = make_date (695, 9, 17);
   print_util_1 (&normal_init, &crd, &wd);

/* 
   Page 168, "Time Sequence of the History of the Caracol-Tikal-Naranjo Wars" 
*/

   printf ("   Page 168, Time Sequence Table.\n");
   crd = make_cr_date (9, 5, 3, 9, 15);
   wd = make_date (537, 12, 31);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 5, 12, 0, 4);
   wd = make_date (546, 5, 7);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 5, 19, 1, 2);
   wd = make_date (553, 4, 18);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 6, 2, 1, 11);
   wd = make_date (556, 4, 11);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 6, 3, 9, 15);
   wd = make_date (557, 9, 17);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 6, 8, 4, 2);
   wd = make_date (562, 5, 1);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 9, 4, 16, 2);
   wd = make_date (618, 3, 9);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 9, 5, 13, 8);
   wd = make_date (619, 1, 9);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 9, 13, 4, 4);
   wd = make_date (626, 5, 28);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 9, 14, 3, 5);
   wd = make_date (627, 5, 4);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 9, 17, 11, 14);
   wd = make_date (630, 10, 4);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 9, 18, 16, 3);
   wd = make_date (631, 12, 27);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 10, 3, 2, 12);
   wd = make_date (636, 3, 4);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 10, 4, 16, 2);
   wd = make_date (637, 11, 24);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 10, 10, 0, 0);
   wd = make_date (642, 12, 6);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 10, 12, 11, 2);
   wd = make_date (645, 7, 5);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 10, 16, 16, 19);
   wd = make_date (649, 10, 9);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 11, 11, 9, 17);
   wd = make_date (664, 3, 2);
   print_util_1 (&normal_init, &crd, &wd);

   crd = make_cr_date (9, 12, 9, 17, 16);
   wd = make_date (682, 5, 6);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 12, 10, 5, 12);
   wd = make_date (682, 8, 30);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 12, 13, 17, 7);
   wd = make_date (686, 4, 6);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 12, 15, 13, 7);
   wd = make_date (688, 1, 6);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 0, 0, 0);
   wd = make_date (692, 3, 18);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 1, 3, 19);
   wd = make_date (693, 5, 31);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 1, 4, 19);
   wd = make_date (693, 6, 20);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 1, 9, 5);
   wd = make_date (693, 9, 14);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 1, 13, 14);
   wd = make_date (693, 12, 12);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 2, 16, 0);
   wd = make_date (695, 2, 1);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 3, 7, 18);
   wd = make_date (695, 8, 8);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 3, 8, 11);
   wd = make_date (695, 8, 21);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 3, 9, 18);
   wd = make_date (695, 9, 17);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 3, 13, 15);
   wd = make_date (695, 12, 3);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 6, 2, 0);
   wd = make_date (698, 3, 27);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 6, 4, 17);
   wd = make_date (698, 5, 23);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 6, 10, 4);
   wd = make_date (698, 9, 7);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 7, 3, 8);
   wd = make_date (699, 4, 19);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 10, 0, 0);
   wd = make_date (702, 1, 26);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 18, 4, 16);
   wd = make_date (710, 3, 23);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 18, 9, 15);
   wd = make_date (710, 6, 28);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 13, 19, 6, 3);
   wd = make_date (711, 4, 12);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 14, 0, 0, 0);
   wd = make_date (711, 12, 5);
   print_util_1 (&normal_init, &crd, &wd);
   
   crd = make_cr_date (9, 14, 0, 10, 0);
   wd = make_date (712, 6, 18);
   print_util_1 (&normal_init, &crd, &wd);

   printf ("\nEnd of 'Forest of Kings' Maya calendar tests.\n");
     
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
