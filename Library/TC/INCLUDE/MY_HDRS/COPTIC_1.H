/* coptic_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions
   and data structures for applications involving the Egyptian Coptic 
   calendar system.

   The header files in this series are:
   
   1. "coptic_1.h", definitions and data strutures.
   2. "coptic_2.h", basic function prototypes, Egyptian Coptic.
*/

#ifndef __COPTIC_1_H
#define __COPTIC_1_H

#include "dateinfo.h"

/* 
   Most of the information in this section is derived from O. L. Harvey,
   "Calendar Calculations by Way of the Julian Day Number", American
   Philosophical Society, Philadelphia, 1983, pages 25-29.

   In the fourth century A.D., the Christian Egyptians were persuaded 
   to adopt the Alexandrian calendar, and began dating according
   to the regnal years of the Roman emperor Diocletian. Thus, the zero 
   point for the Diocletian dating is JD 1824664. This adoption created
   the 'Coptic' calendar, in effect.

   The user may change the SCDTL offsets to any of the other offsets, 
   or to another date, where research warrants. The 'L' suffix should 
   be preserved in any substitution, since the usage of this offset is 
   as 'type long'.
   
   The offsets for calendars related to the 'Egyptian' series, in the 
   Julian Day number system, are:

   Name           Offset in days  Equivalent Date
   -------------  --------------  ---------------
      
   Julian Sothic      705132        -2782 JUL 19
   Senwosret III     1035092        -1879 DEC 05
   Amenhotep I       1157002        -1545 SEP 13
   Nabonassar        1448272         -747 FEB 25
   Alexandrian       1712167          -25 AUG 29
   Diocletian        1824664          283 AUG 29
   Coptic            1824664          283 AUG 29 

   NOTE carefully that actual use of the offset requires attention to 
   the fact that these are offsets for day 0. In other words, the offset
   identifies the day BEFORE the calendar starts with month 1, day 1,
   so in actual practice for calculations, the offset will normally
   differ by 1 from the value given above.
    
*/

#define COPTIC_OFFSET 1824664L
   
#endif
