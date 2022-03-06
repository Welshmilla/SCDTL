/* dtlt_003.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'days_in_month' function.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int i, days;
   
   printf ("\nTest of days_in_month function.\n\n");
   printf ("Month number   Days in month\n");
   printf ("------------   -------------\n\n");

   for (i = -2; i < 16; i++)
       {
       days = days_in_month (i);
       printf ("     %2d              %2d\n", i, days);
       }
      
   printf ("\nEnd of test of days_in_month function.\n");
       
   return;  
}
