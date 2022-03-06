/* scdtl_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing definitions
   and data structures.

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

#ifndef __SCDTL_1_H
#define __SCDTL_1_H

/* Definitions used with 'format' functions */

#define ZERO_ON 1
#define ZERO_OFF 0

#define YEAR_ALL 1
#define YEAR_2 0

#define BCAD_ON 1
#define BCAD_OFF 0

/* Definitions used with day-of-the-week applications. */

#define DOW_SUNDAY 0
#define DOW_MONDAY 1
#define DOW_TUESDAY 2
#define DOW_WEDNESDAY 3
#define DOW_THURSDAY 4
#define DOW_FRIDAY 5
#define DOW_SATURDAY 6

/* Definitions used with calendar applications. */

#define MONTH_JANUARY 1
#define MONTH_FEBRUARY 2
#define MONTH_MARCH 3
#define MONTH_APRIL 4
#define MONTH_MAY 5
#define MONTH_JUNE 6
#define MONTH_JULY 7
#define MONTH_AUGUST 8
#define MONTH_SEPTEMBER 9
#define MONTH_OCTOBER 10
#define MONTH_NOVEMBER 11
#define MONTH_DECEMBER 12

/* Utility header files generally used with date and time applications */

#include "dateinfo.h"
#include "timeinfo.h"
#include "time_12.h"

#endif
