/* macedo_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Macedonian calendar system.
   
   Header files in this series are:
   
   1. "macedo_2.h", basic function prototypes.
   
*/

#ifndef __MACEDO_2_H
#define __MACEDO_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_macedonian_date (double jd);
extern double macedonian_date_to_JD0 (struct DATE_INFO *date);
extern int macedonian_days_in_month (int year, int month);
extern int macedonian_leap_year (int year);
extern char *macedonian_month_name (int month_index);
extern int valid_date_macedonian (struct DATE_INFO *date);

#endif
