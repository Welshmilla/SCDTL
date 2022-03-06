/* armeni_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Armenian mobile calendar 
   system.
   
   Header files in this series are:
   
   1. "armeni_2.h", basic function prototypes.
   
*/

#ifndef __ARMENI_2_H
#define __ARMENI_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern double armenian_date_to_JD0 (struct DATE_INFO *date);
extern int armenian_days_in_month (int month_index);
extern struct DATE_INFO JD0_to_armenian_date (double jd);
extern int valid_date_armenian (struct DATE_INFO *date);

#endif
