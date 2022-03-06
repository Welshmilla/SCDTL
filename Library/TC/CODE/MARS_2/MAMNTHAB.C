/* mamnthab.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the three-character abbreviation of the name of the 
   month in the Martian calendar.
   
   INPUTS:
   1. month, type int, the index for the month. There are 12 months.
      
   OUTPUTS:
   1. Returned by routine, string, the abbreviated name of the month 
      identified by the month index.
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold 4 characters (3 characters plus the terminating 
      null).
      
   2. The choice of month names is explained in the documentation for the
      routine, 'martian_month_name ()'. The month indices, names and their 
      abbreviations are as follow:
      
      Month  Name        Abbreviated Form
      -----  ----        ----------------
       1     Gahan       GAH
       2     Tara        TAR
       3     Xodar       XOD
       4     Thuvia      THU
       5     Soran       SOR
       6     Dejah       DEJ
       7     Kantos      KAN
       8     Olvia       OLV
       9     Djor        DJO
      10     Phaidor     PHA
      11     Sator       SAT
      12     Llana       LLA
      
   3. The routine returns NULL for invalid month indices (outside the
      range of 1 to 12).
      
   4. In selecting month names, consideration was given to maintenance
      of code distance between the abbreviations. Thus, the Martian
      calendar does not contain month abbreviations which differ by only
      one letter (such as the Terran 'JUN' and 'JUL') and are subject
      to greater susceptibility of confusion. Note that the abbreviations
      for the months Thuvia and Sator (THU and SAT) might be confused
      with the abbreviations for the days of the week Thursday (Thu) and
      Saturday (Sat), if context is ignored.
      
*/

#include <stdio.h>

char *martian_month_abbreviation (int month)
{
   char *tab [12] = {"GAH", "TAR", "XOD", "THU", 
                     "SOR", "DEJ", "KAN", "OLV", 
                     "DJO", "PHA", "SAT", "LLA"};
                     
   if ((month < 1) || (month > 12))
      return (NULL);
      
   return (tab [month - 1]);   
}
