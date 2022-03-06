/* zodaynam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   The Zoroastrian calendar assigns names to each day of a month, as well
   as to each of the 5 epagomenal days at the end of the year. This routine
   returns the name of the Zoroastrian calendar day for a month of the 
   year for an integer in the range of 1 to 30, representing the day 
   number. The month name is given in ASCII characters.
   
   INPUTS:
   1. month_index, type int, representing the month, as:
   
       1 = Furvurdeen    5 = Amerdad       9 = Adur      
       2 = Ardibehest    6 = Sherever     10 = Deh    
       3 = Khordad       7 = Moher        11 = Bahman        
       4 = Tir           8 = Aban         12 = Aspendadmad   
                                          13 = Epagomena
   
   2. day_index, type int, representing the day. The valid values are
      1 to 30 for months 1 to 12, and 1 to 5 for month index 13, the
      epagomenal period.
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months and days outside the valid index ranges.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 15 characters 
      in length, including the terminating null.
      
   3. The names of the days are taken from the list supplied by Frank 
      Parise in "The Book of Calendars", page 96. The names supplied by
      al-Biruni in his "Vestiges of the Past", A.D. 1000, translated by
      C. Edward Sachau, 1879, page 53, are slightly different, and may be 
      substituted here:
      
      1 Hurmuz         11 Khur          21 Ram
      2 Bahman         12 Mah           22 Badh
      3 Ardibahisht    13 Tir           23 Dai-ba-din
      4 Shahrewar      14 Gosh          24 Din
      5 Isfandarmadh   15 Dai-ba-mihr   25 Ard
      6 Khurdadh       16 Mihr          26 Ashtadh
      7 Murdadh        17 Srosh         27 Asman
      8 Dai-ba-adhar   18 Rashn         28 Zamyadh
      9 Adhar          19 Farwardin     29 Marasfand
     10 Aban           20 Bahram        30 Aniran

     These names were largely standardized, according to al-Biruni,
     who states, page 53, "There is no difference among the Persians 
     as to the names of these days; they are the same for every month, 
     and they follow in the same order. Only the names Hurmuz and Aniran 
     are called by some, the former 'Farrukh', the latter 'Bih-roz'.

     With regard to the names of the epagomenal days, al-Biruni notes,
     "These names I never read in two books, nor heard them from two men, 
     in the same way...". On page 54, he gives the names "from the 
     geometrician 'Abu-alhasan Adharkhura, the son of Yazdankhasis, in 
     this form - ":

     1 Ahunavaiti
     2 Ustavaiti
     3 Spentamainyu
     4 Vohukhshathra
     5 Vahistoisti

     The epagomenal days, as a group, were given the names 'Fanji' or 
     'Panji'. Other names were 'Andargah', arabized as 'Andardjah', as
     well as 'Almasruka' and 'Almustaraka'.
      
     It should be noted that al-Biruni states, page 53, "They added them
     between Aban Mah and Adhar Mah...", that is, between the eighth and 
     ninth months, not at the end of the year, as stated by Parise. The
     word 'they' in this case refers to 'the Persians'. 
      
   4. The Zoroastrian calendar consists of a vague year of 365 days,
      containing 12 months of 30 days, and an epagomenal period of
      5 days. No intercalary days occur.
      
   5. The names given here are faithful to those given in Parise. The
      fact that the names for day 4 and month 6 are the same in al-Biruni
      suggests that the name for day 4 in Parise is a misprint, and should
      read "Sherever", not "Shrerever". The large number of misprints in
      Parise makes this case likely.
*/

#include <stdio.h>

char *zoroaster_day_name (int month_index, int day_index)
{
   char *day_table_1 [30] = {"Hormazd", "Bahman", "Ardibehest", "Shrerever",
                             "Aspundad", "Khordad", "Amerdad", "Depadur", 
                             "Adur", "Aban", "Khurshed", "Mhor",
                             "Tir", "Gosh", "Depmhel", "Meher",
                             "Serosh", "Rashne", "Furvurdeen", "Behram",
                             "Ram", "Guvad", "Depdin", "Din",
                             "Ashasang", "Ashtad", "Asman", "Zamiad",
                             "Maharesphand", "Aniram"};
                             
   char *day_table_2 [5] = {"Ahnuvud", "Ushtuvad", "Spentamud", 
                            "Vohi-Kshusthra", "Vahishtusht"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   if (month_index < 13)
      {
      if ( (day_index < 1) || (day_index > 30) )
         return (NULL);
      }
   else
      if ( (day_index < 1) || (day_index > 5) )
         return (NULL);   

   if (month_index < 13)
      return (day_table_1 [day_index - 1]);
   else
      return (day_table_2 [day_index - 1]);   
}
