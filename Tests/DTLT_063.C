/* dtlt_063.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date and day calculation functions for the Maya 
   calendar system.
   
*/

#include <stdio.h>
#include "maya_2.h"

void print_util_1 (void);
void print_util_2 (int cyc1, int kat1, int tun1, int uin1, int kin1, 
                   int cyc2, int kat2, int tun2, int uin2, int kin2);
void print_util_3 (struct MAYA_DATE *md);
void print_util_4 (struct MAYA_DATE *md);
void print_util_5 (double n, int cyc, int kat, int tun, int uin, int kin);
void print_util_6 (double n, int cyc, int kat, int tun, int uin, int kin);
void print_util_7 (void);
void print_util_8 (double jd);
void print_util_9 (struct MAYA_DATE *md);

void main (void)
{
   char buff [81];
   double jd;  
   struct MAYA_DATE md;
   
   printf ("Test of date and day Maya calendar calculation functions.\n");
   printf ("1. Test of date today.\n");

   md = maya_date_today ();
   format_maya_date_regular (&md, buff);   
   printf ("%s\n", buff);
              
   printf ("\n2. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (9, 15, 0, 0, 0, 9, 14, 19, 17, 19);     /* +1 day */
   print_util_2 (9, 15, 0, 0, 0, 9, 15,  0,  0,  0);     /*  0 day */
   print_util_2 (9, 15, 0, 0, 0, 9, 15,  0,  0,  1);     /* -1 day */
   
   printf ("\n");
   
/* Difference = the offset of the Maya calendar from JD# 0 in "maya_1.h" */
   
   md = maya_date_today ();
   print_util_2 (md.cnt.cycle, md.cnt.katun, md.cnt.tun, 
                 md.cnt.uinal, md.cnt.kin, 0, 0, 0, 0, 0);
   
   printf ("\n3. Test days since date.\n");
   print_util_1 ();

/* Difference since yesterday = +1 */

   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);
   jd -= 1.0;
   md = JD0_to_maya_date (jd);
   print_util_3 (&md);

/* Difference since today = 0 */
   
   md = maya_date_today ();
   print_util_3 (&md);
 
/* Difference since tomorrow = -1 */
   
   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);
   jd += 1.0;
   md = JD0_to_maya_date (jd);
   print_util_3 (&md);   
 
/* Difference = JD# of today - offset in "maya_1.h" */
 
   md.cnt.cycle = 0;
   md.cnt.katun = 0;
   md.cnt.tun = 0;
   md.cnt.uinal = 0;
   md.cnt.kin = 0;
   print_util_3 (&md);
   
   printf ("\n4. Test days until date.\n");
   print_util_1 ();

/* Difference until yesterday = -1 */

   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);
   jd -= 1.0;
   md = JD0_to_maya_date (jd);
   print_util_4 (&md);

/* Difference until today = 0 */
   
   md = maya_date_today ();
   print_util_4 (&md);
 
/* Difference until tomorrow = +1 */
   
   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);
   jd += 1.0;
   md = JD0_to_maya_date (jd);
   print_util_4 (&md);   
 
/* Difference = -(JD# of today - offset in "maya_1.h") */
 
   md.cnt.cycle = 0;
   md.cnt.katun = 0;
   md.cnt.tun = 0;
   md.cnt.uinal = 0;
   md.cnt.kin = 0;
   print_util_4 (&md);   

   printf ("\n5. Test of date N days after date.\n");
   print_util_1 ();

   print_util_5 (    -1.0, 9, 15, 0, 0, 0);  /* 9.14.19.17.19 */
   print_util_5 (     0.0, 9, 15, 0, 0, 0);  /* 9.15.00.00.00 */
   print_util_5 (     1.0, 9, 15, 0, 0, 0);  /* 9.15.00.00.01 */
   print_util_5 (    20.0, 9, 15, 0, 0, 0);  /* 9.15.00.01.00 */
   print_util_5 (   360.0, 9, 15, 0, 0, 0);  /* 9.15.01.00.00 */
   print_util_5 (  7200.0, 9, 15, 0, 0, 0);  /* 9.16.00.00.00 */
   print_util_5 (144000.0, 9, 15, 0, 0, 0);  /* 10.15.00.00.00 */

/* Date = today when N = JD# of today less offset in "maya_1.h" */

   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);
   jd -= (double) JD_OFFSET;  
   print_util_5 (jd, 0, 0, 0, 0, 0);
   
   printf ("\n6. Test of date N days before date.\n");
   print_util_1 ();

   print_util_5 (    -1.0, 9, 15, 0, 0, 0);  /* 9.14.19.17.19 */
   print_util_5 (     0.0, 9, 15, 0, 0, 0);  /* 9.15.00.00.00 */
   print_util_5 (     1.0, 9, 15, 0, 0, 0);  /* 9.15.00.00.01 */
   print_util_5 (    20.0, 9, 15, 0, 0, 0);  /* 9.15.00.01.00 */
   print_util_5 (   360.0, 9, 15, 0, 0, 0);  /* 9.15.01.00.00 */
   print_util_5 (  7200.0, 9, 15, 0, 0, 0);  /* 9.16.00.00.00 */
   print_util_5 (144000.0, 9, 15, 0, 0, 0);  /* 10.15.00.00.00 */
   
/* 
   Date = 0.0.0.0.0 when N = JD# of today less offset in "maya_1.h".
*/

   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);
   jd -= (double) JD_OFFSET;
   md = maya_date_today ();
   print_util_6 (jd, md.cnt.cycle, md.cnt.katun, md.cnt.tun, 
                 md.cnt.uinal, md.cnt.kin);

   printf ("\n7. Test of JD0 to Maya date conversion.\n");
   print_util_7 ();

   print_util_8 (0.0);
   
   jd = (double) JD_OFFSET;
   print_util_8 (jd);
   
   jd = (double) (JD_OFFSET + 1L);
   print_util_8 (jd);
   
   jd = (double) (JD_OFFSET + 20L);
   print_util_8 (jd);
   
   jd = (double) (JD_OFFSET + 360L);
   print_util_8 (jd);
   
   jd = (double) (JD_OFFSET + 7200L);
   print_util_8 (jd);
   
   jd = (double) (JD_OFFSET + 144000L);
   print_util_8 (jd);
   
   print_util_8 (2299160.0);
   print_util_8 (2299161.0);
   
   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);   
   print_util_8 (jd);
   
   print_util_8 (2879964.0);
   print_util_8 (2879965.0);
   print_util_8 (2879966.0);

   printf ("\n8. Test of Maya date to JD0 conversion.\n");
   print_util_7 ();
  
   md = JD0_to_maya_date (0.0); 
   print_util_9 (&md);
   
   jd = (double) JD_OFFSET;
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = (double) (JD_OFFSET + 1L);
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = (double) (JD_OFFSET + 20L);
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = (double) (JD_OFFSET + 360L);
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = (double) (JD_OFFSET + 7200L);
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = (double) (JD_OFFSET + 144000L);
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = 2299160.0;
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);

   jd = 2299161.0;
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);   
   
   md = maya_date_today ();
   jd = maya_date_to_JD0 (&md);   
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = 2879964.0;
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);
   
   jd = 2879965.0;
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);

   jd = 2879966.0;
   md = JD0_to_maya_date (jd); 
   print_util_9 (&md);

   printf ("\nEnd of Maya calendar date and day function tests.\n");
 
   return;   
}

void print_util_1 (void)
{
   printf ("<------ Date 1 ---------> <------ Date 2 --------->\n");
   printf ("Cy Ka Tu Ui Ki Julian Day Cy Ka Tu Ui Ki Julian Day Difference");
   printf ("\n");
   printf ("-- -- -- -- -- ---------- -- -- -- -- -- ---------- ----------");
   printf ("\n\n");
      
   return;
}

void print_util_2 (int cyc1, int kat1, int tun1, int uin1, int kin1, 
                   int cyc2, int kat2, int tun2, int uin2, int kin2)
{
   double jd1, jd2, diff;
   struct MAYA_DATE md1, md2;
   
   md1.cnt.cycle = cyc1;
   md1.cnt.katun = kat1;
   md1.cnt.tun = tun1;
   md1.cnt.uinal = uin1;
   md1.cnt.kin = kin1;
   
   md2.cnt.cycle = cyc2;
   md2.cnt.katun = kat2;
   md2.cnt.tun = tun2;
   md2.cnt.uinal = uin2;
   md2.cnt.kin = kin2;
   
   jd1 = maya_date_to_JD0 (&md1);
   jd2 = maya_date_to_JD0 (&md2);   
   diff = days_between_maya_dates (&md1, &md2);

   printf ("%2d %2d %2d %2d %2d %10.1lf %2d %2d %2d %2d %2d %10.1lf %10.1lf\n",
           md1.cnt.cycle, md1.cnt.katun, md1.cnt.tun, 
           md1.cnt.uinal, md1.cnt.kin, jd1, 
           md2.cnt.cycle, md2.cnt.katun, md2.cnt.tun, 
           md2.cnt.uinal, md2.cnt.kin, jd2, diff);
           
   return;          
}

void print_util_3 (struct MAYA_DATE *md2)
{
   double jd1, jd2, diff;
   struct MAYA_DATE md1;
   
   md1 = maya_date_today ();
   jd1 = maya_date_to_JD0 (&md1);
   jd2 = maya_date_to_JD0 (md2);   
   diff = days_since_maya_date (md2);

   printf ("%2d %2d %2d %2d %2d %10.1lf %2d %2d %2d %2d %2d %10.1lf %10.1lf\n",
           md1.cnt.cycle, md1.cnt.katun, md1.cnt.tun, 
           md1.cnt.uinal, md1.cnt.kin, jd1, 
           md2->cnt.cycle, md2->cnt.katun, md2->cnt.tun, 
           md2->cnt.uinal, md2->cnt.kin, jd2, diff);
           
   return;          
}

void print_util_4 (struct MAYA_DATE *md2)
{
   double jd1, jd2, diff;
   struct MAYA_DATE md1;
   
   md1 = maya_date_today ();
   jd1 = maya_date_to_JD0 (&md1);
   jd2 = maya_date_to_JD0 (md2);   
   diff = days_until_maya_date (md2);

   printf ("%2d %2d %2d %2d %2d %10.1lf %2d %2d %2d %2d %2d %10.1lf %10.1lf\n",
           md1.cnt.cycle, md1.cnt.katun, md1.cnt.tun, 
           md1.cnt.uinal, md1.cnt.kin, jd1, 
           md2->cnt.cycle, md2->cnt.katun, md2->cnt.tun, 
           md2->cnt.uinal, md2->cnt.kin, jd2, diff);
              
   return;          
}

void print_util_5 (double n, int cyc1, int kat1, int tun1, int uin1, int kin1)
{
   double jd1, jd2, diff;
   struct MAYA_DATE md1, md2;
   
   md1.cnt.cycle = cyc1;
   md1.cnt.katun = kat1;
   md1.cnt.tun = tun1;
   md1.cnt.uinal = uin1;
   md1.cnt.kin = kin1;
   
   md2 = maya_date_N_days_after_date (n, &md1);
   jd1 = maya_date_to_JD0 (&md1);
   jd2 = maya_date_to_JD0 (&md2);   
   diff = jd2 - jd1;

   printf ("%2d %2d %2d %2d %2d %10.1lf %2d %2d %2d %2d %2d %10.1lf %10.1lf\n",
           md1.cnt.cycle, md1.cnt.katun, md1.cnt.tun, 
           md1.cnt.uinal, md1.cnt.kin, jd1, 
           md2.cnt.cycle, md2.cnt.katun, md2.cnt.tun, 
           md2.cnt.uinal, md2.cnt.kin, jd2, diff);
              
   return;          
}

void print_util_6 (double n, int cyc2, int kat2, int tun2, int uin2, int kin2)
{
   double jd1, jd2, diff;
   struct MAYA_DATE md1, md2;
   
   md2.cnt.cycle = cyc2;
   md2.cnt.katun = kat2;
   md2.cnt.tun = tun2;
   md2.cnt.uinal = uin2;
   md2.cnt.kin = kin2;
      
   md1 = maya_date_N_days_before_date (n, &md2);
   jd1 = maya_date_to_JD0 (&md1);
   jd2 = maya_date_to_JD0 (&md2);   
   diff = jd2 - jd1;

   printf ("%2d %2d %2d %2d %2d %10.1lf %2d %2d %2d %2d %2d %10.1lf %10.1lf\n",
           md1.cnt.cycle, md1.cnt.katun, md1.cnt.tun, 
           md1.cnt.uinal, md1.cnt.kin, jd1, 
           md2.cnt.cycle, md2.cnt.katun, md2.cnt.tun, 
           md2.cnt.uinal, md2.cnt.kin, jd2, diff);
           
   return;          
}

void print_util_7 (void)
{
   printf ("              Maya Date                Julian Day\n ");
   printf ("-------------------------------------- ----------\n\n");
      
   return;
}

void print_util_8 (double jd)
{
   char buff [81];
   struct MAYA_DATE md;
   
   md = JD0_to_maya_date (jd);
   format_maya_date_regular (&md, buff);   
   printf ("%38s  %10.1lf\n", buff, jd);
   
   return;
}

void print_util_9 (struct MAYA_DATE *md)
{
   char buff [81];
   double jd;
   
   jd = maya_date_to_JD0 (md);
   format_maya_date_regular (md, buff);   
   printf ("%38s  %10.1lf\n", buff, jd);
   
   return;
}
