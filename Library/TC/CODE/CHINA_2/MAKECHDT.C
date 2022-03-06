/* makechdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine builds a Chinese date from individual given units.
   
   INPUTS:
   1. dyn, type int, the standard dynasty index. Valid values are
      1 through 35.
   2. emp, type int, the standard emperor index. Valid values depend
      upon the value of the dynasty index.
   3. nh, type int, the standard 'nien hao' index. Valid values depend
      upon the value of the dynasty and emperor indices.
   4. y, type int, the standard year index. Valid values depend
      upon the value of the dynasty, emperor and 'nien hao' indices.
   5. m, type int, the standard month index. Valid values depend
      upon the value of the dynasty, emperor, 'nien hao' and year 
      indices. Virtually all years contain 12 or 13 months, so typical
      valid values are 1 through 13. Years exist for which the maximum
      month index is 11 or 15.
   6. d, type int, the standard day index. Valid values typically
      vary from 1 through 29 or 30.
   OUTPUTS:
   1. Returned by routine, a CHI_DATE_INFO structure containing the
      complete Chinese date.
   NOTES:
   1. The routine assumes the use of standard indices for dynasty,
      emperor, 'nien hao', year, month and day.
   2. The routine does not validate the inputs.
   3. This routine is a utility routine in the SCDTL Chinese calendar
      series.
   4. NOTE that Chinese dates, as defined in the SCDTL system, do NOT
      have the same structure as dates in the majority of calendars.   
*/

#include "china_1.h"

struct CHI_DATE_INFO make_chinese_date 
                     (int dyn, int emp, int nh, int y, int m, int d)
{
   struct CHI_DATE_INFO cdate;
   
   cdate.dynasty = dyn;
   cdate.emperor = emp;
   cdate.nien_hao = nh;
   cdate.year = y;
   cdate.month = m;
   cdate.day = d;
   
   return (cdate);  
}
