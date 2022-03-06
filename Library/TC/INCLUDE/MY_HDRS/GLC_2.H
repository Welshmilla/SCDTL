/* glc_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Goddess Lunar Calendar 
   system, invented by Peter Meyer.
   
   Header files in this series are:
   
   1. "glc_2.h", basic function prototypes.
   
*/

#ifndef __GLC_2_H
#define __GLC_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern int glc_leap_year (int year);
extern int glc_days_in_month (int month);
extern int glc_days_in_month_for_year (int year, int month);
extern int valid_date_glc (struct DATE_INFO *date);
extern char *glc_month_name (int month);
extern char *glc_month_abbreviation (int month);
extern struct DATE_INFO JD0_to_glc_date (double jd);
extern double glc_date_to_JD0 (struct DATE_INFO *date);

#endif
