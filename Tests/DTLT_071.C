/* dtlt_071.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests a 'year_type' function, based on the perpetual calendar in
   the "Western" calendar system.
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int year;
   void print_year (int year);

   printf ("Test of year type routine.\n\n");
   printf ("1. Test of Gregorian dates.\n\n");
   printf ("Year    Year Type   DOW - 01 JAN   Leap Year\n");
   printf ("-----   ---------   ------------   ---------\n\n");   
   
   for (year = 1901; year < 2001; year++)
       print_year (year);
       
   printf ("\n2. Test of Julian dates and Julian/Gregorian boundary.\n\n");
   printf ("Year    Year Type   DOW - 01 JAN   Leap Year\n");
   printf ("-----   ---------   ------------   ---------\n\n");   
   
   for (year = 1501; year < 1601; year++)
       print_year (year);
       
   printf ("\n3. Test of early B.C. dates.\n\n");
   printf ("Year    Year Type   DOW - 01 JAN   Leap Year\n");
   printf ("-----   ---------   ------------   ---------\n\n");   
   
   for (year = -4720; year < -4699; year++)
       print_year (year);
       
   printf ("\n4. Test of B.C. / A.D. boundary dates.\n\n");
   printf ("Year    Year Type   DOW - 01 JAN   Leap Year\n");
   printf ("-----   ---------   ------------   ---------\n\n");   
   
   for (year = -10; year < 11; year++)
       print_year (year);    
       
   printf ("\nEnd of year type routine test.\n");
   
   return;
}

/* Auxiliary print routine for main */

void print_year (int year)
{  
   double jd;
   int index, type;
   struct DATE_INFO date;   

   type = year_type (year);
   date = make_date (year, 1, 1);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   printf ("%4d      %2d       %12s      ", 
           year, type, day_of_week_name (index));

   if (year < 1582)
      {
      if (julian_leap_year (year))
         printf ("Yes\n");
      else
         printf ("No\n");   
      }
   else
      {
      if (gregorian_leap_year (year))
         printf ("Yes\n");
      else
         printf ("No\n");   
      }
      
   return;   
}
