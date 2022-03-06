/* dtlt_012.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'make_date', 'make_time' and 'validate_time_24' 
   functions.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int i;
   int yr, mo, da;
   int date_table [3] [3] = {{1991, 1, 13},
                             {1992, 11, 29},
                             {1450, 6, 4}
                            };
   struct DATE_INFO date;
      
   printf ("\nTest of make_date function.\n\n");
   printf ("1. Test of direct entry.\n");

   date = make_date (1582, 10, 4);
   printf ("Year : %4d  Month : %2d  Day : %2d\n", 
           date.year, date.month, date.day);
           
   printf ("\n2. Test of entry from variables.\n");

   yr = 1999;
   mo = 12;
   da = 31;
   date = make_date (yr, mo, da);
   printf ("Year : %4d  Month : %2d  Day : %2d\n", 
           date.year, date.month, date.day);
           
   printf ("\n3. Test of entry from table.\n");

   for (i = 0; i < 3; i++)
       {
       date = make_date (date_table [i] [0], 
                         date_table [i] [1],
                         date_table [i] [2]);
       printf ("Year : %4d  Month : %2d  Day : %2d\n", 
               date.year, date.month, date.day);
       }

   printf ("\nEnd of test of make functions.\n");
       
   return;  
}
