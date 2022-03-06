/* syria_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Syrian calendar system.
   
   Header files in this series are:
   
   1. "syria_1.h", definitions and data structures.
   2. "syria_2.h", basic function prototypes.
   
*/

#ifndef __SYRIA_2_H
#define __SYRIA_2_H

#include "syria_1.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_syrian_date (double jd);
extern int valid_date_syrian (struct DATE_INFO *date);
extern double syrian_date_to_JD0 (struct DATE_INFO *date);
extern int syrian_days_in_month (int year, int month);
extern int syrian_leap_year (int year);
extern char *syrian_month_name (int month_index);

#endif
