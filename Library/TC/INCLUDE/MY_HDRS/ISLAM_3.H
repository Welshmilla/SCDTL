/* islam_3.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the function 
   prototypes for days of observance and other special dates in the 
   Islamic calendar system.
   
   Header files in this series are:
   
   1. "islam_1.h", definitions and data structures.
   2. "islam_2.h", basic function prototypes.
   3. "islam_3.h", function prototypes for special dates.   
*/

#ifndef __ISLAM_3_H
#define __ISLAM_3_H

#include "islam_1.h"

/* Function prototypes for days of observance */

extern struct DATE_INFO birth_of_prophet (int ah_year);
extern struct DATE_INFO end_of_fast (int ah_year);
extern struct DATE_INFO first_fast (int ah_year);
extern struct DATE_INFO islamic_new_year (int ah_year);
extern struct DATE_INFO night_of_ascent (int ah_year);
extern struct DATE_INFO night_of_ordination (int ah_year);
extern struct DATE_INFO night_of_power (int ah_year);
extern struct DATE_INFO pilgrimage (int ah_year);

#endif
