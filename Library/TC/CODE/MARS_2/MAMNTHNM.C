/* mamnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the name of the month in the Martian calendar.
   
   INPUTS:
   1. month, type int, the index for the month. There are 12 months.
      
   OUTPUTS:
   1. Returned by routine, string, the name of the month identified 
      by the month index.
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold the largest string, which is 8 characters,
      including the terminating null.
      
   2. The month names have been selected from the set of characters in 
      the 'Mars' series of Edgar Rice Burroughs novels, including
      'The Chessmen of Mars', 'The Gods of Mars' and 'Llana of Gathol'. 
      The Burroughs 'Mars' series is one of the earliest and probably 
      the most popular and well-known science fiction series dealing 
      with Mars. 
      
      There are six male and six female characters, with male names 
      assigned to odd-numbered months and female names assigned to
      even-numbered months, preserving a Pythagorean numerological 
      tradition. Two of the pairs are mates in the novels - Gahan/Tara
      and Olvia/Djor.
      
      Month  Name        Named for
      -----  ----        --------------------------------------
       1     Gahan       Gahan, Jed of Gathol, suitor of Tara
       2     Tara        Tara of Helium, Princess, daughter of Dejah
       3     Xodar       Dator of the First Born of Barsoom
       4     Thuvia      Princess Thuvia of Ptarth, mate of Carthoris
       5     Soran       Prince of Ptarth
       6     Dejah       Dejah Thoris, mate of John Carter
       7     Kantos      Kantos Kan, leader of the navy of Helium
       8     Olvia       Olvia Marthis, daughter of the Jed of Hastor
       9     Djor        Djor Kantos, son of Kantos Kan
      10     Phaidor     Daughter of Matai Shang, Holy Hekkador
      11     Sator       Sator Throg, a Holy Thern of the Tenth Cycle
      12     Llana       Llana of Gathol
      
   3. The routine returns NULL for invalid month indices (outside the
      range of 1 to 12).   
*/

#include <stdio.h>

char *martian_month_name (int month)
{
   char *tab [12] = {"Gahan", "Tara", "Xodar", "Thuvia", 
                     "Soran", "Dejah", "Kantos", "Olvia", 
                     "Djor", "Phaidor", "Sator", "Llana"};
                     
   if ((month < 1) || (month > 12))
      return (NULL);
      
   return (tab [month - 1]);   
}
