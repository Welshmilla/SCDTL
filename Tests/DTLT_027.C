/* dtlt_027.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the 'length_of-year' function for the Jewish calendar.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.
   
*/

#include <stdio.h>
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   int am, length;
   
   printf ("Tests of Jewish calendar length-of-year function.\n\n");
   
/* Checked against Spier, pages 14 - 215. */
   
   printf ("\n1. Test of length of year for A.M. 5660 to 5760.\n\n");
   printf ("A.M. Year   Length\n");
   printf ("---------   ------\n\n");
   
   for (am = 5660; am < 5761; am++)
       {
       length = length_of_year (am);
       printf ("   %4d       %3d\n", am, length);
       }
        
   printf ("\n\nEnd of Jewish calendar length-of-year test.\n");
   
   return;
}
