/* positiv2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Positivist calendar system.
   
   Header files in this series are:
   
   1. "positiv2.h", basic function prototypes.
   
*/

#ifndef __POSITIV2_H
#define __POSITIV2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern int positivist_DOW_index (struct DATE_INFO *date);
extern int positivist_leap_year (int year);
extern int valid_date_positivist (struct DATE_INFO *date);
extern int positivist_days_in_month (int month);
extern struct DATE_INFO JD0_to_positivist_date (double jd);
extern double positivist_date_to_JD0 (struct DATE_INFO *date);
extern char *positivist_month_name (int month);
extern char *positivist_day_name (struct DATE_INFO *date);

#endif
