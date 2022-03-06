/* dtlt_046.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test program for Maya calendar routines.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "maya_2.h"
#include "maya_3.h"

void main (void)
{
   int i;
   char buff [81], buff_m [81], buff_w [81];
   struct CR_DATE crd, crd2;
   struct SC_DATE ahau4;
   struct HAAB_DATE cumhu8, zotz8;
   struct COMBO_DATE normal_init, alt_init;
   struct MAYA_DATE md, md2;
   struct DATE_INFO maya_day_0, d;

   void print_date_pairs (struct CR_DATE *cr, struct COMBO_DATE *cd);
   void print_days_after 
        (struct CR_DATE *cr, double n, struct COMBO_DATE *cd);
   void print_days_before 
        (struct CR_DATE *cr, double n, struct COMBO_DATE *cd);
   void print_days_between 
        (struct CR_DATE *cr1, struct CR_DATE *cr2, struct COMBO_DATE *cd);
   void print_alt_init 
        (struct CR_DATE *cr, struct COMBO_DATE *cd1, struct COMBO_DATE *cd2);
   void print_series_add 
        (struct CR_DATE *cr1, struct CR_DATE *cr2, struct COMBO_DATE *cd);
   void print_series_sub 
        (struct CR_DATE *cr1, struct CR_DATE *cr2, struct COMBO_DATE *cd);

   printf ("Test Maya date calculation and display routines.\n\n");
   ahau4 = make_sc_date (4, 20);
   cumhu8 = make_haab_date (8, 18);
   zotz8 = make_haab_date (8, 4);
   normal_init = make_combo_date (&ahau4, &cumhu8);
   alt_init = make_combo_date (&ahau4, &zotz8);
   
   printf ("1. Constants for Maya / Western date conversions.\n\n");
   
   printf ("Offset used     : %ld\n", JD_OFFSET);
   maya_day_0 = JD0_to_date ((double) JD_OFFSET);
   format_date_military (&maya_day_0, buff);
   printf ("Date for offset : %s\n", buff);
      
   printf ("\n2. Tests for date correlation.\n\n");
   printf ("          Maya Date                  Western Date\n");
   printf ("------------------------------------ ------------\n\n");
   
/* Test for 4 Ahau 8 Cumhu at zero */   
   crd = make_cr_date (0, 0, 0, 0, 0);
   print_date_pairs (&crd, &normal_init);

/* Morley, p227, says 2 Ahau 3 Uayeb */   
   crd = make_cr_date (2, 0, 0, 0, 0);
   print_date_pairs (&crd, &normal_init);

/* Coe, The Maya, p59 Stela 2, Chiapa de Corzo, 6 Ben, says '9 DEC 36 BC' */
   crd = make_cr_date (7, 16, 3, 2, 13);
   print_date_pairs (&crd, &normal_init);
   
/* Coe, The Maya, p62, Stela I, El Baul, 12 Eb, says 'A.D. 36' */   
   crd = make_cr_date (7, 19, 15, 7, 12);
   print_date_pairs (&crd, &normal_init);
   
/* Coe, Mexico, p94, Tuxtla Statuette, says 'A.D. 162' */   
   crd = make_cr_date (8, 6, 2, 4, 17);
   print_date_pairs (&crd, &normal_init);
   
/* Coe, The Maya, p75, Stela 29, Tikal, says 'A.D. 292' */
   crd = make_cr_date (8, 12, 14, 8, 15);
   print_date_pairs (&crd, &normal_init);
   
/* Coe, The Maya, p74, Leiden Plate, Puerto Barrios, says, 'A.D. 320' */      
   crd = make_cr_date (8, 14, 3, 1, 12);
   print_date_pairs (&crd, &normal_init);

/* Coe, The Maya, p83-84, says "March 18, 457" */
   crd = make_cr_date (9, 1, 1, 10, 10);
   print_date_pairs (&crd, &normal_init);
   
/* Coe, The Maya, p82, says, 'round off' to 'A.D. 600' */    
   crd = make_cr_date (9, 8, 0, 0, 0);
   print_date_pairs (&crd, &normal_init);
   
/* Thompson, Maya Hier. Writing, p304, says 10 Ahau 7 Yaxkin */   
   crd = make_cr_date (9, 12, 0, 0, 0);   
   print_date_pairs (&crd, &normal_init);
   
/* Thompson, Maya Hier. Writing, p304-5, says 8 Ahau 7 Uo */   
   crd = make_cr_date (9, 13, 0, 0, 0);   
   print_date_pairs (&crd, &normal_init);   
   
 /* Thompson, Maya Hier. Writing, p304-5, says 7 Muluc 1 Kankin */   
   crd = make_cr_date (9, 15, 12, 6, 9);   
   print_date_pairs (&crd, &normal_init);     
   
/* Thompson, Maya Hier. Writing, p304-5, says 9 Ahau 7 Mol */   
   crd = make_cr_date (9, 19, 0, 0, 0);   
   print_date_pairs (&crd, &normal_init);   
   
 /* Thompson, Maya Hier. Writing, p304-5, says 5 Ahau 2 Kayab */   
   crd = make_cr_date (10, 1, 0, 0, 0);   
   print_date_pairs (&crd, &normal_init);  

/* Coe, The Maya, p115, says 'A.D. 889' */   
   crd = make_cr_date (10, 3, 0, 0, 0);
   print_date_pairs (&crd, &normal_init);
   
/* Coe, The Maya, p108, building in Puuc, Yucatan, says 'A.D. 905' */   
   crd = make_cr_date (10, 3, 17, 12, 1);
   print_date_pairs (&crd, &normal_init);

/* Coe, The Maya, p109, says 'A.D. 987' */   
   crd = make_cr_date (10, 8, 0, 0, 0);
   print_date_pairs (&crd, &normal_init);
   
/* Test for completion of Great Cycle. Coe, "The Maya", p149, 24 DEC 2011 */   
   crd = make_cr_date (13, 0, 0, 0, 0);
   print_date_pairs (&crd, &normal_init);

   printf ("\n\n3. Tests of Maya date routines.\n\n");
   printf ("System date:\n");
   md = maya_date_today ();
   format_maya_date_regular (&md, buff_m);
   d = maya_date_to_date (&md);
   format_date_military (&d, buff_w);
   printf ("%s %s\n", buff_m, buff_w);

   printf ("\n4. Tests of N days after a date.\n");
   
/* Morley, p167, should be 9.12.10.5.12 4 Eb 10 Yax */

   crd = make_cr_date (0, 0, 0, 0, 0);
   print_days_after (&crd, 1386112.0, &normal_init);
   
/* Morley, p165, should be 9.18.10.0.0 10 Ahau 8 Zac */

   crd = make_cr_date (9, 18, 5, 0, 0);
   print_days_after (&crd, 1800.0, &normal_init);
   
   printf ("\n5. Tests of N days before a date.\n");
   
/* Morley, p168, should be 0.0.0.0.0 4 Ahau 8 Cumhu */

   crd = make_cr_date (9, 15, 0, 0, 0);
   print_days_before (&crd, 1404000.0, &normal_init);
   
/* Morley, p171, should be 9.12.5.0.0 3 Ahau 3 Xul */

   crd = make_cr_date (9, 12, 10, 0, 0);
   print_days_before (&crd, 1800.0, &normal_init);
   
   printf ("\n6. Tests of days between dates.\n");
   
/* Morley, p181, should be 14 days */

   crd = make_cr_date (1, 18, 5, 4, 0);
   crd2 = make_cr_date (1, 18, 5, 3, 6);
   print_days_between (&crd, &crd2, &normal_init);

   printf ("\n7. Tests of alternate initial date.\n");
   
/* Morley, p203-204 , Stela C, Quirigua */
   
   printf ("Stela C, Quirigua.\n");
   crd = make_cr_date (13, 0, 0, 0, 0);
   print_alt_init (&crd, &normal_init, &alt_init);

/* Morley, p204-207, Temple of the Cross, Palenque */
   
   printf ("Temple of the Cross, Palenque.\n");
   crd = make_cr_date (12, 19, 13, 4, 0);
   print_alt_init (&crd, &normal_init, &alt_init);
   
   printf ("\n8. Test of adding secondary series to dates.\n");
   
/* Morley, p207-209, Lintel 21, Yaxchilan -> 9.16.1.0.9 7 Muluc 17 Tzec */
   
   crd = make_cr_date (9, 0, 19, 2, 4);
   crd2 = make_cr_date (0, 15, 1, 16, 5);
   print_series_add (&crd, &crd2, &normal_init);
   
/* 
   Morley, p210-211, Stela 1, Piedras Negras, 9.12.2.0.16 5 Cib 14 Yaxkin
   plus 4515 days -> 9.12.14.10.11 9 Chuen 9 Kankin.
*/      

   crd = make_cr_date (9, 12, 2, 0, 16);
   crd2 = make_cr_date (0, 0, 12, 9, 15);
   print_series_add (&crd, &crd2, &normal_init);
                     
   printf ("\nTest of subtracting series from dates.\n");
   
/* 
   Morley, p213-216, Stela K, Quirigua 9.18.15.0.0 3 Ahau 3 Yax minus
   210 days -> 9.18.14.7.10 1 Oc 18 Kayab.
*/
   
   crd = make_cr_date (9, 18, 15, 0, 0);
   crd2 = make_cr_date (0, 0, 0, 10, 10);
   print_series_sub (&crd, &crd2, &normal_init);

/* 
   Morley, p216-217, Stela J, Quirigua 9.14.13.4.17 12 Caban 5 Kayab
   minus 4223 days -> 9.15.5.0.0 10 Ahau 8 Chen.
*/ 
                       
   crd = make_cr_date (9, 15, 5, 0, 0);                 
   crd2 = make_cr_date (0, 0, 11, 13, 3);                 
   print_series_sub (&crd, &crd2, &normal_init);
                     
   printf ("\n9. Bishop Landa test.\n");

/* 
   Morley, p45, states that Bishop Diego de Landa wrote that the
   first day of Pop 'always' fell on the 16th of July (Julian calendar).
   Since the Maya did not intercalate days, and the Julian calendar does,
   no synchronization of dates between the two calendars can last for 
   more than four years. The error is useful in determining the actual
   correspondence between the two calendars, since Landa wrote in 1553.
*/
   
   for (i = 1540; i < 1567; i++)
       {
       d = make_date (i, 7, 16);
       md = date_to_maya_date (&d);
       format_date_military (&d, buff_w);
       format_maya_date_regular (&md, buff_m);
       printf ("%s = %s\n", buff_w, buff_m);
       }

/* 
   J. Eric S. Thompson, in "Maya Hieroglyphic Writing", University of
   Oklahoma Press, Norman, OK, 1975, ISBN 0-8061-0447-3, provides (page 305)
   the following date correspondences for his correlation:

   11.16.12.0.0  4 Ahau  7 Zip  = 31 August 1551
   11.16.13.0.0 13 Ahau  2 Zip  = 25 August 1552
   11.16.14.0.0  9 Ahau 17 Uo   = 20 August 1553
   
   In addition, on page 303, he says the best double Aztec-European
   double date is that of 1 Couatl for the surrender of Cuauhtemoc on
   13 August 1521, given by several sources. 1 Couatl corresponds to
   1 Chicchan in the Maya calendar. The 11,660 days between 13 August 1521
   and 16 July 1553 can also be added in the Maya calendar, to give
   13 Chicchan as the equivalent of 16 July 1553, which is the basis
   for his correlation.
*/

   printf ("\n10. Test of Thompson correlation.\n\n");
   d = make_date (1551, 8, 31);
   md = date_to_maya_date (&d);
   format_date_military (&d, buff_w);
   format_maya_date_regular (&md, buff_m);
   printf ("%s = %s\n", buff_w, buff_m);
   
   d = make_date (1552, 8, 25);
   md = date_to_maya_date (&d);
   format_date_military (&d, buff_w);
   format_maya_date_regular (&md, buff_m);
   printf ("%s = %s\n", buff_w, buff_m);   

   d = make_date (1553, 8, 20);
   md = date_to_maya_date (&d);
   format_date_military (&d, buff_w);
   format_maya_date_regular (&md, buff_m);
   printf ("%s = %s\n", buff_w, buff_m);
   
   d = make_date (1553, 7, 16);
   md = date_to_maya_date (&d);
   format_date_military (&d, buff_w);
   format_maya_date_regular (&md, buff_m);
   printf ("%s = %s\n", buff_w, buff_m);
   
   d = make_date (1521, 8, 13);
   md = date_to_maya_date (&d);
   format_date_military (&d, buff_w);
   format_maya_date_regular (&md, buff_m);
   printf ("%s = %s\n", buff_w, buff_m);

   d = make_date (1553, 7, 16);
   md = date_to_maya_date (&d);
   d = make_date (1521, 8, 13);
   md2 = date_to_maya_date (&d);
   printf ("Days between last 2 dates : %10.1lf\n", 
           days_between_maya_dates (&md, &md2));

/* 
   Morley supplies data from several tables from Goodman, which
   contain the Long Counts for a given SC and haab date. These
   data are found on pages 243, 247 and 248. In addition, Table
   XVII on page 239 contains a list of inter-related dates on
   some Quirigua stelae, which can be used for the same purpose,
   of verifying the correspondence of the SC and haab with the LC.
*/

   printf ("\n11. Test of Table XVII page 239 in Morley.\n\n");
   printf ("          Maya Date                  Western Date\n");
   printf ("------------------------------------ ------------\n\n");
   
   crd = make_cr_date (9, 14, 13, 4, 17);  /* 12 Caban 5 Kayab */
   print_date_pairs (&crd, &normal_init);

   crd = make_cr_date (9, 15, 0, 0, 0);    /* 4 Ahau 13 Yax */ 
   print_date_pairs (&crd, &normal_init);

   crd = make_cr_date (9, 15, 5, 0, 0);    /* 10 Ahau 8 Chen */
   print_date_pairs (&crd, &normal_init);

   crd = make_cr_date (9, 15, 6, 14, 6);   /* 6 Cimi 4 Tzec */
   print_date_pairs (&crd, &normal_init);

   crd = make_cr_date (9, 15, 9, 14, 6);   /* 7 Cimi 9 Zotz */
   print_date_pairs (&crd, &normal_init);

   crd = make_cr_date (9, 15, 10, 0, 0);   /* 3 Ahau 3 Mol */
   print_date_pairs (&crd, &normal_init);

   crd = make_cr_date (9, 16, 5, 0, 0);    /* 8 Ahau 8 Zotz */
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 16, 10, 0, 0);   /* 1 Ahau 3 Zip */
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 16, 11, 13, 1);  /* 11 Imix 19 Muan */
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 17, 0, 0, 0);    /* 13 Ahau 18 Cumhu */
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 17, 15, 0, 0);   /* 5 Ahau 3 Muan */
   print_date_pairs (&crd, &normal_init);
   
   printf ("\n12. Test of Goodman table data in Morley.\n\n");
   printf ("          Maya Date                  Western Date\n");
   printf ("------------------------------------ ------------\n\n");
   
/* Page 243 - all dates are 1 Muluc 2 Kankin */
   
   crd = make_cr_date (9, 0, 16, 5, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 3, 9, 0, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 6, 1, 13, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 8, 14, 8, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 11, 7, 3, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 13, 19, 16, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 16, 12, 11, 9); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 19, 5, 6, 9); 
   print_date_pairs (&crd, &normal_init);
   
   printf ("\n");
   
/* Page 247 - all dates are 12 Caban 5 Kayab */
   
   crd = make_cr_date (9, 1, 9, 11, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 4, 2, 6, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 6, 15, 1, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 9, 7, 14, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 12, 0, 9, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 14, 13, 4, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 17, 5, 17, 17); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 19, 18, 12, 17); 
   print_date_pairs (&crd, &normal_init);
   
   printf ("\n");
      
/* Page 248 - all dates are 1 Ahau 8 Zip */
   
   crd = make_cr_date (9, 0, 8, 11, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 3, 1, 6, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 5, 14, 1, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 8, 6, 14, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 10, 19, 9, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 13, 12, 4, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 16, 4, 17, 0); 
   print_date_pairs (&crd, &normal_init);
   
   crd = make_cr_date (9, 18, 17, 12, 0); 
   print_date_pairs (&crd, &normal_init);
   
   printf ("\nEnd of Maya calendar tests.\n");
     
   return;
}

/* auxiliary routine for main () */

void print_date_pairs (struct CR_DATE *cr, struct COMBO_DATE *init)
{
   struct MAYA_DATE md;
   struct DATE_INFO d;
   char buff_m [81], buff_w [81];   

   md = make_maya_date (init, cr, init);
   md = maya_date_end (&md);
   format_maya_date_regular (&md, buff_m);
   d = maya_date_to_date (&md);
   format_date_military (&d, buff_w);
   printf ("%s %s\n", buff_m, buff_w);
   
   return;
}

/* auxiliary print routine for main */

void print_days_after (struct CR_DATE *cr, double n, struct COMBO_DATE *init)
{
   struct MAYA_DATE md, md2;
   char buff_m [81], buff_w [81];

   md = make_maya_date (init, cr, init);
   md = maya_date_end (&md);
   format_maya_date_regular (&md, buff_m);
   md2 = maya_date_N_days_after_date (n, &md);
   format_maya_date_regular (&md2, buff_w);
   printf ("Date 1     : %s\n", buff_m);
   printf ("Date 2     : %s\n", buff_w);
   printf ("Difference : %10.1lf\n\n", n);
   
   return;
}

/* auxiliary print routine for main */

void print_days_before (struct CR_DATE *cr, double n, struct COMBO_DATE *init)
{
   struct MAYA_DATE md, md2;
   char buff_m [81], buff_w [81];

   md = make_maya_date (init, cr, init);
   md = maya_date_end (&md);
   format_maya_date_regular (&md, buff_m);
   md2 = maya_date_N_days_before_date (n, &md);
   format_maya_date_regular (&md2, buff_w);
   printf ("Date 1     : %s\n", buff_m);
   printf ("Date 2     : %s\n", buff_w);
   printf ("Difference : %10.1lf\n\n", n);
   
   return;
}

/* auxiliary print routine for main */

void print_days_between 
     (struct CR_DATE *cr1, struct CR_DATE *cr2, struct COMBO_DATE *init)
{
   char buff_m [81], buff_w [81];
   double n;
   struct MAYA_DATE md, md2;
 
   md = make_maya_date (init, cr1, init);
   md = maya_date_end (&md);
   format_maya_date_regular (&md, buff_m);
   md2 = make_maya_date (init, cr2, init);
   md2 = maya_date_end (&md2);
   format_maya_date_regular (&md2, buff_w);
   n = days_between_maya_dates (&md, &md2);
   printf ("Date 1     : %s\n", buff_m);
   printf ("Date 2     : %s\n", buff_w);
   printf ("Difference : %10.1lf days\n\n", n); 
   
   return;
}

/* auxiliary print routine for main */

void print_alt_init 
     (struct CR_DATE *cr, struct COMBO_DATE *n, struct COMBO_DATE *a)
{
   char buff_m [81];
   struct MAYA_DATE md;

   printf ("Date assuming normal initial date.\n");
   md = make_maya_date (n, cr, n);
   md = maya_date_end (&md);
   format_maya_date_full (&md, buff_m);
   printf ("%s\n", buff_m);
   printf ("Date assuming alternate initial date.\n");
   md = make_maya_date (a, cr, a);
   md = maya_date_end (&md);
   format_maya_date_full (&md, buff_m);
   printf ("%s\n\n", buff_m);
   
   return;
}

/* auxiliary print routine for main */

void print_series_add 
     (struct CR_DATE *cr1, struct CR_DATE *cr2, struct COMBO_DATE *init)
{
   struct MAYA_DATE md, md2;
   char buff [81], buff_m [81], buff_w [81];
   long n;

   md = make_maya_date (init, cr1, init);
   md = maya_date_end (&md);
   format_maya_date_regular (&md, buff_m);
   format_cr_date (cr2, buff);
   n = cr_date_to_long (cr2);
   md2 = maya_date_N_days_after_date ((double) n, &md);
   format_maya_date_regular (&md2, buff_w);
   printf ("Date 1 : %s\n", buff_m);
   printf ("Plus   : %s\n", buff);
   printf ("Date 2 : %s\n\n", buff_w);
   
   return;
}

/* auxiliary print routine for main */

void print_series_sub 
     (struct CR_DATE *cr1, struct CR_DATE *cr2, struct COMBO_DATE *init)
{
   struct MAYA_DATE md, md2;
   long n;
   char buff [81], buff_m [81], buff_w [81];

   md = make_maya_date (init, cr1, init);
   md = maya_date_end (&md);
   format_maya_date_regular (&md, buff_m);
   format_cr_date (cr2, buff);
   n = cr_date_to_long (cr2);
   md2 = maya_date_N_days_before_date ((double) n, &md);
   format_maya_date_regular (&md2, buff_w);
   printf ("Date 1 : %s\n", buff_m);
   printf ("Less   : %s\n", buff);
   printf ("Date 2 : %s\n\n", buff_w);
   
   return;
}
