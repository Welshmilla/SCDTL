/* dtlt_006.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'date_to_DOS_date' and 'DOS_date_to_date' functions.
   
*/

#include <stdio.h>
#include "scdtl_3.h"

void main (void)
{
   int d;
   unsigned int date_compressed;
   struct DATE_INFO date_in;
   struct DATE_INFO date_out;
   
   printf ("\nTest of date_to_DOS_date and DOS_date_to_date functions.\n\n");
   printf ("------ Date ------    --- DOS date ----   - Converted date -\n");
   printf ("Year   Month   Day    Decimal     Hex     Year   Month   Day\n");
   printf ("----   -----   ---    -------   -------   ----   -----   ---\n\n");

   date_in.year = 1995;
   date_in.month = 12;
   
   for (d = 20; d < 32; d++)
       {
       date_in.day = d;
       date_compressed = date_to_DOS_date (&date_in);
       date_out = DOS_date_to_date (date_compressed);
       printf ("%4d    %2d      %2d    %5u       %4X    %4d    %2d     %2d\n",
               date_in.year, date_in.month, date_in.day, date_compressed,
               date_compressed, date_out.year, date_out.month, date_out.day);
       }
   
   date_in.year = 1996;
   date_in.month = 1;
   
   for (d = 1; d < 11; d++)
       {
       date_in.day = d;
       date_compressed = date_to_DOS_date (&date_in);
       date_out = DOS_date_to_date (date_compressed);
       printf ("%4d    %2d      %2d    %5u       %4X    %4d    %2d     %2d\n",
               date_in.year, date_in.month, date_in.day, date_compressed,
               date_compressed, date_out.year, date_out.month, date_out.day);
       }

   date_in.year = 1980;
   date_in.month = 1;
   date_in.day = 1;
   date_compressed = date_to_DOS_date (&date_in);
   date_out = DOS_date_to_date (date_compressed);
   printf ("\n");
   printf ("%4d    %2d      %2d    %5u       %4X    %4d    %2d     %2d\n",
           date_in.year, date_in.month, date_in.day, date_compressed,
           date_compressed, date_out.year, date_out.month, date_out.day);
       
   date_in.year = 2099;
   date_in.month = 12;
   date_in.day = 31;
   date_compressed = date_to_DOS_date (&date_in);
   date_out = DOS_date_to_date (date_compressed);
   printf ("\n");
   printf ("%4d    %2d      %2d    %5u       %4X    %4d    %2d     %2d\n",
           date_in.year, date_in.month, date_in.day, date_compressed,
           date_compressed, date_out.year, date_out.month, date_out.day);    
       
   printf ("\nEnd of test of DOS_date-date conversion functions.\n");
       
   return;  
}
