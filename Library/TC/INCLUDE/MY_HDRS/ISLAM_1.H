/* islam_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions
   and data structures for applications involving the Islamic calendar 
   system.

   Header files in this series are:
   
   1. "islam_1.h", definitions and data structures.
   2. "islam_2.h", basic function prototypes.
   3. "islam_3.h", function prototypes for special dates.
   
*/

#ifndef __ISLAM_1_H
#define __ISLAM_1_H

#include "dateinfo.h"

/* 
   Definitions for distinguishing between civil and astronomical 
   starting points for the Islamic calendar.
   
   Two different initial epochs have been used for the Islamic calendar.
   The astronomical epoch sets Anno Hegirae 1, Muharram 1 to A.D. 622
   July 15, which is Julian Day 1948439. The civil epoch sets this date
   to one day later, on July 16, or Julian Day 1948440.
   
   Caliph 'Umar I is credited with establishing the Hijra Era, in A.H. 17.
   The difficulty stems from the fact that the method for determining the
   initial date is not known. Calculations show that the astronomical
   New Moon (conjunction) occurred on A.D. 622 July 14 at 0444 hours, so
   the first sighting of the crescent most probably occurred on the evening
   of 16 July.
   
   Information from 'Explanatory Supplement to the Astronomical Almanac',
   Chapter 12, pages 589-591, and 604-605.
   
*/

#define ISLAM_ASTRO 0   
#define ISLAM_CIVIL 1

/* 

Default in system as issued is to use the civil epoch. To change the
system to default to the astronomical epoch, change the default value
from '1' to '0' in the following line.

*/
   
#define EPOCH_DEFAULT 1

#endif
