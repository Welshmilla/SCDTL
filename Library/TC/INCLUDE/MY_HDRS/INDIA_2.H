/* india_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Indian civil calendar system.
   
   Header files in this series are:
   
   1. "india_2.h", basic function prototypes.
*/

#ifndef __INDIA_2_H
#define __INDIA_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern double days_between_indian_dates (struct DATE_INFO *d1, 
                                         struct DATE_INFO *d2);
extern double days_since_indian_date (struct DATE_INFO *date);
extern double days_until_indian_date (struct DATE_INFO *date);
extern struct DATE_INFO indian_date_N_days_after_date 
                        (double n, struct DATE_INFO *d);
extern struct DATE_INFO indian_date_N_days_before_date 
                        (double n, struct DATE_INFO *d);
extern double indian_date_to_JD0 (struct DATE_INFO *date);
extern struct DATE_INFO indian_date_today (void);
extern int indian_days_in_month (int month_index);
extern int indian_leap_year (int year);
extern char *indian_month_name (int month_index);
extern struct DATE_INFO JD0_to_indian_date (double jd);
extern int valid_date_indian (struct DATE_INFO *date);

#endif
