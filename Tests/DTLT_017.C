/* dtlt_017.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the distribution of Easter dates.
   
*/

#include <stdio.h>
#include "scdtl_4.h"

void main (void)
{
   int year, index, i, sum;
   int table [37];
   struct DATE_INFO d1;

   printf ("Distribution of Julian Easter by date, A.D. 464 - 1582.\n\n");

   sum = 0;
      
   for (index = 0; index < 37; index++)
       table [index] = 0;
       
   for (year = 464; year < 1583; year++)
       {
       d1 = easter (year);
       
       if (d1.month == 3)
          {
          index = (d1.day - 21);
          
          if ((index < 0) || (index > 10))
             index = 36;
          }
       else
          {
          if (d1.month == 4)
             {
             index = (d1.day + 10);
             
             if ((index < 11) || (index > 35))
                index = 36;
             }
          else
             index = 36;   
          }

       table [index] += 1;
       sum += 1;
       }
 
   for (index = 0; index < 11; index++)
       printf ("March %2d : %4d\n", (index + 21), table [index]);
       
   for (index = 11; index < 36; index++)
       printf ("April %2d : %4d\n", (index - 10), table [index]);
       
   printf ("Unknown  : %4d\n\n", table [36]);   
   printf ("Sum      : %4d\n\n", sum);
     
   printf ("Histogram of values.\n\n");
     
   for (index = 0; index < 11; index++)
       {
       printf ("March %2d : ", (index + 21));
       
       for (i = 0; i < table [index]; i++)
           printf ("x");
           
       printf ("\n");
       }
       
   for (index = 11; index < 36; index++)
       {
       printf ("April %2d : ", (index - 10));  
       
       for (i = 0; i < table [index]; i++)
           printf ("x");
           
       printf ("\n");
       }

   printf ("\n");
   printf ("Distribution of Gregorian Easter by date, A.D. 1583 - 2701.\n\n");

   sum = 0;
   
   for (index = 0; index < 37; index++)
       table [index] = 0;
       
   for (year = 1583; year < 2702; year++)
       {
       d1 = easter (year);
       
       if (d1.month == 3)
          {
          index = (d1.day - 21);
          
          if ((index < 0) || (index > 10))
             index = 36;
          }
       else
          {
          if (d1.month == 4)
             {
             index = (d1.day + 10);
             
             if ((index < 11) || (index > 35))
                index = 36;
             }
          else
             index = 36;   
          }

       table [index] += 1;
       sum += 1;
       }
 
   for (index = 0; index < 11; index++)
       printf ("March %2d : %3d\n", (index + 21), table [index]);
       
   for (index = 11; index < 36; index++)
       printf ("April %2d : %3d\n", (index - 10), table [index]);
       
   printf ("Unknown  : %3d\n\n", table [36]);   
   printf ("Sum      : %4d\n\n", sum);
     
   printf ("Histogram of values.\n\n");
     
   for (index = 0; index < 11; index++)
       {
       printf ("March %2d : ", (index + 21));
       
       for (i = 0; i < table [index]; i++)
           printf ("x");
           
       printf ("\n");
       }
       
   for (index = 11; index < 36; index++)
       {
       printf ("April %2d : ", (index - 10));  
       
       for (i = 0; i < table [index]; i++)
           printf ("x");
           
       printf ("\n");
       }
       
   return;
}
