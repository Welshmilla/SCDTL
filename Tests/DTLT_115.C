/* dtlt_115.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests a 'martian_year_type ()' function, based on the Martian calendar.
*/

#include <stdio.h>
#include "mars_2.h"

void main (void)
{  
   double md0;
   int year, index;
   long mdl;
   void print_year (int year);
   
/* Shows repetition within mard and within 70-yar cycle */

   printf ("Test of Martian year type routine.\n\n");
   printf ("1. Test of Martian years 1 - 100.\n");
   printf ("Year    Year Type   DOW - 01 GAH   Year Class\n");
   printf ("-----   ---------   ------------   ----------\n\n");   
   
   for (year = 1; year < 101; year++)
       print_year (year);
       
   printf ("\n2. Test of Martian years on marbimill boundary.\n");
   printf ("Year    Year Type   DOW - 01 GAH   Year Class\n");
   printf ("-----   ---------   ------------   ----------\n\n");   
   
   for (year = 1995; year < 2006; year++)
       print_year (year);
       
   printf ("\n3. Test of Martian years at end of range.\n");
   printf ("Year    Year Type   DOW - 01 GAH   Year Class\n");
   printf ("-----   ---------   ------------   ----------\n\n");   
   
   print_year (32760);
   print_year (32761);
   print_year (32762);
   print_year (32763);
   print_year (32764);
   print_year (32765);
   print_year (32766);
   print_year (32767);

   printf ("\n4. Test of 70-yar yar type cycle and 2000-yar boundary.\n");
   printf ("Year    Year Type   DOW - 01 GAH   Year Class\n");
   printf ("-----   ---------   ------------   ----------\n\n");   
   
   for (year = 1; year < 2102; year += 70)
       print_year (year);
       
   printf ("\n5. Test 2000-yar boundaries and 14000-yar yar type cycle.\n");
   printf ("Year    Year Type   DOW - 01 GAH   Year Class\n");
   printf ("-----   ---------   ------------   ----------\n\n");   
   
   for (index = 0; index < 28001; index += 2000)
       {
       for (year = (1997 + index); year < (2004 + index); year++)
           print_year (year);
           
       printf ("\n");    
       }

   for (year = 31997; year < 32004; year++)
       print_year (year);

   printf ("\n6. Test of Martian day of week function.\n");
   printf ("   MD0       DOW Index   DOW Name \n");
   printf ("----------   ---------   ---------\n\n");   
   
   for (mdl = 1L; mdl < 23L; mdl++)
       {
       md0 = (double) mdl;
       index = day_of_week_index_MD0 (md0);
       printf ("%10.1lf   %9d   %9s\n", md0, index, day_of_week_name (index));
       }
          
   printf ("\nEnd of Martian year type routine test.\n");
   
   return;
}

/* Auxiliary print routine for main */

void print_year (int year)
{
   int index, type;
   double md0;
   struct DATE_INFO date;   

   type = martian_year_type (year);
   date = make_date (year, 1, 1);
   md0 = martian_date_to_MD0 (&date);
   index = day_of_week_index_MD0 (md0);
   printf ("%5d      %2d       %12s      ", 
           year, type, day_of_week_name (index));

   if (martian_leap_year (year))
      printf ("Leap\n");
   else
      printf ("Common\n");
         
   return;   
}
