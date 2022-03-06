/* dtlt_147.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the Gregorian and Islamic date equivalents for certain 
   dates in the Baha'i calendar.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "islam_2.h"
#include "bahai_2.h" 

void print_util_1 (void);
void print_util_2 (int y, int m, int d);
void print_util_3 (void);
void print_util_4 (void);

void main (void)
{
   printf ("Test of equivalents for selected Baha'i dates.\n");
   printf ("1. Test of initial dates.\n");
   print_util_1 ();
   print_util_2 (1817, 11, 12);      /* Birthday of Bab           */
   print_util_2 (1819, 10, 20);      /* Birthday of Baha'Ullah    */
   print_util_2 (1844,  5, 23);      /* Declaration of Bab        */
   print_util_2 (1850,  7,  9);      /* Ascension of Bab          */
   print_util_2 (1863,  4, 21);      /* Declaration of Baha'Ullah */
   print_util_2 (1892,  5, 29);      /* Ascension of Baha'Ullah   */
   print_util_2 (1921, 11, 28);      /* Ascension of 'Abdu'l-Baha */

/* 
   The date of the Day of the Covenant is 26 November. It has been
   explained as a date which occurs 182 days after 23 May, the date
   of the Declaration of the Bab in 1844. The date of 26 November,
   however, occurs 188 days after 23 May, not 182, in the Gregorian
   calendar. An alternative explanation might be that, on some date 
   between 1844 and 1921, the anniversary date of 23 May 1844 was 
   taken in the Islamic calendar, not the Gregorian, and 182 days 
   were added to this date, producing an Islamic date which had an 
   equivalent Gregorian date of 26 November.

   This test section examines the possibility that the date of the 
   Day of the Covenant, 26 November, might be derived as the Gregorian
   equivalent of a date which is 182 days after an anniversary date
   for 23 May 1844 in the Islamic calendar. Dates from 23 May 1844 
   through 28 November 1921 must be examined, since the story about
   the 182 day shift concerns 'Abdu'l-Baha, who passed on 28 November 
   1921, and a possible confusion with the date of the Declaration of
   the Bab on 23 May 1844. The Islamic years to consider are, therefore,
   A.H. 1260 through 1340.
   
   (1 Muharram 1260 = 22 January 1844).
   (1 Muharram 1340 =  4 September 1921).
   (1 Muharram 1341 = 24 August 1922).
*/   

   printf ("\n2. Test for Day of the Covenant.\n");
   printf ("For anniversary dates of 23 May 1844 in Islamic calendar.\n");
   print_util_3 ();
   print_util_4 ();      

   printf ("\nEnd of Baha'i calendar date and day routine tests.\n");
          
   return;
}

void print_util_1 (void)
{
   printf ("Gregorian Date   -Islamic Date-   - Baha'i Date-\n");
   printf ("Year Month Day   Year Month Day   Year Month Day\n");
   printf ("---- ----- ---   ---- ----- ---   ---- ----- ---\n\n");

   return;   
}

void print_util_2 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO gd, id, bd;

   gd = make_date (y, m, d);
   jd = date_to_JD0 (&gd);
   id = JD0_to_islamic_date (jd);
   bd = JD0_to_bahai_date (jd);   
   printf ("%4d %5d %3d   %4d %5d %3d   %4d %5d %3d\n",
           gd.year, gd.month, gd.day, 
           id.year, id.month, id.day,
           bd.year, bd.month, bd.day);

   return;   
}

void print_util_3 (void)
{
   printf ("  Islamic        Islamic Date       Gregorian\n");
   printf ("  Anniversary    182 days later     Equivalent\n");
   printf ("Year Month Day   Year Month Day   Year Month Day   Hit\n");
   printf ("---- ----- ---   ---- ----- ---   ---- ----- ---   ---\n\n");

   return;   
}

void print_util_4 (void)
{
   double jd;
   int y;
   struct DATE_INFO id1, id2, id3, gd1, gd2;
   
   gd1 = make_date (1844, 5, 23);
   jd = date_to_JD0 (&gd1);
   
/* Islamic equivalent of 23 May 1844 A. D. */
   
   id1 = JD0_to_islamic_date (jd); 
   
   for (y = 1260; y < 1341; y++)
       {
       
/* 'id2' = anniversary date of 23 May 1844 in the Islamic calendar. */

       id2 = make_date (y, id1.month, id1.day);
       jd = islamic_date_to_JD0 (&id2);
       jd += 182.0;

/* 'id3' = Islamic date 182 days after the anniversary date. */

       id3 = JD0_to_islamic_date (jd);
       
/* 
   'gd2' = Gregorian equivalent of the Islamic day 182 days after the 
   Islamic anniversary date.
*/
   
       gd2 = JD0_to_date (jd);
       printf ("%4d %5d %3d   %4d %5d %3d   %4d %5d %3d   ",
               id2.year, id2.month, id2.day,
               id3.year, id3.month, id3.day,
               gd2.year, gd2.month, gd2.day);
       
       if ( (gd2.month == 11) && (gd2.day == 26) )
          printf ("***\n");
       else
          printf ("\n");          
       }
   
   return;   
}
