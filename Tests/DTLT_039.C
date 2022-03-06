/* dtlt_039.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of Julian Day to Jewish date conversion routine.

   This test 'round trips' the dates for Rosh Hashanah and Passover
   for the years A.M. 1 to A.M. 10000.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"
#include "jewish_3.h"

/* Code starts */

void main (void)
{
   double jd;
   int am;
   struct DATE_INFO date_in, date_out;
   
   printf ("Test of Julian Day to Jewish date conversion routine.\n");
   printf ("The dates for Rosh Hashanah and Passover, for the years\n");
   printf ("A.M. 1 to A.M. 10000, with round trip discrepancy check.\n\n");

   for (am = 1; am < 10001; am++)
       {
       date_in = rosh_hashanah_begin (am);
       jd = jewish_date_to_JD0 (&date_in);
       date_out = JD0_to_jewish_date (jd);
       
       if ( (date_in.year != date_out.year) || 
            (date_in.month != date_out.month) ||
            (date_in.day != date_out.day) )
          {  
          printf ("Discrepancy found for Rosh Hashanah.\n");
          printf ("Date In  : Year : %5d %2d %2d\n", 
                  date_in.year, date_in.month, date_in.day);
          printf ("Date Out : Year : %5d %2d %2d\n", 
                  date_out.year, date_out.month, date_out.day);
          }
                  
       date_in = passover_begin (am);
       jd = jewish_date_to_JD0 (&date_in);
       date_out = JD0_to_jewish_date (jd);
       
       if ( (date_in.year != date_out.year) || 
            (date_in.month != date_out.month) ||
            (date_in.day != date_out.day) )
          {  
          printf ("Discrepancy found for Passover.\n");
          printf ("Date In  : Year : %5d %2d %2d\n", 
                  date_in.year, date_in.month, date_in.day);
          printf ("Date Out : Year : %5d %2d %2d\n", 
                  date_out.year, date_out.month, date_out.day);        
          }
       }
   
   printf ("\nEnd of JD# to Jewish date conversion tests.\n");
   
   return;
}
