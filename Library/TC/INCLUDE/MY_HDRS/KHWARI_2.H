/* khwari_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Khwarizmian mobile calendar 
   system.
   
   Header files in this series are:
   
   1. "khwari_2.h", basic function prototypes.
   
*/

#ifndef __KHWARI_2_H
#define __KHWARI_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_khwarizmian_date (double jd);
extern double khwarizmian_date_to_JD0 (struct DATE_INFO *date);
extern int khwarizmian_days_in_month (int month_index);
extern int valid_date_khwarizmian (struct DATE_INFO *date);

#endif
