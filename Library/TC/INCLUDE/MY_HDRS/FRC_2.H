/* frc_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the French Revolutionary calendar 
   (FRC) system.
   
   The header files in this series are:
   
   1. "frc_2.h", basic function prototypes, FRC.
*/

#ifndef __FRC_2_H
#define __FRC_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern char *frc_decade_day_name (int day_index);
extern char *frc_epagomenal_day_name (int day_index);
extern char *frc_month_name (int month_index);
extern double days_between_frc_dates 
              (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern double days_since_frc_date (struct DATE_INFO *date);
extern double days_until_frc_date (struct DATE_INFO *date);
extern double frc_date_to_JD0 (struct DATE_INFO *date);
extern int frc_day_to_decade_day (int day);
extern int frc_day_to_decade_number (int day);
extern int frc_days_in_month (int month, int year);
extern int frc_decade_and_day_to_day (int decade, int day);
extern int frc_leap_year (int year);
extern int valid_date_frc (struct DATE_INFO *d);
extern struct DATE_INFO frc_date_N_days_after_date 
                        (double n, struct DATE_INFO *date);              
extern struct DATE_INFO frc_date_N_days_before_date 
                        (double n, struct DATE_INFO *date);
extern struct DATE_INFO frc_date_today (void);
extern struct DATE_INFO JD0_to_frc_date (double jd0);

#endif
