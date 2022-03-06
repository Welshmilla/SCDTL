/* dtlt_008.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Test bed for the functions which are related to the day of the week. 
   This includes the 'day_of_week_index', 'day_of_week_index_JD0' and
   'day_of_week_name' functions.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   int i, index;
   double jd;
   struct DATE_INFO date_in;
   
   printf ("\nTest of day of the week functions.\n\n");
   printf ("1. Test of the day_of_week_name function.\n\n");
   printf ("Index    Day Name\n");
   printf ("-----   ----------\n\n");

   for (i = -2; i < 9; i++)
       printf ("  %2d     %s\n", i, day_of_week_name (i));

   printf ("\n2. Test of the day_of_week_index function.\n");
   printf ("   Test of Julian-Gregorian calendar boundary.\n\n");
   printf ("------ Date ------\n");
   printf ("Year   Month   Day   Index    Day Name\n");
   printf ("----   -----   ---   -----   ----------\n\n");
   
   date_in.year = 1582;
   date_in.month = 10;
   
   for (i = 1; i < 32; i++)
       {
       date_in.day = i;
       index = day_of_week_index (&date_in);
       printf ("%4d    %2d      %2d    %2d     %10s\n", 
               date_in.year, date_in.month, date_in.day, 
               index, day_of_week_name (index)
              ); 
       }
       
   printf ("\n3. Test of the day_of_week_index function.\n");
   printf ("   Test of Gregorian calendar year boundary.\n\n");
   printf ("------ Date ------\n");
   printf ("Year   Month   Day   Index    Day Name\n");
   printf ("----   -----   ---   -----   ----------\n\n");
   
   date_in.year = 1995;
   date_in.month = 12;
   
   for (i = 25; i < 32; i++)
       {
       date_in.day = i;
       index = day_of_week_index (&date_in);
       printf ("%4d    %2d      %2d    %2d     %10s\n", 
               date_in.year, date_in.month, date_in.day, 
               index, day_of_week_name (index)
              ); 
       }
       
   date_in.year = 1996;
   date_in.month = 1;
   
   for (i = 1; i < 11; i++)
       {
       date_in.day = i;
       index = day_of_week_index (&date_in);
       printf ("%4d    %2d      %2d    %2d     %10s\n", 
               date_in.year, date_in.month, date_in.day, 
               index, day_of_week_name (index)
              ); 
       }      

   printf ("\n4. Test of the day_of_week_index_JD0 function.\n");
   printf ("   Test of Julian-Gregorian calendar boundary.\n\n");
   printf ("------ Date ------\n");
   printf ("Year   Month   Day   Index    Day Name    Julian Day\n");
   printf ("----   -----   ---   -----   ----------   ----------\n\n");
   
   date_in.year = 1582;
   date_in.month = 10;
   
   for (i = 1; i < 32; i++)
       {
       date_in.day = i;
       jd = date_to_JD0 (&date_in);
       index = day_of_week_index_JD0 (jd);
       printf ("%4d    %2d      %2d    %2d     %10s   %10.1lf\n", 
               date_in.year, date_in.month, date_in.day, 
               index, day_of_week_name (index), jd
              ); 
       }
   
   printf ("\nEnd of test of day of week functions.\n");
       
   return;  
}
