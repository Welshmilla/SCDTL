/* dtlt_011.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'Easter' functions.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void main (void)
{
   int y, index;
   double jd;
   struct DATE_INFO date;
   
   printf ("\nTest of easter_gregorian function.\n\n");
   printf ("   Easter dates in the twentieth century.\n\n");
   printf ("       --- Easter date --\n");
   printf ("Year   Year   Month   Day   Day of week\n");
   printf ("----   ----   -----   ---   -----------\n\n");

   for (y = 1901; y < 2001; y++)
       {
       date = easter_gregorian (y);
       index = day_of_week_index (&date);
       printf ("%4d   %4d    %2d      %2d    %10s\n", 
               y, date.year, date.month, date.day, day_of_week_name (index)
              ); 
       }
       
   printf ("\nTest of easter_julian function.\n\n");
   printf ("   Easter dates in the sixth century.\n\n");
   printf ("       --- Easter date --\n");
   printf ("Year   Year   Month   Day   Day of week\n");
   printf ("----   ----   -----   ---   -----------\n\n");

   for (y = 501; y < 601; y++)
       {
       date = easter_julian (y);
       jd = date_to_JD0 (&date);
       index = day_of_week_index_JD0 (jd);
       printf ("%4d   %4d    %2d      %2d    %10s\n", 
               y, date.year, date.month, date.day, day_of_week_name (index)
              ); 
       }
       
   printf ("\nTest of easter function on the Julian-Gregorian boundary.\n\n");
   printf ("   Easter dates in the sixteenth century.\n\n");
   printf ("       --- Easter date --\n");
   printf ("Year   Year   Month   Day   Day of week\n");
   printf ("----   ----   -----   ---   -----------\n\n");

   for (y = 1501; y < 1601; y++)
       {
       date = easter (y);
       jd = date_to_JD0 (&date);
       index = day_of_week_index_JD0 (jd);
       printf ("%4d   %4d    %2d      %2d    %10s\n", 
               y, date.year, date.month, date.day, day_of_week_name (index)
              ); 
       }       
       
   printf ("\nEnd of test of Easter functions.\n");
       
   return;  
}
