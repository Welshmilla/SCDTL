/* bahai_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic 
   function prototypes for applications involving the Baha'i faith 
   calendar system.
   
   Header files in this series are:
   
   1. "bahai_1.h", definitions and data structures.
   2. "bahai_2.h", basic function prototypes.
*/

#ifndef __BAHAI_2_H
#define __BAHAI_2_H

#include "bahai_1.h"

/* Basic function prototypes */

extern struct DATE_INFO badi_date_to_bahai_date 
                        (struct BADI_DATE *badi);
extern char *badi_year_name (int year);                        
extern struct DATE_INFO bahai_date_N_days_after_date 
                        (double n, struct DATE_INFO *date);              
extern struct DATE_INFO bahai_date_N_days_before_date 
                        (double n, struct DATE_INFO *date);
extern struct BADI_DATE bahai_date_to_badi_date 
                        (struct DATE_INFO *bahai);                        
extern struct DATE_INFO bahai_date_to_gregorian_date 
                        (struct DATE_INFO *date);
extern double bahai_date_to_JD0 (struct DATE_INFO *date);
extern struct DATE_INFO bahai_date_today (void);
extern char *bahai_day_name (int day_index);
extern char *bahai_day_of_week_name (int day_index);
extern int bahai_days_in_month (int year, int month);
extern int bahai_leap_year (int year);
extern char *bahai_month_name (int month_index);
extern int bahai_year_type (int year);
extern double days_between_bahai_dates 
              (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern double days_since_bahai_date (struct DATE_INFO *date);
extern double days_until_bahai_date (struct DATE_INFO *date);
extern struct DATE_INFO gregorian_date_to_bahai_date 
                        (struct DATE_INFO *date);
extern struct DATE_INFO JD0_to_bahai_date (double jd0);
extern int valid_date_badi (struct BADI_DATE *badi);
extern int valid_date_badi_max (struct BADI_DATE *badi);
extern int valid_date_bahai (struct DATE_INFO *d);

#endif
