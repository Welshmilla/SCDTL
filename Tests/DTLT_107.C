/* dtlt_107.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'epact ()', 'epact_gregorian ()' and 'epact_julian ()' 
   functions.
   
   Text used as a reference for this test is "Puzzles and Paradoxes"
   by T. H. O'Beirne, Oxford University Press, 1965, with particular 
   emphasis on Chapter 10.
   
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_4.h" 

void aux_print_1 (void);
void aux_print_2 (void);

void main (void)
{
   char dl [3];
   int g, year, e, i;
   int set_1 [4] = {1818, 2285, 3401, 3496};
   int set_2 [5] = {1886, 1943, 2038, 3002, 3097};
   int set_3 [7] = {1609, 1981, 2076, 1954, 2049, 4200, 14250};
   int years [31];
   struct DATE_INFO date;

   printf ("1. Test of epact routine, O'Beirne, selected dates.\n");
   printf ("Test for earliest Easter date.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 4; i++)
       {
       year = set_1 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }
       
   printf ("\n2. Test of epact routine, O'Beirne, selected dates.\n");
   printf ("Test for latest Easter date.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 5; i++)
       {
       year = set_2 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }    
       
   printf ("\n3. Test of epact routine, O'Beirne, selected dates.\n");
   printf ("Test for specific constraints.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 7; i++)
       {
       year = set_3 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }    
       
   printf ("\n4. Test of epact routine - Julian dates.\n");
   printf ("Test for sequential years 703 to 743.\n");
   aux_print_1 ();
   
   for (year = 703; year < 744; year++)
       {
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }

   printf ("\n5. Test of epact routine valid range, Gregorian years.\n");
   printf ("One thousand years from A.D. 1583 to 2582.\n");
   aux_print_2 ();

   for (i = 0; i < 31; i++)
       years [i] = 0;
   
   for (year = 1583; year < 2583; year++)
       {
       e = epact (year);
       
       if ((e < 1) || (e > 30))
          i = 30;
       else
          i = e - 1;
             
       years [i]++;
       }    

   for (i = 0; i < 31; i++)
       {
       if (i != 30)
          printf ("%5d   %5d\n", (i + 1), years [i]);
       else
          printf ("Other   %5d\n", years [i]);   
       }
       
   printf ("\n6. Test of epact routine valid range, Julian years.\n");
   printf ("One thousand years from A.D. 1 to 1000.\n");
   aux_print_2 ();   

   for (i = 0; i < 31; i++)
       years [i] = 0;
   
   for (year = 1; year < 1001; year++)
       {
       e = epact (year);
       
       if ((e < 1) || (e > 30))
          i = 30;
       else
          i = e - 1;
             
       years [i]++;
       }    

   for (i = 0; i < 31; i++)
       {
       if (i != 30)
          printf ("%5d   %5d\n", (i + 1), years [i]);
       else
          printf ("Other   %5d\n", years [i]);   
       }    

   printf ("\n7. Test of epact routine valid year input.\n");
   printf ("Years from -5 to +5.\n");
   printf ("Year   Epact\n");
   printf ("----   -----\n\n");

   for (year = -5; year < 6; year++)
       {
       e = epact (year);
       printf ("%4d   %5d\n", year, e);
       }
       
   printf ("\n8. Test of epact routine across Julian-Gregorian boundary.\n");
   printf ("Years from 1575 to 1600.\n");
   printf ("Year   Epact\n");
   printf ("----   -----\n\n");

   for (year = 1575; year < 1601; year++)
       {
       e = epact (year);
       printf ("%4d   %5d\n", year, e);
       }    
       
   printf ("\nEnd of epact routine test.\n");
   
   return;
}

void aux_print_1 (void)
{
   printf ("        Golden   Dom   --Easter Date--\n");
   printf ("Year    Number   Ltr   Year  Month Day   Epact\n");
   printf ("-----   ------   ---   ----- ----- ---   -----\n\n");

   return;
}

void aux_print_2 (void)
{
   printf ("Epact   Count\n");
   printf ("-----   -----\n\n");
   
   return;
}
