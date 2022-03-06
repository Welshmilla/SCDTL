/* coptic_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Egyptian Coptic calendar 
   system.
   
   The header files in this series are:
   
   1. "coptic_1.h", definitions and data structures.
   2. "coptic_2.h", basic function prototypes, Egyptian Coptic.
*/

#ifndef __COPTIC_2_H
#define __COPTIC_2_H

#include "coptic_1.h"

/* Basic function prototypes */

extern struct DATE_INFO coptic_date_N_days_after_date 
                        (double n, struct DATE_INFO *date);              
extern struct DATE_INFO coptic_date_N_days_before_date 
                        (double n, struct DATE_INFO *date);
extern struct DATE_INFO coptic_date_today (void);
extern double coptic_date_to_JD0 (struct DATE_INFO *date);
extern int coptic_days_in_month (int month_index, int year);
extern int coptic_leap_year (int year);
extern char *coptic_month_name (int month_index);
extern double days_between_coptic_dates 
              (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern double days_since_coptic_date (struct DATE_INFO *date);
extern double days_until_coptic_date (struct DATE_INFO *date);
extern struct DATE_INFO JD0_to_coptic_date (double jd);
extern int valid_date_coptic (struct DATE_INFO *date);

#endif
