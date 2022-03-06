/* dtlt_149.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of the day name function for the Baha'i calendar.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "bahai_2.h" 

void main (void)
{
   int day;
   
   printf ("1. Test of day name routine for Baha'i calendar.\n");
   printf ("Day\n");
   printf ("Number     Name\n");
   printf ("------   ---------\n\n");
   
   for (day = 0; day < 21; day++)
       printf ("%6d   %9s\n", day, bahai_day_name (day));

   printf ("\nEnd of Baha'i day name routine calendar tests.\n");
          
   return;
}
