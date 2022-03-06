/* ethiop_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Ethiopic calendar system.
   
   Header files in this series are:
   
   1. "ethiop_2.h", basic function prototypes.
   
*/

#ifndef __ETHIOP_2_H
#define __ETHIOP_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern double ethiopian_date_to_JD0 (struct DATE_INFO *date);
extern int ethiopian_days_in_month (int year, int month);
extern int ethiopian_leap_year (int year);
extern char *ethiopian_month_name (int month);
extern struct DATE_INFO JD0_to_ethiopian_date (double jd);
extern int valid_date_ethiopian (struct DATE_INFO *date);

#endif
