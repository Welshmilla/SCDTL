/* dtlt_064.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the day characteristic functions for the Maya calendar system.
   
*/

#include <stdio.h>
#include "maya_2.h"

int maya_day_quadrant_index (struct CR_DATE *cr);
char *maya_day_color (struct CR_DATE *cr);
char *maya_day_direction (struct CR_DATE *cr);
char *maya_day_ruler (struct CR_DATE *cr);

void print_util_1 (void);
void print_util_2 (int cycle, int katun, int tun, int uinal, int kin);
void print_util_3 (void);
void print_util_4 (int cycle, int katun, int tun, int uinal, int kin);
void print_util_5 (void);
void print_util_6 (int cycle, int katun, int tun, int uinal, int kin);

void main (void)
{
   int kin;
   
   printf ("Test of day characteristic functions in Maya calendar system.");
   printf ("\n\n1. Test of day color.\n\n");
   print_util_1 ();

   print_util_2 ( 0,  0, 0,  0,  0);
   print_util_2 ( 0,  0, 2,  4, 15);
   print_util_2 ( 0,  0, 2,  4, 16);
   print_util_2 ( 0,  0, 4,  9, 14);
   print_util_2 ( 0,  0, 4,  9, 15);
   print_util_2 ( 0,  0, 6, 14, 13);
   print_util_2 ( 0,  0, 6, 14, 14);
   print_util_2 ( 0,  0, 9,  1, 12);
   print_util_2 ( 0,  0, 9,  1, 13);
   print_util_2 (12, 19, 6, 15,  0);
   
   printf ("\n\n2. Test of day direction.\n\n");
   print_util_3 ();

   print_util_4 ( 0,  0, 0,  0,  0);
   print_util_4 ( 0,  0, 2,  4, 15);
   print_util_4 ( 0,  0, 2,  4, 16);
   print_util_4 ( 0,  0, 4,  9, 14);
   print_util_4 ( 0,  0, 4,  9, 15);
   print_util_4 ( 0,  0, 6, 14, 13);
   print_util_4 ( 0,  0, 6, 14, 14);
   print_util_4 ( 0,  0, 9,  1, 12);
   print_util_4 ( 0,  0, 9,  1, 13);
   print_util_4 (12, 19, 6, 15,  0);
   
   printf ("\n\n3. Test of day ruler.\n\n");
   print_util_5 ();

   for (kin = 0; kin < 22; kin++)
       print_util_6 (0, 0, 0, 0, kin);
      
   print_util_6 (12, 19, 6, 15, 0);
      
   printf ("\nEnd of Maya day characteristic function tests.\n");
   
   return;  
}

void print_util_1 (void)
{
   printf ("- Long Count -\n");
   printf ("Cy Ka Tu Ui Ki       Sum      Day Color \n");
   printf ("-- -- -- -- --   ----------   ----------\n\n");
   
   return;
}

void print_util_2 (int cycle, int katun, int tun, int uinal, int kin)
{
   long sum;
   struct CR_DATE cr;
   
   cr = make_cr_date (cycle, katun, tun, uinal, kin);
   sum = cr_date_to_long (&cr);
   printf ("%2d %2d %2d %2d %2d   %10ld   %10s\n", 
           cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin, sum, 
           maya_day_color (&cr));
           
   return;        
}

void print_util_3 (void)
{
   printf ("- Long Count -\n");
   printf ("Cy Ka Tu Ui Ki       Sum      Day Direction\n");
   printf ("-- -- -- -- --   ----------   -------------\n\n");
   
   return;
}

void print_util_4 (int cycle, int katun, int tun, int uinal, int kin)
{
   long sum;
   struct CR_DATE cr;
   
   cr = make_cr_date (cycle, katun, tun, uinal, kin);
   sum = cr_date_to_long (&cr);
   printf ("%2d %2d %2d %2d %2d   %10ld   %10s\n", 
           cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin, sum, 
           maya_day_direction (&cr));
           
   return;        
}

void print_util_5 (void)
{
   printf ("- Long Count -\n");
   printf ("Cy Ka Tu Ui Ki       Sum      Day Ruler \n");
   printf ("-- -- -- -- --   ----------   ----------\n\n");
   
   return;
}

void print_util_6 (int cycle, int katun, int tun, int uinal, int kin)
{
   long sum;
   struct CR_DATE cr;
   
   cr = make_cr_date (cycle, katun, tun, uinal, kin);
   sum = cr_date_to_long (&cr);
   printf ("%2d %2d %2d %2d %2d   %10ld   %10s\n", 
           cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin, sum, 
           maya_day_ruler (&cr));
           
   return;        
}

/* 
   NOTES:
   
1. As of 31 JUL 1994, the color and direction routines probably do 
   not function correctly.
      
   The information used to construct these routines is the following:
      
   1.1. "A Forest of Kings", page 66, gives the 4 directions and their
        associated colors, as East/Red, North/White, West/Black and
        South/Yellow. The East is stated to be 'the most important'
        direction, but the order given is not stated to be the Maya 
        order.
           
   1.2. Page 78 states that time was divided into 'quadrants' of 819 
        days each, and that each direction was ruled by a 'Kawil' 
        during that quadrant. Each Kawil is associated with one of 
        the four colors and directions.
           
   1.3. Note 31, page 429, states that the first 819-day count station 
        began 6.15.0 before the creation day, and is associated with
        the birth of the mother of the gods.
           
   1.4. Page 83 states that 01 JAN 2000  falls on day 1867260 since Maya 
        day 0 (correct), and that this day is "2 years, 50 days" after the 
        beginning of the 2282nd quadrant. The color and direction for 
        this day are given as "White" and "North". The date 01 JAN 2000 
        is incorrectly stated to be the beginning of the second millennium 
        in the Western calendar. Coe commits the same error, incidentally, 
        in "Breaking the Maya Code", page 134.
           
        The problem with this information is that the offset of 6.15.0
        in (1.3.) above translates into (6 x 360 + 15 x 20) = 2460 days. 
        Added to the 1867260 of the Long Count, we have a total of
        1869720 days, since the beginning of the 819-day quadrant system.
        Divided by 819, this gives 2282 complete quadrants and a remainder 
        of 762 days. 
           
        This result presents several problems. First, the calculation
        shows that the 2282nd quadrant has been completed, and the day
        is within the 2283rd quadrant, not within the 2282nd.
           
        Second, two 365-day years and 50 days is (2 x 365 + 50) = 780 
        days, not 762. 
           
        Perhaps significantly, a transposition error from '365' to '356' 
        would give 2 x 356 + 50, or 762. So, the math and the statements 
        are not consistent at this point.
           
        Approaching the result from the other direction, and assuming
        the 2282nd quadrant and 2 years and 50 days information to be
        correct, we would have 2281 quadrants of 819 days complete, so
        2281 x 819 = 1868139 days, and 1868139 + (2 x 365 + 50) = 1868919
        days. Removing the 2460 days of the offset before creation, we
        have 1866459 days as a resulting Long Count. This is 801 days
        before the 1867260 figure. Again, note that the transposition of
        365 to 356 would give (2 x 356 = 712), not (2 x 365 = 730), or
        a difference of 730 - 712 = 18 days. The 18 days, added to the 
        801 day difference, is 801 + 18 = 819 days, or one full quadrant.
        Thus, assuming a transposition error of '356' for '365', and also
        assuming that the quotient of 2282 was erroneously interpreted to
        mean that the resulting day occurred IN the 2282nd quadrant, 
        instead of meaning that the 2282nd quadrant had been completed,
        the results can be explained.
           
        This routine assumes that the Long Count is correct, since
        that can be verified, and that the 6.15.0 offset is correct,
        and that the result is 2282 quadrants, 762 days. It assumes that
        the information regarding quadrant, years and days contains 
        mathematical errors. Therefore, the day is in quadrant 2283, 
        and this quadrant corresponds to White/North.
           
   1.5. Typically, Michael Coe's work does not actually supply any hard
        data. The color/direction system is mentioned, but no order is
        supplied, and no dates are correlated. ("Breaking the Maya Code").
           
   1.6. Page 67, "A Forest of Kings", supplies the Maya words for these
        colors and directions as:
           
           East  = lakin   Red    = chac
           North = xaman   White  = zac
           West  = chikin  Black  = ek
           South = nohol   Yellow = kan
           
   1.7. Note that "Maya Cosmos", pages 71-73, identifies 4 cardinal 
        directions, and the 4 intermediate ones, as well, and claims
        that the world is partitioned in an 8-fold pattern. 
           
        On page 419 of this work, it is stated that, 'clockwise 
        circulation was used in the 819-day count of the Classic period', 
        suggesting the order East-South-West-North. This page also
        states that the counterclockwise order was used in Landa's time
        for New Year's ceremonies and is used at Zinacantan today.
           
        Accordingly, this routine assumes the clockwise direction.
*/

/* mdquadix.c

   Utility routine calculates the quadrant index for a given day in the
   Maya calendar Long Count. The Maya divided the calendar into groups 
   of 819 days. Each group was associated with one of four colors and
   directions.
   
   INPUTS:
   1. cr, pointer to a CR_DATE structure, containing the Long Count
      date for which the quadrant index is desired.
      
   OUTPUTS:
   1. Returned by routine, type int, the quadrant index for the given
      Long Count date.
      
   NOTES:
   1. This routine assumes the following relationships:
   
      1.1. A clockwise order to the directions of East-South-West-North.
      
      1.2. The following correspondence of quadrant index modulo 4 to
           directions:
           
           0 = South, 1 = West, 2 = North, 3 = East.
           
   2. This routine assumes that the 819-day quadrant system started
      6.15.0 (= 2460 days) prior to Maya Day 0, or creation day.
*/

#include "maya_2.h"
 
int maya_day_quadrant_index (struct CR_DATE *cr)
{
   int index;
   long sum, quad, rem;
   
   sum = cr_date_to_long (cr);
   sum += 2460L;
   quad = sum / 819L;
   rem = (quad - ((quad / 4L) * 4L));
   index = (int) rem;
   
   return (index);
} 
   
char *maya_day_color (struct CR_DATE *cr)
{
   char *tab [4] = {"Yellow", "Black", "White", "Red"};
   int index;
   
   index = maya_day_quadrant_index (cr);
   
   return (tab [index]);
}

char *maya_day_direction (struct CR_DATE *cr)
{
   char *tab [4] = {"South", "West", "North", "East"};
   int index;
   
   index = maya_day_quadrant_index (cr);
   
   return (tab [index]);
}

/* md_ruler.c

   Utility routine calculates the 'Lord of the Night' which rules a
   given day in the Maya calendar system.
   
   INPUTS:
   1. cr, pointer to a CR_DATE structure, containing the Maya calendar
      Long Count date, for which the rule is desired.
      
   OUTPUTS:
   1. Returned by routine, string, designating the particular Lord of
      the Night for the given Long Count date by its ordinal number.
      These are "First", Second", ..., through "Ninth".
         
   NOTES:
   1. This routine does not validate the CR_DATE date. Use the routine
      in this series, 'valid_cr_date ()' for this purpose.
      
   2. The starting point and order for the rulers of the days are given
      in "A Forest of Kings", page 82, where it is stated that the ninth
      Lord of the Night ruled Maya day 0, and that the first Lord ruled the
      following day, etc.
      
    3. If the output of this routine is assigned to an area, the length
       of the area must be adequate to handle the maximum length string
       returned by this routine, which is 8 characters, including the 
       terminating null.  
*/

#include "maya_2.h"

char *maya_day_ruler (struct CR_DATE *cr)
{
   char *tab [9] = {"Ninth", "First", "Second", 
                    "Third", "Fourth", "Fifth", 
                    "Sixth", "Seventh", "Eighth"};
   int rem;
   long sum;
   
   sum = cr_date_to_long (cr);
   rem = (int) (sum - ((sum / 9L) * 9L));
   
   return (tab [rem]);
}
