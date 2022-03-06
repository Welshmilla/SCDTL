/* scdtl_7.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions,
   data structures and function prototypes for functions dealing 
   specifically with date/time stamping and compression applications.
   
   Header files in the basic SCDTL series are:
   
   1. "scdtl_1.h", definitions and data structures.
   2. "scdtl_2.h", basic date and time function prototypes.
   3. "scdtl_3.h", prototypes for functions related specifically to DOS.
   4. "scdtl_4.h", prototypes of functions related to days of observance.
   5. "scdtl_5.h", prototypes of functions for date and time comparisons.
   6. "scdtl_6.h", prototypes of functions for proleptic calendar
                   applications.
   7. "scdtl_7.h", definitions, data structures and function prototypes
                   for date/time stamping and compression applications.
*/

#ifndef __SCDTL_7_H
#define __SCDTL_7_H

#include <windows.h>

#include "dateinfo.h"
#include "timeinfo.h"

/* Definitions */

/*
   The PACK_DATE_YEAR is the year which begins the local epoch for the
   application system, with respect to packed dates. The year of a packed
   date is preserved as an offset 'n', from the year PACK_DATE_YEAR, where
   0 <= n <= 127. 
   
   The value of PACK_DATE_YEAR should be less than or equal to the value
   of the smallest year used in the application of use. The value of the
   largest year used in the application should not exceed the value of
   PACK_DATE_YEAR + 127.
   
   The date packing scheme implicitly assumes the use of the Western 
   (Julian / Gregorian) calendar system.
   
   The SCDTL system is issued with PACK_DATE_YEAR set to a default value
   of '1990'. The user can change this value.
*/

#define PACK_DATE_YEAR 1990

/* Function prototypes */

extern int WINAPI date_to_day_number (struct DATE_INFO *date);
extern int WINAPI date_to_int (struct DATE_INFO *date);
extern long WINAPI date_to_long (struct DATE_INFO *date);
extern struct DATE_INFO WINAPI day_number_to_date (int year, int day);
extern struct DATE_INFO WINAPI int_to_date (int pack);
extern struct TIME_INFO WINAPI int_to_time (int pack);
extern struct DATE_INFO WINAPI long_to_date (long stamp);
extern struct TIME_INFO WINAPI long_to_time (long stamp);
extern int WINAPI time_to_int (struct TIME_INFO *time);
extern long WINAPI time_to_long (struct TIME_INFO *time);

#endif

