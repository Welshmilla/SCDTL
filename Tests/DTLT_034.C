/* dtlt_034.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of conversions for dates in the Islamic calendar to and from 
   the equivalent Western calendar date.

   References are to 'Handbook of Oriental History', C. H. Philips,
   editor, Offices of the Royal Historical Society, London, 1951.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "islam_2.h"

/* Code starts */

void main (void)
{
   double jd;
   struct DATE_INFO idate, wdate;

/* This test repeats the dates given in Philips, pages 33 - 40. */
   
   printf ("Test of Muharram 1 for A.H. 1 to 1421.\n\n");
   printf ("A.H.    Western\n");
   printf ("Year   Year Mn Da\n");
   printf ("----   ---- -- --\n\n");
   
   idate.month = 1;
   idate.day = 1;
   
   for (idate.year = 1; idate.year < 1422; idate.year++)
       {
       jd = islamic_date_to_JD0 (&idate);
       wdate = JD0_to_date (jd);
       printf ("%4d   %4d %2d %2d\n",
               idate.year, wdate.year, wdate.month, wdate.day);
       }

   printf ("\nEnd of Islamic calendar Philips conversion tests.\n");
   
   return;
}
