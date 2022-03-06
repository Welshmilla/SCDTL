/* dtlt_065.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Chinese calendar functions for 'Celestial Stem' and 
   'Earthly Branch' cycles, for years and days.

   Tests conducted against values in Tung Tso-pin, "Chronological
   Tables of Chinese History", 2 volumes, Hong Kong University Press,
   Hong Kong, 1960.
   
*/

#include <stdio.h>
#include "china_2.h"

void print_util_1 (double jd);

void main (void)
{
   int year, branch, stem;
   long jdl;
   
   printf ("Test of stem and branch functions for year and day.\n");
   
/* 
   2637 B.C. is the oldest 'chia-tzu' year. 2577 B.C. is the next
   'chia-tzu' year following. Pages 3-7 in Tung Tso-pin, volume 1. 
*/

   printf ("\n1. Test of Western year to branch.\n");
   printf ("        ----------- Earthly Branch -----------\n");
   printf ("Year    Index    Wade    Modern     English   \n");
   printf ("-----   -----   ------   ------   ------------\n\n");
   
   for (year = -2636; year < -2575; year++)
       {
       branch = western_year_to_branch_index (year);
       printf ("%5d   %5d   %6s   %6s   %12s\n", year, branch,
               branch_name_wade (branch), 
               branch_name_modern (branch),
               branch_name_english (branch));
       }

/* 
   2637 B.C. is the oldest 'chia-tzu' year. 2577 B.C. is the next
   'chia-tzu' year following. Pages 3-7 in Tung Tso-pin, volume 1. 
*/
       
   printf ("\n2. Test of Western year to stem.\n");
   printf ("        ----------- Celestial Stem -----------\n");
   printf ("Year    Index    Wade    Modern     English   \n");
   printf ("-----   -----   ------   ------   ------------\n\n");
   
   for (year = -2636; year < -2575; year++)
       {
       stem = western_year_to_stem_index (year);
       printf ("%5d   %5d   %6s   %6s   %12s\n", year, stem,
               stem_name_wade (stem), 
               stem_name_modern (stem),
               stem_name_english (stem));
       }

/* 
   117 B.C. is a 'chia-tzu' year. 57 B.C. is the next 'chia-tzu' year 
   following, and the last 'chia-tzu' year in volume 1. Pages 240-247 
   in Tung Tso-pin, volume 1. 
*/
       
   printf ("\n3. Test of Western year to stem and branch.\n\n");
   printf ("Year    Stem-Branch\n");
   printf ("-----   -----------\n\n");
   
   for (year = -116; year < -55; year++)
       {
       stem = western_year_to_stem_index (year);
       branch = western_year_to_branch_index (year);
       printf ("%5d   %s-%s\n", year, 
               stem_name_wade (stem), 
               branch_name_wade (branch));
       }
       
/*
   Page 254, volume 1, Tung Tso-pin, the new moon dates, and 01 JAN, 
   for 1 B.C.
*/
       
   printf ("\n4. Test of Julian Day to stem and branch, B.C. dates.\n\n");
   printf ("             Lunar Month\n");
   printf ("Julian Day   Stem-Branch\n");
   printf ("----------   -----------\n\n");

   print_util_1 (1721112.0); /* yi-ch'ou   */
   print_util_1 (1721141.0); /* chia-wu    */
   print_util_1 (1721171.0); /* chia-tzu   */
   print_util_1 (1721200.0); /* kuei-ssu   */
   print_util_1 (1721230.0); /* kuei-hai   */
   print_util_1 (1721260.0); /* kuei-ssu   */
   print_util_1 (1721289.0); /* jen-hsu    */
   print_util_1 (1721319.0); /* jen-ch'en  */
   print_util_1 (1721348.0); /* hsin-yu    */
   print_util_1 (1721378.0); /* hsin-mao   */
   print_util_1 (1721407.0); /* keng-shen  */
   print_util_1 (1721424.0); /* ting-ch'ou */
   print_util_1 (1721437.0); /* keng-yin   */
   
/*
   Page 250, volume 2, Tung Tso-pin, the new moon dates, and 01 JAN, 
   for A.D. 2000.
*/
       
   printf ("\n5. Test of Julian Day to stem and branch, A.D. dates.\n\n");
   printf ("             Lunar Month\n");
   printf ("Julian Day   Stem-Branch\n");
   printf ("----------   -----------\n\n");

   print_util_1 (2451580.0); /* kuei-ssu   */
   print_util_1 (2451610.0); /* kuei-hai   */
   print_util_1 (2451640.0); /* kuei-ssu   */
   print_util_1 (2451669.0); /* jen-hsu    */
   print_util_1 (2451698.0); /* hsin-mao   */
   print_util_1 (2451728.0); /* hsin-yu    */
   print_util_1 (2451757.0); /* keng-yin   */
   print_util_1 (2451786.0); /* yi-wei     */
   print_util_1 (2451816.0); /* yi-ch'ou   */
   print_util_1 (2451845.0); /* wu-wu      */
   print_util_1 (2451875.0); /* wu-tzu     */
   print_util_1 (2451905.0); /* wu-wu      */
   print_util_1 (2451911.0); /* chia-tzu   */

/*
   Toward the end of the reign of the last emperor of the Yuan dynasty,
   the day 1359 FEB 28 was a 'chia-tzu' day, since it has Julian Day
   number 2217491. This test ensures that all of the 60 possible 
   combinations of stem-branch pairs are used, in proper order. 
   
   See page 170, volume 2, of Tung Tso-pin, for the year A.D. 1359.
*/

   printf ("\n6. Test of Julian Day to stem and branch, sequential.\n\n");
   printf ("             Lunar Month\n");
   printf ("Julian Day   Stem-Branch\n");
   printf ("----------   -----------\n\n");

   for (jdl = 2217491L; jdl < 2217552L; jdl++)
       print_util_1 ((double) jdl);

   printf ("\nEnd of Chinese calendar stem and branch tests.\n");
          
   return;   
}

void print_util_1 (double jd)
{
   int branch, stem;
   
   branch = JD0_to_branch_index (jd);
   stem = JD0_to_stem_index (jd);
   printf ("%10.1lf   %s-%s\n", jd, stem_name_wade (stem), 
           branch_name_wade (branch));   
           
   return;        
}
