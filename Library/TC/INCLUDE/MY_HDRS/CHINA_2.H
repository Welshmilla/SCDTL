/* china_2.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the basic function 
   prototypes for applications involving the Chinese calendar system.
   
   The header files in this series are:
   
   1. "china_1.h", definitions and data structures.
   2. "china_2.h", prototypes for basic functions.
   
*/

#ifndef __CHINA_2_H
#define __CHINA_2_H

#include "china_1.h"

/* Prototypes for Stem and Branch functions */

extern char *branch_name_english (int branch_index);
extern char *branch_name_modern (int branch_index);
extern char *branch_name_wade (int branch_index);
extern int JD0_to_branch_index (double jd);
extern int JD0_to_stem_index (double jd);
extern char *stem_name_english (int stem_index);
extern char *stem_name_modern (int stem_index);
extern char *stem_name_wade (int stem_index);
extern int western_year_to_branch_index (int w_year);
extern int western_year_to_stem_index (int w_year);

/* Prototypes for functions defining standard indices */

extern int emperors_for_dynasty (int dyn_index);
extern int nien_hao_for_emperor (int d, int e);
extern int years_for_nien_hao (int d, int e, int n);

/* Prototypes for functions defining names 
   
   NOTE that the SCDTL system has been designed to facilitate the
   local definition of names. The user may alter the output of the
   'name' functions in various ways without affecting the definition 
   of the standard indices or the functioning of other routines. 
   Possible changes to these routines include:
   
   1. The use of 'pin yin', rather than Wade-Giles, romanization.
   2. The use of an extended character set for representation of Chinese
      characters.
   3. The use of routines oriented toward specific graphic representations
      of Chinese characters.
*/

extern char *name_of_dynasty (int dyn_index);
extern char *name_of_emperor (int dyn_index, int emp_index);
extern char *name_of_nien_hao (int d, int e, int n);

/* Prototypes for functions concerned with validation of time units */

extern int valid_dynasty (int d);
extern int valid_emperor (int d, int e);
extern int valid_nien_hao (int d, int e, int n);
extern int valid_year_chinese (int d, int e, int n, int y);
extern int valid_date_chinese (struct CHI_DATE_INFO *cd, char *cd_file_name);

/* Prototypes for functions concerned with counting of time units */

extern int chinese_months_in_year 
           (int d, int e, int n, int y, char *cd_file_name);
extern int chinese_days_in_month 
           (int d, int e, int n, int y, int m, char *cd_file_name);
extern int chinese_days_in_year 
           (int d, int e, int n, int y, char *cd_file_name);

/* Prototypes for functions concerned with date conversions */

extern double chinese_date_to_JD0 
              (struct CHI_DATE_INFO *cdate, char *cd_file_name);
extern struct CHI_DATE_INFO JD0_to_chinese_date 
              (double jd, char *cd_file_name);

/* Prototypes of utility functions */              
              
extern struct CHI_DATE_INFO make_chinese_date 
              (int dyn, int emp, int nh, int y, int m, int d);

#endif
