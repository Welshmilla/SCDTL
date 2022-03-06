/* scdtl_5.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing function 
   prototypes for date comparison functions.
   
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

#ifndef __SCDTL_5_H
#define __SCDTL_5_H

#include "scdtl_1.h"

extern int date_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int date_greater (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int date_greater_or_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int date_less (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int date_less_or_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int date_not_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int day_and_month_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int day_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int month_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);
extern int year_equal (struct DATE_INFO *d1, struct DATE_INFO *d2);

extern int hours_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int minutes_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int seconds_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int time_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int time_greater (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int time_greater_or_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int time_less (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int time_less_or_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);
extern int time_not_equal (struct TIME_INFO *t1, struct TIME_INFO *t2);

#endif
