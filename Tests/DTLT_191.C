/* dtlt_191.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program demonstrates the 'indiction ()' function.
*/

#include <stdio.h>

int indiction (int year);

void main (void)
{
   int year;
   
   printf ("Tests of the 'indiction ()' function.\n");
   printf ("Test 1. The first historical cycle.\n");
   printf (" Year    Index\n");
   printf ("------   -----\n\n");
   
   for (year = 313; year < 329; year++)
       printf ("%6d   %5d\n", year, indiction (year));
       
   printf ("\nTest 2. A modern cycle.\n");
   printf (" Year    Index\n");
   printf ("------   -----\n\n");
   
   for (year = 1993; year < 2009; year++)
       printf ("%6d   %5d\n", year, indiction (year));    

   printf ("\nTest 3. Test against INT_MAX.\n");
   printf (" Year    Index\n");
   printf ("------   -----\n\n");
   
   for (year = 32758; year < 32766; year++)
       printf ("%6d   %5d\n", year, indiction (year));
   
   printf ("%6d   %5d\n", 32766, indiction (32766));
   printf ("%6d   %5d\n", 32767, indiction (32767));
   
   printf ("\nTest 4. Test negative years and B.C./A.D. boundary.\n");
   printf (" Year    Index\n");
   printf ("------   -----\n\n");
   
   for (year = -34; year < 5; year++)
       printf ("%6d   %5d\n", year, indiction (year));
   
   printf ("\nTest 5. Test against INT_MIN.\n");
   printf (" Year    Index\n");
   printf ("------   -----\n\n");
   
   for (year = -32767; year < -32751; year++)
       printf ("%6d   %5d\n", year, indiction (year));
   
   printf ("\nEnd of 'indiction ()' function tests.\n");
   
   return;   
}

/* indict.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This function returns the year index for the Cycle of Indiction,
   begun by the Roman emperor Diocletian, codified by Constantine and
   used during the medieval period in Europe as a means of dating.
   
   INPUTS:
   1. year, type int, the year in the Western (Julian and Gregorian)
      calendar system.
      
   OUTPUTS:
   1. Returned by routine, the indiction year index. Valid values are
      1 through 15.
      
   NOTES:
   1. This routine uses the general medieval convention that the year 
      starts on 1 January, and reckoning is from A.D. 313. Backward 
      calculation establishes the year A.D. 1 as a year '4' in the 
      cycle. The year number, plus 3, taken modulo 15, is the indiction 
      index. 
      
   2. This routine observes the convention that the fifteenth year has 
      index '15', not '0'.
      
   3. Years are converted internally to 'type long', to permit the input
      of all integer years.   
*/

int indiction (int year)
{
   int index, yi;
   long yl;

   yl = (long) year;

   if (yl > -4L)
      index = (int) ((yl + 3L) % 15L);
   else
      {
      yl = -yl;
      yi = (int) (yl % 15L);
      index = (18 - yi) % 15;
      }   
      
   if (index == 0)
      index = 15;
      
   return (index);   
}
