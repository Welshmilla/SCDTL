/* alexan_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Alexandrian calendar system.
   
   Header files in this series are:
   
   1. "alexan_2.h", basic function prototypes.
   
*/

#ifndef __ALEXAN_2_H
#define __ALEXAN_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_alexandrian_date (double jd);
extern double alexandrian_date_to_JD0 (struct DATE_INFO *date);
extern int alexandrian_days_in_month (int year, int month);
extern char *alexandrian_month_name (int month);
extern int valid_date_alexandrian (struct DATE_INFO *date);
extern int alexandrian_leap_year (int year);

#endif
