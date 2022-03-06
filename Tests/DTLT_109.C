/* dtlt_109.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the two 'epact' functions available in the O'Beirne Gregorian
   Easter functions.
   
   Text used as a reference for this test is "Puzzles and Paradoxes"
   by T. H. O'Beirne, Oxford University Press, 1965, with particular 
   emphasis on Chapter 10.
   
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_4.h" 

void aux_print_1 (void);
void aux_print_2 (void);
void aux_print_3 (void);
void aux_print_4 (void);

void main (void)
{
   char dl [3];
   int g, year, e, i, e2, errors;
   int set_1 [4] = {1818, 2285, 3401, 3496};
   int set_2 [5] = {1886, 1943, 2038, 3002, 3097};
   int set_3 [7] = {1609, 1981, 2076, 1954, 2049, 4200, 14250};
   int years [31];
   struct DATE_INFO date;

   printf ("1. Test of O'Beirne epact routine 1, selected dates.\n");
   printf ("Test for earliest Easter date.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 4; i++)
       {
       year = set_1 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact_gregorian_obeirne_1 (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }
       
   printf ("\n2. Test of O'Beirne epact routine 1, selected dates.\n");
   printf ("Test for latest Easter date.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 5; i++)
       {
       year = set_2 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact_gregorian_obeirne_1 (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }    
       
   printf ("\n3. Test of O'Beirne epact routine 1, selected dates.\n");
   printf ("Test for specific constraints.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 7; i++)
       {
       year = set_3 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact_gregorian_obeirne_1 (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }
       
   printf ("\n4. Test of O'Beirne epact routine 2, selected dates.\n");
   printf ("Test for earliest Easter date.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 4; i++)
       {
       year = set_1 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact_gregorian_obeirne_2 (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }
       
   printf ("\n5. Test of O'Beirne epact routine 2, selected dates.\n");
   printf ("Test for latest Easter date.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 5; i++)
       {
       year = set_2 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact_gregorian_obeirne_2 (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }    
       
   printf ("\n6. Test of O'Beirne epact routine 2, selected dates.\n");
   printf ("Test for specific constraints.\n");
   aux_print_1 ();   
   
   for (i = 0; i < 7; i++)
       {
       year = set_3 [i];
       g = golden_number (year);
       strcpy (dl, dominical_letter (year));
       date = easter (year);
       e = epact_gregorian_obeirne_2 (year);
       printf ("%5d   %6d   %3s   %5d %5d %3d   %5d\n", 
               year, g, dl, date.year, date.month, date.day, e);
       }    

   printf ("\n7. Test of O'Beirne epact routine 1 valid range.\n");
   printf ("One thousand years from A.D. 1583 to 2582.\n");
   aux_print_2 ();

   for (i = 0; i < 31; i++)
       years [i] = 0;
   
   for (year = 1583; year < 2583; year++)
       {
       e = epact_gregorian_obeirne_1 (year);
       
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
       
   printf ("\n8. Test of O'Beirne epact routine 2 valid range.\n");
   printf ("One thousand years from A.D. 1583 to 2582.\n");
   aux_print_2 ();

   for (i = 0; i < 31; i++)
       years [i] = 0;
   
   for (year = 1583; year < 2583; year++)
       {
       e = epact_gregorian_obeirne_2 (year);
       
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
       
   printf ("\n9. Test O'Beirne epact routine 1 on Juln/Greg boundary.\n");
   aux_print_3 ();

   for (year = 1575; year < 1601; year++)
       {
       e = epact_gregorian_obeirne_1 (year);
       printf ("%4d   %5d\n", year, e);
       }
       
   printf ("\n10. Test O'Beirne epact routine 2 on Juln/Greg boundary.\n");
   aux_print_3 ();

   for (year = 1575; year < 1601; year++)
       {
       e = epact_gregorian_obeirne_2 (year);
       printf ("%4d   %5d\n", year, e);
       }
       
   printf ("\n11. Cross-check O'Beirne epact routine 1.\n");
   aux_print_4 ();

   errors = 0;
   
   for (year = 1583; year < 32766; year++)
       {
       e = epact (year);
       e2 = epact_gregorian_obeirne_1 (year);
       
       if (e != e2)
          {
          errors++;
          printf ("%5d   %5d   %5d\n", year, e, e2);
          }
       }

   printf ("\nTotal errors : %d\n", errors);
   
   printf ("\n12. Cross-check O'Beirne epact routine 2.\n");
   aux_print_4 ();

   errors = 0;
   
   for (year = 1583; year < 32766; year++)
       {
       e = epact (year);
       e2 = epact_gregorian_obeirne_2 (year);
       
       if (e != e2)
          {
          errors++;
          printf ("%5d   %5d   %5d\n", year, e, e2);
          }
       }
   
   printf ("\nTotal errors : %d\n", errors);
       
   printf ("\nEnd of O'Beirne epact routines test.\n");
   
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

void aux_print_3 (void)
{
   printf ("Years from 1575 to 1600.\n");
   printf ("Year   Epact\n");
   printf ("----   -----\n\n");
   
   return;
}

void aux_print_4 (void)
{
   printf ("Test Gregorian years A.D. 1583 to 32766.\n");
   printf ("Discrepancies\n\n");
   printf ("                Test\n");
   printf ("Year    Epact   Epact\n");
   printf ("-----   -----   -----\n\n");
   
   return;
}
