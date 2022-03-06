/* jalali_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Jalali calendar.
   
   Header files in this series are:
   
   1. "jalali_2.h", basic function prototypes.
   
*/

#ifndef __JALALI_2_H
#define __JALALI_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern int jalali_leap_year (int year);
extern int valid_date_jalali (struct DATE_INFO *date);
extern int jalali_days_in_month (int year, int month);
extern char *jalali_month_name (int month);
extern char *jalali_month_abbreviation (int month);
extern struct DATE_INFO JD0_to_jalali_date (double jd);
extern double jalali_date_to_JD0 (struct DATE_INFO *date);

#endif
