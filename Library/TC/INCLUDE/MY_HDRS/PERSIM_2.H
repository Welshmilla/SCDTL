/* persim_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Persian Mobile calendar 
   system.
   
   Header files in this series are:
   
   1. "persim_2.h", basic function prototypes.
   
*/

#ifndef __PERSIM_2_H
#define __PERSIM_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_persim_date (double jd);
extern double persim_date_to_JD0 (struct DATE_INFO *date);
extern int persim_days_in_month (int month_index);
extern char *persim_month_name (int month_index);
extern int valid_date_persim (struct DATE_INFO *date);

#endif
