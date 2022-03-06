/* dtlt_026.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the 'dehiyyoth', or 'rules of postponement', for the 
   Jewish calendar.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.
   
*/

#include <stdio.h>
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   int am;
   struct LUNATION rh, tm;
   
   printf ("Tests of Jewish calendar rules of postponement functions.\n\n");

/* Duplicates the Rosh Hashanah dates in Spier, pages 14-215. */
   
   printf ("1. Test of rules of postponement for Tishri 1.\n\n");
   printf ("           --- Date of  Rosh Hashanah ---\n");
   printf ("A.M. Year  Weeks   Days   Hours   Halakim   Day of Week\n");
   printf ("---------  -----   ----   -----   -------   -----------\n\n");
   
   for (am = 5660; am < 5761; am++)
       {
       tm = molad_tishri (am);
       rh = postponement (am, &tm);
       printf ("   %4d    %5d     %02d      %02d      %04d   %11s\n",
               am, rh.weeks, rh.days, rh.hours, rh.halakim,
               jewish_day_number_to_dow_name (rh.days)); 
       }
         
   printf ("\nEnd of Jewish calendar postponement rules test.\n");
   
   return;
}
