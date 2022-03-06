/* worldc_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the World Calendar system.
   
   Header files in this series are:
   
   1. "worldc_2.h", basic function prototypes.
   
*/

#ifndef __WORLDC_2_H
#define __WORLDC_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern int day_number_to_wc_DOW_index (int year, int n);
extern struct DATE_INFO gregorian_proleptic_to_wc_date 
              (struct DATE_INFO *date);
extern struct DATE_INFO JD0_to_wc_date (double jd);
extern int valid_date_wc (struct DATE_INFO *date);
extern int wc_date_to_day_number (struct DATE_INFO *date);
extern struct DATE_INFO wc_date_to_gregorian_proleptic 
              (struct DATE_INFO *date);
extern double wc_date_to_JD0 (struct DATE_INFO *date);
extern int wc_days_in_month_conv (int year, int month);
extern int wc_days_in_month_true (int month);
extern int wc_leap_year (int year);
extern char *wc_month_abbreviation (int month);
extern char *wc_month_name (int month);

#endif
