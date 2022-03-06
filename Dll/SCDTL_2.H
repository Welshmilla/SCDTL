/* scdtl_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing function 
   prototypes for basic date and time functions.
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

#ifndef __SCDTL_2_H
#define __SCDTL_2_H

#include "scdtl_1.h"

extern void WINAPI arabic_to_roman (int n, char *s);
extern double WINAPI date_and_time_to_JD (struct DATE_INFO *d, 
                                   struct TIME_INFO *t);
extern struct DATE_INFO WINAPI date_N_days_after_date 
                        (double n, struct DATE_INFO *d);
extern struct DATE_INFO WINAPI date_N_days_before_date 
                        (double n, struct DATE_INFO *d);
extern double WINAPI date_to_JD0 (struct DATE_INFO *d);
extern double WINAPI days_between_dates (struct DATE_INFO *d1, 
                                  struct DATE_INFO *d2);
extern int WINAPI days_in_month (int month_index);
extern int WINAPI days_in_month_for_year (int year, int month);
extern double WINAPI days_since_date (struct DATE_INFO *d);
extern double WINAPI days_until_date (struct DATE_INFO *d);
extern int WINAPI day_of_week_index (struct DATE_INFO *d);
extern int WINAPI day_of_week_index_JD0 (double jd);
extern char * WINAPI day_of_week_abbreviation (int day_index);
extern char * WINAPI day_of_week_name (int day_index);
extern void WINAPI format_date_alpha_DMY 
            (struct DATE_INFO *d, int bcad_ind, char *s);
extern void WINAPI format_date_alpha_MDY 
            (struct DATE_INFO *d, int bcad_ind, char *s);
extern void WINAPI format_date_alpha_YMD 
            (struct DATE_INFO *d, int bcad_ind, char *s);
extern void WINAPI format_date_military (struct DATE_INFO *d, char *s);
extern void WINAPI format_date_numeric_DMY (struct DATE_INFO *d, 
            int leading_zeroes, int complete_year, char sep, char *s);
extern void WINAPI format_date_numeric_MDY (struct DATE_INFO *d, 
            int leading_zeroes, int complete_year, char sep, char *s);
extern void WINAPI format_date_numeric_YMD (struct DATE_INFO *d, 
            int leading_zeroes, int complete_year, char sep, char *s);
extern void WINAPI format_time_12 (struct TIME_INFO *t, char sep, char *s);
extern void WINAPI format_time_24 (struct TIME_INFO *t, char sep, char *s);
extern struct TIME_INFO WINAPI fraction_to_time (double frac);
extern int WINAPI gregorian_leap_year (int year);
extern struct TIME_INFO WINAPI hours_decimal_to_time (double x);
extern int WINAPI is_day_of_week (struct DATE_INFO *date, int dow_index);
extern struct DATE_INFO WINAPI JD0_to_date (double jd);
extern struct DATE_INFO WINAPI JD0_to_gregorian (double jd);
extern struct DATE_INFO WINAPI JD0_to_julian (double jd);
extern double WINAPI JD_date_part (double jd);
extern double WINAPI JD_time_part (double jd);
extern int WINAPI julian_leap_year (int year);
extern long WINAPI long_mod (long n, long modulus);
extern struct DATE_INFO WINAPI make_date (int year, int month, int day);
extern struct TIME_INFO WINAPI make_time (int hours, int minutes, int seconds);
extern char * WINAPI month_name (int month_index);
extern char * WINAPI month_name_military (int month_index);
extern int WINAPI month_type (int year, int month);
extern struct TIME_INFO WINAPI time_12_to_24 (struct TIME_12 *t12);
extern struct TIME_12 WINAPI time_24_to_12 (struct TIME_INFO *time);
extern double WINAPI time_to_fraction (struct TIME_INFO *t);
extern double WINAPI time_to_hours_decimal (struct TIME_INFO *t);
extern int WINAPI valid_date_gregorian (struct DATE_INFO *d);
extern int WINAPI valid_date_julian (struct DATE_INFO *d);
extern int WINAPI valid_time_24 (struct TIME_INFO *t);
extern double WINAPI year_to_jan_0_JD0 (int year);
extern int WINAPI year_type (int year);

#endif

