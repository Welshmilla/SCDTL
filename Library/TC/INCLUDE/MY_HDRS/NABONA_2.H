/* nabona_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Nabonassar Egyptian mobile
   calendar system.
   
   Header files in this series are:
   
   1. "nabona_2.h", basic function prototypes.
   
*/

#ifndef __NABONA_2_H
#define __NABONA_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_nabonassar_date (double jd);
extern double nabonassar_date_to_JD0 (struct DATE_INFO *date);
extern int nabonassar_days_in_month (int month_index);    
extern char *nabonassar_month_name (int month_index);     
extern int valid_date_nabonassar (struct DATE_INFO *date);

#endif
