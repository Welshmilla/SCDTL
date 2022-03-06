/* islam_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Islamic calendar system.
   
   Header files in this series are:
   
   1. "islam_1.h", definitions and data structures.
   2. "islam_2.h", basic function prototypes.
   3. "islam_3.h", function prototypes for special dates.   
*/

#ifndef __ISLAM_2_H
#define __ISLAM_2_H

#include "islam_1.h"

/* Basic function prototypes */

extern double days_between_islamic_dates (struct DATE_INFO *d1, 
              struct DATE_INFO *d2);
extern double days_since_islamic_date (struct DATE_INFO *date);
extern double days_until_islamic_date (struct DATE_INFO *date);
extern long epoch_start (int epoch_indicator);
extern struct DATE_INFO islamic_date_N_days_after_date (double n,
                        struct DATE_INFO *date);
extern struct DATE_INFO islamic_date_N_days_before_date (double n,
                        struct DATE_INFO *date);
extern struct DATE_INFO islamic_date_today (void);
extern double islamic_date_to_JD0 (struct DATE_INFO *date);
extern int islamic_days_in_month (int month_index);
extern int islamic_leap_year (int year);
extern char *islamic_month_name (int month_index);
extern struct DATE_INFO JD0_to_islamic_date (double jd);
extern int valid_date_islamic (struct DATE_INFO *date);

#endif
