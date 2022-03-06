/* dtlt_108.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for functions for Gregorian Easter date, given in "Puzzles
   and Paradoxes", T. H. O'Beirne, Oxford University Press, London, 1965,
   Chapter 10, pages 178-183.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void aux_print_1 (char *name);
void aux_print_2 (char *name);

void main (void)
{
   char *blank = " ";
   char *obeir = "Obeir";
   int y, index_1, index_2, errors;
   double jd;
   struct DATE_INFO date_1, date_2;
   
   printf ("1. Test O'Beirne Easter procedure 1 on Juln/Greg boundary.\n");
   aux_print_1 (obeir);

   for (y = 1570; y < 1591; y++)
       {
       date_1 = easter (y);
       jd = date_to_JD0 (&date_1);
       index_1 = day_of_week_index_JD0 (jd);
       date_2 = easter_gregorian_obeirne_1 (y);
       jd = date_to_JD0 (&date_2);
       index_2 = day_of_week_index_JD0 (jd);
       printf ("%4d %2d %2d   %11s   %4d %2d %2d   %11s\n", 
               date_1.year, date_1.month, date_1.day, 
               day_of_week_name (index_1),
               date_2.year, date_2.month, date_2.day, 
               day_of_week_name (index_2)); 
       }
       
   printf ("\n2. Test O'Beirne Easter procedure 2 on Juln/Greg boundary.\n");
   aux_print_1 (obeir);

   for (y = 1570; y < 1591; y++)
       {
       date_1 = easter (y);
       jd = date_to_JD0 (&date_1);
       index_1 = day_of_week_index_JD0 (jd);
       date_2 = easter_gregorian_obeirne_2 (y);
       jd = date_to_JD0 (&date_2);
       index_2 = day_of_week_index_JD0 (jd);
       printf ("%4d %2d %2d   %11s   %4d %2d %2d   %11s\n", 
               date_1.year, date_1.month, date_1.day, 
               day_of_week_name (index_1),
               date_2.year, date_2.month, date_2.day, 
               day_of_week_name (index_2)); 
       }    

   printf ("\n3. Cross-check O'Beirne Easter 1 - A.D. 1583 to 32766.\n");
   printf ("Discrepancies and errors.\n");
   aux_print_2 (obeir);

   errors = 0;
   
   for (y = 1583; y <= 32766; y++)
       {
       date_1 = easter (y);
       
       if (date_1.year != y)
          {
          errors++;
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  blank, 0, 0, 0, blank, "YEAR");
          }
          
       jd = date_to_JD0 (&date_1);
       index_1 = day_of_week_index_JD0 (jd);
       
       if (index_1 != DOW_SUNDAY)
          {
          errors++;
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 0, 0, 0, blank, "NSUN");
          }
          
       date_2 = easter_gregorian_obeirne_1 (y);
       jd = date_to_JD0 (&date_2);
       index_2 = day_of_week_index_JD0 (jd);
       
       if ( (date_1.year != date_2.year) || 
            (date_1.month != date_2.month) || 
            (date_1.day != date_2.day) )
          {
          errors++;
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 
                  date_2.year, date_2.month, date_2.day, 
                  day_of_week_name (index_2), "NEQD");
          }
          
       if ( ( (date_1.month == 3) && (date_1.day < 22) ) ||
              (date_1.month < 3) )
          {
          errors++;    
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 
                  date_2.year, date_2.month, date_2.day, 
                  day_of_week_name (index_2), "SOON");
          }
                  
       if ( ( (date_1.month == 4) && (date_1.day > 25) ) ||
              (date_1.month > 4) )
          {
          errors++;    
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 
                  date_2.year, date_2.month, date_2.day, 
                  day_of_week_name (index_2), "LATE");
          }        
       }

   printf ("\nTotal errors : %d\n\n", errors);
   
   printf ("\n4. Cross-check O'Beirne Easter 2 - A.D. 1583 to 32766.\n");
   printf ("Discrepancies and errors.\n");
   aux_print_2 (obeir);

   errors = 0;
   
   for (y = 1583; y <= 32766; y++)
       {
       date_1 = easter (y);
       
       if (date_1.year != y)
          {
          errors++;
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  blank, 0, 0, 0, blank, "YEAR");
          }
          
       jd = date_to_JD0 (&date_1);
       index_1 = day_of_week_index_JD0 (jd);
       
       if (index_1 != DOW_SUNDAY)
          {
          errors++;
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 0, 0, 0, blank, "NSUN");
          }
          
       date_2 = easter_gregorian_obeirne_2 (y);
       jd = date_to_JD0 (&date_2);
       index_2 = day_of_week_index_JD0 (jd);
       
       if ( (date_1.year != date_2.year) || 
            (date_1.month != date_2.month) || 
            (date_1.day != date_2.day) )
          {
          errors++;
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 
                  date_2.year, date_2.month, date_2.day, 
                  day_of_week_name (index_2), "NEQD");
          }
          
       if ( ( (date_1.month == 3) && (date_1.day < 22) ) ||
              (date_1.month < 3) )
          {
          errors++;    
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 
                  date_2.year, date_2.month, date_2.day, 
                  day_of_week_name (index_2), "SOON");
          }
                  
       if ( ( (date_1.month == 4) && (date_1.day > 25) ) ||
              (date_1.month > 4) )
          {
          errors++;    
          printf ("%5d %5d %2d %2d %9s %5d %2d %2d %9s %6s\n",
                  y, date_1.year, date_1.month, date_1.day,
                  day_of_week_name (index_1), 
                  date_2.year, date_2.month, date_2.day, 
                  day_of_week_name (index_2), "LATE");
          }        
       }

   printf ("\nTotal errors : %d\n\n", errors);
   
   printf ("\nEnd of test of O'Beirne Gregorian Easter functions.\n");
       
   return;  
}

void aux_print_1 (char *name)
{
   printf ("Easter date                -  %5s -\n", name);
   printf ("Year Mo Da   Day of week   Year Mo Da   Day of week\n");
   printf ("---- -- --   -----------   ---- -- --   -----------\n\n");
   
   return;
}

void aux_print_2 (char *name)
{
   printf ("      Easter date           -  %5s  -\n", name);
   printf ("Year  Year  Mo Da    DOW    Year  Mo Da    DOW    Reason\n");
   printf ("----- ----- -- -- --------- ----- -- -- --------- ------\n\n");
   
   return;
}
