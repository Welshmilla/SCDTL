/* zoroas_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Zoroastrian calendar system.
   
   Header files in this series are:
   
   1. "zoroas_2.h", basic function prototypes.
   
*/

#ifndef __ZOROAS_2_H
#define __ZOROAS_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO JD0_to_zoroaster_date (double jd);        
extern int valid_date_zoroaster (struct DATE_INFO *date);         
extern double zoroaster_date_to_JD0 (struct DATE_INFO *date);     
extern int zoroaster_days_in_month (int month_index);             
extern char *zoroaster_day_name (int month_index, int day_index); 
extern char *zoroaster_month_name (int month_index);              

#endif
