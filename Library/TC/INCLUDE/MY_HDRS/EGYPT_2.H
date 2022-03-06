/* egypt_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the ancient Egyptian calendar 
   system.
   
   The header files in this series are:
   
   1. "egypt_1.h", definitions and data structures.
   2. "egypt_2.h", basic function prototypes, ancient Egyptian.
*/

#ifndef __EGYPT_2_H
#define __EGYPT_2_H

#include "egypt_1.h"

/* Basic function prototypes */

extern double days_between_egyptian_dates 
              (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern double days_since_egyptian_date (struct DATE_INFO *date);
extern double days_until_egyptian_date (struct DATE_INFO *date);
extern struct DATE_INFO egyptian_date_N_days_after_date 
                        (double n, struct DATE_INFO *date);              
extern struct DATE_INFO egyptian_date_N_days_before_date 
                        (double n, struct DATE_INFO *date);
extern struct DATE_INFO egyptian_date_today (void);
extern double egyptian_date_to_JD0 (struct DATE_INFO *date);
extern int egyptian_days_in_month (int month_index);
extern char *egyptian_month_name_early (int month_index);
extern char *egyptian_month_name_greek (int month_index);
extern char *egyptian_month_name_late (int month_index);
extern struct DATE_INFO JD0_to_egyptian_date (double jd);
extern int valid_date_egyptian (struct DATE_INFO *date);

#endif
