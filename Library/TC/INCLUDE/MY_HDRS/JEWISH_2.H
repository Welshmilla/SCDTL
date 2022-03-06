/* jewish_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Header file for Jewish calendar system applications, containing
   basic function prototypes.
   
   Header files in this series are:
   
   1. "jewish_1.h", definitions and data structures.
   2. "jewish_2.h", basic function prototypes.
   2. 'Jewish_3.h", function prototypes for special dates.
   
*/

#ifndef __JEWISH_2_H
#define __JEWISH_2_H

#include "jewish_1.h"
#include "dateinfo.h"

struct LONG_LUNA add_long_lunas (struct LONG_LUNA *luna_1, 
                                 struct LONG_LUNA *luna_2);
extern struct LUNATION add_lunations (struct LUNATION *lu_1, 
                               struct LUNATION *lu_2);
extern struct DATE_INFO bar_mitzvah (struct DATE_INFO *bday);
extern double days_between_jewish_dates (struct DATE_INFO *d1, 
                                         struct DATE_INFO *d2);
extern double days_since_jewish_date (struct DATE_INFO *date);
extern double days_until_jewish_date (struct DATE_INFO *date);
extern struct DATE_INFO JD0_to_jewish_date (double jd);
extern struct DATE_INFO jewish_birthday 
                        (struct DATE_INFO *bday, int am);
extern int jewish_common_year (int am);
extern struct DATE_INFO jewish_date_N_days_after_date 
                        (double n, struct DATE_INFO *d);
extern struct DATE_INFO jewish_date_N_days_before_date 
                        (double n, struct DATE_INFO *d);
extern struct DATE_INFO jewish_date_today (void);
extern double jewish_date_to_JD0 (struct DATE_INFO *date);
extern int jewish_days_in_month (int am, int month_index);
extern char *jewish_day_number_to_dow_name (int day_index);
extern int jewish_leap_year (int am);
extern char *jewish_month_name (int am, int month_index);
extern int length_of_year (int am);
extern long long_luna_to_long_days (struct LONG_LUNA *lluna);
extern struct LUNATION make_lunation 
                (int weeks, int days, int hours, int halakim);
extern struct LONG_LUNA make_long_luna 
       (long months, long weeks, long days, long hours, long halakim);
extern struct LUNATION molad_tishri (int am);
extern struct LONG_LUNA molad_tishri_long (int am);
extern struct LONG_LUNA multiply_long_luna 
                 (int n_in, struct LONG_LUNA *luna_in);
extern struct LUNATION multiply_lunation 
                       (int n, struct LUNATION *luna_in);
extern struct LONG_LUNA normalize_long_luna 
       (double mi, double wi, double di, double hi, double ki);
extern struct LUNATION normalize_luna 
                (double wi, double di, double hi, double ki);
extern struct LUNATION postponement (int am, struct LUNATION *t_molad);
extern struct LONG_LUNA postponement_long 
                        (int am, struct LONG_LUNA *t_molad);
extern long rosh_hashanah (int am);
extern int valid_date_jewish (struct DATE_INFO *date);
extern struct DATE_INFO yahrzeit (struct DATE_INFO *o_day, int am);
extern void zero_weeks (struct LUNATION *luna);

#endif
