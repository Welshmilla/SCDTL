/* syria_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions
   and data structures for applications involving the Syrian calendar 
   system.

   Header files in this series are:
   
   1. "syria_1.h", definitions and data structures.
   2. "syria_2.h", basic function prototypes.
*/

#ifndef __SYRIA_1_H
#define __SYRIA_1_H

#include "dateinfo.h"

/*
   Hatcher defines the epoch for the Syrian calendar as 01 OCT -311.
   Parise defines the epoch as 09 OCT -312, 357 days earlier. The two
   epochs are defined below in terms of their Julian Day numbers.
*/

#define SYRIAN_EPOCH_H 1607739L
#define SYRIAN_EPOCH_P 1607382L
   
#endif
