/* dtlt_045.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the Jewish calendar Yahrzeit function.
   
   Rules are those given in "The Comprehensive Hebrew Calendar", 
   Arthur Spier, Behrman House, Inc., New York, 1952, pages 4 - 7.

   The years used for most of the testing are selected sample years 
   of the 14 'types' of year, or 'Kebioth'. These tests select certain 
   years which match specific types. Day 15 is used as a generic day
   in a month where end-of-month is not required.
   
   Tests for Heshvan 30 and Kislev 30 require a different approach,
   since the rule specifies that the number of days in the month for 
   the first year after death is a determining factor in the observation
   of Yahrzeit thereafter. In these tests, years are selected on the
   basis of the presence or absence of the required days, in both the
   original and anniversary dates.
   
   The Kebioth sample years are:
   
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
   printf ("\nTest of Jewish calendar Yahrzeit function.\n\n");
   printf ("        Original                  Date of\n");
   printf ("------ Death day ------   ------- Yahrzeit -----\n");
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
   
   /* Heshvan 30 tests */
   
   print_util (5665, 2, 30, 5669);   /* exc, exc, exc - Heshvan 30 */
   print_util (5665, 2, 30, 5667);   /* exc, exc, reg - Kislev 1   */
   print_util (5665, 2, 30, 5668);   /* exc, exc, def - Kislev 1   */
   
   print_util (5673, 2, 30, 5676);   /* exc, reg, exc - Heshvan 30 */
   print_util (5673, 2, 30, 5677);   /* exc, reg, reg - Heshvan 29 */
   print_util (5673, 2, 30, 5675);   /* exc, reg, def - Heshvan 29 */
   
   print_util (5682, 2, 30, 5685);   /* exc, def, exc - Heshvan 30 */
   print_util (5682, 2, 30, 5684);   /* exc, def, reg - Heshvan 29 */
   print_util (5682, 2, 30, 5687);   /* exc, def, def - Heshvan 29 */
   
   /* Kislev 30 tests */
   
   print_util (5664, 3, 30, 5667);   /* reg, exc, reg - Kislev 30 */
   print_util (5664, 3, 30, 5666);   /* reg, exc, exc - Kislev 30 */
   print_util (5664, 3, 30, 5668);   /* reg, exc, def - Tevet 1   */
   
   print_util (5667, 3, 30, 5671);   /* reg, def, reg - Kislev 30 */
   print_util (5667, 3, 30, 5669);   /* reg, def, exc - Kislev 30 */
   print_util (5667, 3, 30, 5670);   /* reg, def, def - Kislev 29 */
                   
   print_util (5673, 3, 30, 5677);   /* exc, reg, reg - Kislev 30 */
   print_util (5673, 3, 30, 5676);   /* exc, reg, exc - Kislev 30 */
   print_util (5673, 3, 30, 5675);   /* exc, reg, def - Tevet 1   */

   print_util (5681, 3, 30, 5684);   /* exc, exc, reg - Kislev 30 */
   print_util (5681, 3, 30, 5685);   /* exc, exc, exc - Kislev 30 */
   print_util (5681, 3, 30, 5683);   /* exc, exc, def - Tevet 1   */
   
   print_util (5682, 3, 30, 5684);   /* exc, def, reg - Kislev 30 */
   print_util (5682, 3, 30, 5685);   /* exc, def, exc - Kislev 30 */
   print_util (5682, 3, 30, 5687);   /* exc, def, def - Kislev 29 */
                   
   printf ("\nEnd of Jewish Yahrzeit function test.\n");
          
   return;
}

void print_util (int o_yr, int mo, int da, int a_yr)
{
   struct DATE_INFO orig, anniv;
   
   orig.year = o_yr;
   orig.month = mo;
   orig.day = da;
   
   anniv = yahrzeit (&orig, a_yr);
   printf ("%4d   %10s   %3d   %4d   %10s   %3d\n",
           orig.year, 
           jewish_month_name (orig.year, orig.month), 
           orig.day,
           anniv.year, 
           jewish_month_name (anniv.year, anniv.month), 
           anniv.day);
           
   return;           
}
