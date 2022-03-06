/* maya_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Basic function definitions for Maya calendar applications.
   
   Header files in this series are:
   
   1. "maya_1.h", definitions and data structures.
   2. "maya_2.h", basic function prototypes.
   3. "maya_3.h", global data for main application programs only.
*/

#ifndef __MAYA_2_H
#define __MAYA_2_H

#include "scdtl_2.h"
#include "maya_1.h"

extern long cr_date_to_long (struct CR_DATE *cr);
extern struct MAYA_DATE date_to_maya_date_init 
                        (struct DATE_INFO *d, struct COMBO_DATE *init);
extern struct MAYA_DATE date_to_maya_date (struct DATE_INFO *d);
extern double days_between_maya_dates 
              (struct MAYA_DATE *md1, struct MAYA_DATE *md2);
extern double days_since_maya_date (struct MAYA_DATE *md);
extern double days_until_maya_date (struct MAYA_DATE *md);
extern void format_combo_date (struct COMBO_DATE *cd, char *s);
extern void format_cr_date (struct CR_DATE *cr, char *s);
extern void format_haab_date (struct HAAB_DATE *h, char *s);
extern void format_maya_date_full (struct MAYA_DATE *md, char *s);
extern void format_maya_date_regular (struct MAYA_DATE *md, char *s);
extern void format_sc_date (struct SC_DATE *sc, char *s);
extern int haab_date_to_int (struct HAAB_DATE *h);
extern struct HAAB_DATE int_to_haab_date (int d);
extern struct SC_DATE int_to_sc_date (int d);
extern struct MAYA_DATE JD0_to_maya_date (double jd);
extern struct CR_DATE long_to_cr_date (long sum);
extern void load_sc_array (int sc_array [] [20]);
extern struct MAYA_DATE maya_date_end (struct MAYA_DATE *md);
extern struct MAYA_DATE maya_date_N_days_after_date 
                        (double n, struct MAYA_DATE *md1);
extern struct MAYA_DATE maya_date_N_days_before_date 
                        (double n, struct MAYA_DATE *md1);
extern double maya_date_to_JD0 (struct MAYA_DATE *md);                        
extern struct COMBO_DATE make_combo_date 
                         (struct SC_DATE *sc, struct HAAB_DATE *ha);
extern struct CR_DATE make_cr_date 
                      (int cycle, int katun, int tun, int uinal, int kin);
extern struct HAAB_DATE make_haab_date (int d, int u);
extern struct MAYA_DATE make_maya_date 
                        (struct COMBO_DATE *beg, struct CR_DATE *cnt, 
                         struct COMBO_DATE *end);
extern struct SC_DATE make_sc_date (int d, int i);
extern struct DATE_INFO maya_date_to_date (struct MAYA_DATE *md);
extern struct MAYA_DATE maya_date_today (void);
extern int normalize_cr_sum (long sum);
extern int normalize_int (int index, int modulus);
extern void sc_day_name (int index, char *s);
extern int sc_date_to_int (struct SC_DATE *sc, int sc_array [] [20]);
extern void uinal_name (int index, char *s);
extern int valid_cr_date (struct CR_DATE *cr);

#endif
