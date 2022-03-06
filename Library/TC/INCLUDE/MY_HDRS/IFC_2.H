/* ifc_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the International Fixed Calendar 
   (IFC) system.
   
   Header files in this series are:
   
   1. "ifc_2.h", basic function prototypes.
   
*/

#ifndef __IFC_2_H
#define __IFC_2_H

#include "dateinfo.h"

/* Basic function prototypes */

extern int day_number_to_ifc_DOW_index (int year, int n);
extern struct DATE_INFO gregorian_proleptic_to_ifc_date 
                 (struct DATE_INFO *date);
extern struct DATE_INFO ifc_date_to_gregorian_proleptic 
                 (struct DATE_INFO *date);
extern int ifc_date_to_day_number (struct DATE_INFO *date);
extern double ifc_date_to_JD0 (struct DATE_INFO *date);
extern int ifc_days_in_month_conv (int year, int month);
extern int ifc_days_in_month_true (int month);
extern int ifc_leap_year (int year);
extern char *ifc_month_abbreviation (int month);
extern char *ifc_month_name (int month);
extern struct DATE_INFO JD0_to_ifc_date (double jd);
extern int valid_date_ifc (struct DATE_INFO *date);

#endif
