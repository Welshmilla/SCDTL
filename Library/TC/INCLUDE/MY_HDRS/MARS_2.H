/* mars_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Martian calendar system.
   
   Header files in this series are:
   
   1. "mars_1.h", definitions and data structures.
   2. "mars_2.h", basic function prototypes.
   
*/

#ifndef __MARS_2_H
#define __MARS_2_H

#include "mars_1.h"

/* Basic function prototypes */

extern int day_of_week_index_MD0 (double md0);
extern double days_between_martian_dates 
              (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern struct DATE_INFO martian_date_N_days_after_date 
                        (double n, struct DATE_INFO *d);
extern struct DATE_INFO martian_date_N_days_before_date 
                        (double n, struct DATE_INFO *d);
extern double martian_date_to_MD0 (struct DATE_INFO *date);
extern int martian_days_in_month (int year, int month);
extern int martian_leap_year (int year);
extern char *martian_month_abbreviation (int month);
extern char *martian_month_name (int month);
extern int martian_decade_number (int year);
extern int martian_year_type (int year);
extern struct DATE_INFO MD0_to_martian_date (double md);
extern int valid_date_martian (struct DATE_INFO *date);     

#endif
