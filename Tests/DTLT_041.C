/* dtlt_041.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of Gauss's formulae for finding the date of Jewish Rosh Hashanah
   and Pesah, or Passover.
   
   Information derived from "Elements of the Jewish and Muhammadan
   Calendars", Sherrard Burnaby, London, 1901. Chapter 8, pages 219-239.

   Burnaby gives a reference to "Berechnung des Judischen Osterfestes",
   published in the "Monatliche Correspondenz vom Freyherrn von Zach", 
   b. 5, p 435, Gotha, 1802. Gauss is the author of the paper.
   
   Burnaby says the formula is given "without any demonstration of the
   method by which it was obtained". In other words, Gauss is up to his
   usual tricks. A demonstration, however, is supplied, again according
   to Burnaby, by M. le Chevalier Casa Gresy, in the "Correspondance
   Astronomique, etc. du Baron de Zach", tom i, p 556, Genes, 1818.
   
   Burnaby also states that the formula is given by Dr. Adolf Schwarz, 
   in "Der Judische Kalendar", page 72 (Breslau, 1872), but again, without
   demonstration.
   
   This test prints Gauss's dates and the actual dates for Table W, 
   page 228, in "The Comprehensive Hebrew Calendar", Arthur Spier, 
   Behrman House, Inc., New York, 1952.
*/

#include <stdio.h>
#include <math.h>
#include "scdtl_2.h"
#include "jewish_2.h"
#include "jewish_3.h"

struct DATE_INFO tishri_1_gauss (int am);
struct DATE_INFO passover_gauss (int am);

/* Code starts */

void main (void)
{
   double jd;
   int am;
   struct DATE_INFO jdate, t1a, t1g, n15a, n15g;

   printf ("Test of Gauss formulae for Tishri 1 and Nisan 15.\n\n");
   printf ("1. Test of Spier, page 228, Table W\n");
   printf ("Years A. M. 4694 to 4712 (Saadia Gaon)\n");
   printf ("       ------ Tishri 1 -------   ------ Nisan 15 -------\n");
   printf ("       - Actual -   -  Gauss -   - Actual -   -  Gauss -\n");
   printf ("Year   Year Mo Da   Year Mo Da   Year Mo Da   Year Mo Da\n");
   printf ("----   ---- -- --   ---- -- --   ---- -- --   ---- -- --\n\n");

   for (am = 4694; am < 4713; am++)
       {
       jdate = rosh_hashanah_begin (am);
       jd = jewish_date_to_JD0 (&jdate);
       t1a = JD0_to_date (jd);
       jdate = passover_begin (am);
       jd = jewish_date_to_JD0 (&jdate);
       n15a = JD0_to_date (jd);
       
       t1g = tishri_1_gauss (am);
       n15g = passover_gauss (am);

       printf ("%4d   %4d %2d %2d   %4d %2d %2d",
               am, t1a.year, t1a.month, t1a.day, 
               t1g.year, t1g.month, t1g.day);
       printf ("   %4d %2d %2d   %4d %2d %2d\n",
               n15a.year, n15a.month, n15a.day, 
               n15g.year, n15g.month, n15g.day);             
       }
       
   printf ("\n2. Test of Spier, page 228, Table V\n");
   printf ("Years A. M. 5701 to 5719. Gauss converted to Gregorian.\n");
   printf ("       ------ Nisan 15 -------\n");
   printf ("       - Actual -   -  Gauss -\n");
   printf ("Year   Year Mo Da   Year Mo Da\n");
   printf ("----   ---- -- --   ---- -- --\n\n");

   for (am = 5701; am < 5720; am++)
       {
       jdate = passover_begin (am);
       jd = jewish_date_to_JD0 (&jdate);
       n15a = JD0_to_date (jd);
       
       n15g = passover_gauss (am);
       jd = date_to_JD0 (&n15g);
/* Gregorian correction for 20th century */       
       jd += 13.0;              
       n15g = JD0_to_date (jd);
       
       printf ("%4d   %4d %2d %2d   %4d %2d %2d\n",
               am, n15a.year, n15a.month, n15a.day, 
               n15g.year, n15g.month, n15g.day);
       }       
      
   printf ("\nEnd of Gaussian routines for Jewish calendar dates test.\n");
   
   return;
}

/* 
   This routine accepts a year in the Jewish calendar, Anno Mundi, and
   returns the date for Tishri 1 in the proleptic Julian calendar system. 
   That is, the date returned is expressed in the Julian calendar system, 
   even for dates in the Gregorian calendar time frame (after 04 OCT 1582).
   
   In addition, this routine does not apply ALL of the rules of 
   postponement, and can return dates which are in error by several days.
   The days of Sunday, Wednesday and Friday are forbidden for Tishri 1.

   This formula is found on page 224 of Burnaby as formula (I).
   
   Formula (II) is found on page 225, and gives the Julian calendar date
   for Tishri 1, given a year in the Julian civil calendar system. This
   formula is:
   
           183.0955877 + 0.25 * b + 1.5542418 * a - 0.003177794 * y
   
   where 'y' is the Julian year. The same caveats regarding the 
   postponement rules and accuracy apply. Both formulae find the 'Mth'
   day of March, reckoned from March 1, inclusive, of the corresponding
   Julian year. Burnaby denotes 'y' as 'B'. Note that B = H - 3760, and
   this change affects only the constant in the equation. The two formulae
   are entirely equivalent.
   
   To make this routine completely useful, it needs two additional pieces
   of code:
   
   1. Correction to include the effects of the missing 'dehiyyoth', or 
      rules of postponement, for Tishri 1.
      
   2. Correction to convert proleptic Julian dates to the correct 
      Gregorian dates, for dates after 04 OCT 1582.
*/

struct DATE_INFO tishri_1_gauss (int am)
{
   double h, a, b, mt;
   int year, eday, stop, m;
   int tab [13] = {0, 31, 59, 90, 120, 151, 181, 
                   212, 243, 273, 304, 334, 365};
   struct DATE_INFO jdate;
   
   year = am - 1;
   
   if (year < 1)
      year = 1;
         
   h = (double) year;
   a = fmod ( ((12.0 * h) + 17.0), 19.0);
   b = fmod (h, 4.0);
   mt = 195.0440932 + 0.25 * b + 1.5542418 * a - 0.003177794 * h;

   jdate.year = year - 3760;
   
   if ( (jdate.year % 4) == 0)
      {
      for (m = 2; m < 13; m++)
          tab [m] += 1;
      }
      
   eday = (int) mt + tab [2];
   
   m = 0;
   stop = 0;

   while (stop == 0)
         {
         m++;
         
         if (eday <= tab [m])
            {
            jdate.month = m;
            jdate.day = eday - tab [m - 1];
            stop = 1;
            }
         }

   return (jdate);            
}

/* 
   This routine accepts a year in the Jewish calendar, Anno Mundi, and
   returns the date for Passover (Nisan 15) in the proleptic Julian 
   calendar system. That is, the date returned is expressed in the Julian 
   calendar system, even for dates in the Gregorian calendar time frame 
   (after 04 OCT 1582).
   
   In addition, this routine does not apply ALL of the rules of 
   postponement, and can return dates which are in error by several days.
   The days of Monday, Wednesday and Friday are forbidden for Passover.

   This formula is found on page 225 of Burnaby as formula (III).
   
   Formula (IV) is found on page 225, and gives the Julian calendar date
   for Nisan 15, given a year in the Julian civil calendar system. This
   formula is:
   
           20.0955877 + 0.25 * b + 1.5542418 * a - 0.003177794 * y
   
   where 'y' is the Julian year. The same caveats regarding the 
   postponement rules and accuracy apply. Both formulae find the 'Mth'
   day of March, reckoned from March 1, inclusive, of the corresponding
   Julian year. Burnaby denotes 'y' as 'B'. Note that B = H - 3760, and
   this change affects only the constant in the equation. The two formulae
   are entirely equivalent.
   
   To make this routine completely useful, it needs two additional pieces
   of code:
   
   1. Correction to include the effects of the missing 'dehiyyoth', or 
      rules of postponement, for Tishri 1, which affect the calculation
      of any date in a year, including Passover.
      
   2. Correction to convert proleptic Julian dates to the correct 
      Gregorian dates, for dates after 04 OCT 1582.
*/

struct DATE_INFO passover_gauss (int am)
{
   double h, a, b, po;
   int year, eday, stop, m;
   int tab [13] = {0, 31, 59, 90, 120, 151, 181, 
                   212, 243, 273, 304, 334, 365};
   struct DATE_INFO jdate;
   
   year = am;
   
   if (year < 1)
      year = 1;
         
   h = (double) year;
   a = fmod ( ((12.0 * h) + 17.0), 19.0);
   b = fmod (h, 4.0);
   po = 32.0440932 + 0.25 * b + 1.5542418 * a - 0.003177794 * h;

   jdate.year = year - 3760;
   
   if ( (jdate.year % 4) == 0)
      {
      for (m = 2; m < 13; m++)
          tab [m] += 1;
      }
      
   eday = (int) po + tab [2];
   
   m = 0;
   stop = 0;

   while (stop == 0)
         {
         m++;
         
         if (eday <= tab [m])
            {
            jdate.month = m;
            jdate.day = eday - tab [m - 1];
            stop = 1;
            }
         }

   return (jdate);            
}
