/* persis_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic 
   function prototypes for applications involving the Persian Solar 
   calendar system.

   The header files in this series are:
   
   1. "persis_1.h", definitions and data structures.
   2. "persis_2.h", basic function prototypes, Persian Solar.
*/

#ifndef __PERSIS_2_H
#define __PERSIS_2_H

#include "persis_1.h"

extern struct DATE_INFO date_N_days_after_persis_date 
       (double n, struct DATE_INFO *date);
extern struct DATE_INFO date_N_days_before_persis_date 
       (double n, struct DATE_INFO *date);
extern struct DATE_INFO day_number_to_persis_date (int year, int n);
extern double days_between_persis_dates 
       (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern double days_since_persis_date (struct DATE_INFO *date);
extern double days_until_persis_date (struct DATE_INFO *date);
extern struct DATE_INFO JD0_to_persis_date (double jd0);
extern struct DATE_INFO persis_date_today (void);
extern double persis_date_to_JD0 (struct DATE_INFO *date);
extern char *persis_day_name (int day_index);
extern int persis_days_in_month (int year, int month);
extern int persis_leap_year (int year);
extern char *persis_month_name (int month);
extern int persis_day_number (struct DATE_INFO *date);
extern int valid_date_persis (struct DATE_INFO *date);
   
#endif
