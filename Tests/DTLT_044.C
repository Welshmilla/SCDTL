/* dtlt_044.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the Jewish calendar birthday function.
   
   Rules are those given in "The Comprehensive Hebrew Calendar", 
   Arthur Spier, Behrman House, Inc., New York, 1952, pages 4 - 7.

   The years used for testing are selected sample years of the 14
   'types' of year, or 'Kebioth'. This test selects each one of the
   Kebioth, and tests the functions against each of the other types.
   The tests runs for each month of each selected year, and tests
   days 1, 15 and the last day of the month. This last test exercises
   the exception logic for Heshvan, Kislev and Adar I.
   
   These are:
   
   Year   Type  Common/leap  Regular/defective/excessive
   ----   ----  -----------  ---------------------------
   
   5726    A    Common       Defective
   5737    B    Common       Defective
   5735    C    Common       Regular
   5728    D    Common       Regular
   5729    E    Common       Excessive
   5734    F    Common       Excessive
   5723    G    Common       Excessive
   
   5722    A'   Leap         Defective
   5714    B'   Leap         Defective
   5730    C'   Leap         Defective
   5738    D'   Leap         Regular
   5725    E'   Leap         Excessive
   5727    F'   Leap         Excessive
   5736    G'   Leap         Excessive
    
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

void print_util (int o_yr, int mo, int da, int a_yr);

void main (void)
{
   printf ("\nTest of Jewish calendar birthday function.\n\n");
   printf ("        Original                  Date of\n");
   printf ("------- Birthday ------   ----- Anniversary ----\n");
   printf ("Year      Month     Day   Year    Month      Day\n");
   printf ("----   ----------   ---   ----  ----------   ---\n\n");
   
   /* Common regular year, not Adar */
   print_util (5735, 12, 15, 5726);        /* common year */
   print_util (5735, 12, 15, 5722);        /* leap year   */
   
   /* Common deficient year, not Adar */
   print_util (5726, 12, 15, 5735);        /* common year */
   print_util (5726, 12, 15, 5738);        /* leap year   */
   
   /* Common excessive year, not Adar */
   print_util (5729, 12, 15, 5723);        /* common year */
   print_util (5729, 12, 15, 5736);        /* leap year   */
   
   /* Common regular year, Adar */
   print_util (5735, 6, 15, 5737);        /* common year */
   print_util (5735, 6, 15, 5714);        /* leap year   */
   
   /* Common deficient year, Adar */
   print_util (5726, 6, 15, 5728);        /* common year */
   print_util (5726, 6, 15, 5738);        /* leap year   */
   
   /* Common excessive year, Adar */
   print_util (5729, 6, 15, 5734);        /* common year */
   print_util (5729, 6, 15, 5727);        /* leap year   */
   
   /* Leap regular year, not Adar I */
   print_util (5738, 9, 15, 5726);        /* common year */
   print_util (5738, 9, 15, 5722);        /* leap year   */
   
   /* Leap deficient year, not Adar I */
   print_util (5722, 9, 15, 5735);        /* common year */
   print_util (5722, 9, 15, 5738);        /* leap year   */
   
   /* Leap excessive year, not Adar I */
   print_util (5725, 9, 15, 5729);        /* common year */
   print_util (5725, 9, 15, 5727);        /* leap year   */
   
   /* Leap regular year, Adar I, not 30 */
   print_util (5738, 6, 15, 5737);        /* common year */
   print_util (5738, 6, 15, 5714);        /* leap year   */
   
   /* Leap deficient year, Adar I, not 30 */
   print_util (5722, 6, 15, 5728);        /* common year */
   print_util (5722, 6, 15, 5738);        /* leap year   */
   
   /* Leap excessive year, Adar I, not 30 */
   print_util (5725, 6, 15, 5734);        /* common year */
   print_util (5725, 6, 15, 5727);        /* leap year   */
   
   /* Leap regular year, Adar I, 30 */
   print_util (5738, 6, 30, 5726);        /* common year */
   print_util (5738, 6, 30, 5722);        /* leap year   */
   
   /* Leap deficient year, Adar I, 30 */
   print_util (5722, 6, 30, 5735);        /* common year */
   print_util (5722, 6, 30, 5738);        /* leap year   */
   
   /* Leap excessive year, Adar I, 30 */
   print_util (5725, 6, 30, 5729);        /* common year */
   print_util (5725, 6, 30, 5727);        /* leap year   */
   
   /* Leap regular year, Adar II */
   print_util (5738, 7, 15, 5726);        /* common year */
   print_util (5738, 7, 15, 5722);        /* leap year   */
   
   /* Leap deficient year, Adar II */
   print_util (5722, 7, 15, 5735);        /* common year */
   print_util (5722, 7, 15, 5738);        /* leap year   */
   
   /* Leap excessive year, Adar II */
   print_util (5725, 7, 15, 5723);        /* common year */
   print_util (5725, 7, 15, 5736);        /* leap year   */
   
   /* Common excessive year, Heshvan 30 */
   print_util (5734, 2, 30, 5736);        /* excessive year */
   print_util (5734, 2, 30, 5737);        /* defective year */
   
   /* Leap excessive year, Heshvan 30 */
   print_util (5736, 2, 30, 5729);        /* excessive year */
   print_util (5736, 2, 30, 5735);        /* defective year */
   
   /* Common regular year, Kislev 30 */
   print_util (5728, 3, 30, 5735);        /* common regular year   */
   print_util (5728, 3, 30, 5726);        /* common defective year */
   
   /* Common excessive year, Kislev 30 */
   print_util (5723, 3, 30, 5728);        /* common regular year   */
   print_util (5723, 3, 30, 5737);        /* common defective year */
   
   /* Leap regular year, Kislev 30 */
   print_util (5738, 3, 30, 5727);        /* leap excessive year */
   print_util (5738, 3, 30, 5722);        /* leap defective year */
   
   /* Leap excessive year, Kislev 30 */
   print_util (5727, 3, 30, 5736);        /* leap excessive year */
   print_util (5727, 3, 30, 5714);        /* leap defective year */
                  
   printf ("\nEnd of Jewish birthday function test.\n");
          
   return;
}

void print_util (int o_yr, int mo, int da, int a_yr)
{
   struct DATE_INFO orig, anniv;
   
   orig.year = o_yr;
   orig.month = mo;
   orig.day = da;
   
   anniv = jewish_birthday (&orig, a_yr);
   printf ("%4d   %10s   %3d   %4d   %10s   %3d\n",
           orig.year, 
           jewish_month_name (orig.year, orig.month), 
           orig.day,
           anniv.year, 
           jewish_month_name (anniv.year, anniv.month), 
           anniv.day);
           
   return;           
}
