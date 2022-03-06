/* egypt_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions
   and data structures for applications involving the ancient Egyptian 
   calendar system.

   The header files in this series are:
   
   1. "egypt_1.h", definitions and data strutures.
   2. "egypt_2.h", basic function prototypes, ancient Egyptian.
*/

#ifndef __EGYPT_1_H
#define __EGYPT_1_H

#include "dateinfo.h"

/* 
   Most of the information in this section is derived from O. L. Harvey,
   "Calendar Calculations by Way of the Julian Day Number", American
   Philosophical Society, Philadelphia, 1983, pages 25-29.

   The ancient Egyptian calendar has consisted of 12 months of 30 days
   and an epagomenal period of 5 days, making a total of 365 days, for
   many centuries. 
   
   Note that this number of days is short of a solar year by roughly a 
   quarter day, and thus the calendar gains roughly one day every four 
   years, relative to the sun's actual position a year before.   
   
   At a point which has not been determined precisely, the Egyptian 
   calendar was given a 'true' beginning point, associated with the
   heliacal rising of the star Sirius. The Greek pronunciation of the
   name of this star is 'Sothis', so the period of time which is consumed
   as the Egyptian calendar moves through the year and returns again to
   the heliacal rising of Sirius is termed a 'Sothic cycle'. This period
   is one of roughly 1460 years.
   
   The earliest zero point, then, is the Julian Sothic Cycle which uses
   the Julian Day number 705132 as year 0, day 0. Note that this date is
   established as an early date for an heliacal rising of Sirius, and does
   not imply that the Egyptians began using the Sothic cycle to mark the
   start of the year at that time.
   
   There are two cases of surviving Egyptian records which supply a date
   for an heliacal rising of Sirius. These are:
   
   1. Twelfth dynasty, Senwosret III, year 16, month 8, day 7.
   2. Eighteenth dynasty, Amenhotep I, year 9, month 11, day 9.
   
   Zero points may thus be determined for these dates as:
   
   1. Julian Day number 1035092 (Senwosret).
   2. Julian Day number 1157002 (Amenhotep).
   
   Note that heliacal risings occur at different times, depending 
   upon the latitude of the observation. Since the latitudes of these
   observations are not known, there is some necessary uncertainty in 
   these dates.
  
   The 'Canon of Kings' of the astronomer Ptolemy lists the lengths of 
   reigns of various Mediterranean rulers back to the year 747 B.C. The
   earliest complete records begin with the Babylonian king Nabu-nasir,
   pronounced 'Nabonassar' in Greek. Thus, another zero point for the
   Egyptian calendar is the Nabonassar Era, setting day 0 year 0 at
   Julian Day number 1448272.
   
   After the Roman conquest of Egypt, Augustus instituted the 'Julian'
   reform in Alexandria, adding an intercalary day. The Alexandrian
   zero point is JD 1712167. At this point, the Egyptian year theoretically
   became synchronized to the Julian calendar, such that 29 August became
   the first of the year (30 August in years preceding Julian leap years).
   
   The Egyptians, however, calendrically ignored Augustus, just as they
   had ignored Ptolemy III Euergetes in 237 B.C., who had also decreed
   an intercalary day every four years.
   
   Finally, in the fourth century A.D., the Christian Egyptians were 
   persuaded to adopt the Alexandrian calendar, and began dating according
   to the regnal years of the Roman emperor Diocletian. Thus, the zero 
   point for the Diocletian dating is JD 1824664. This adoption created
   the 'Coptic' calendar, in effect.

   The SCDTL system issues the Egyptian series with the Julian Sothic
   zero point as the default for the ancient Egyptian calendar, as this 
   is the earliest offset which is known with any degree of certainty. 
   The user may change this to any of the other offsets, or to another 
   date, where research warrants. The 'L' suffix should be preserved
   in any substitution, since the usage of this offset is as 'type long'.
   
   In summary, then the offsets for the Julian Day number system are:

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

#define EGYPT_OFFSET 705133L
   
#endif
