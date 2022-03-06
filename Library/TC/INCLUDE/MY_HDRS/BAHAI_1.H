/* bahai_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions
   and data structures for applications involving the Baha'i faith 
   calendar system.

   The header files in this series are:
   
   1. "bahai_1.h", definitions and data strutures.
   2. "bahai_2.h", basic function prototypes.
*/

#ifndef __BAHAI_1_H
#define __BAHAI_1_H

#include "dateinfo.h"

/* 
   The BADI_DATE structure exists to provide a means of expressing dates
   using the format of the predecessor calendar to the Baha'i calendar,
   called the Badi calendar. In this calendar, the year is not the
   largest unit. Years are grouped into 19-year cycles, forming a unit 
   called a 'Vahid', and the Vahid units are themselves grouped into
   19-Vahid cycles called 'Kull-i-Shay', each of which represents 361
   (19 * 19) years. The kull_i_shay, vahid and year may be thought of 
   as an alternate way of expressing the Baha'i year.
   
   The Badi calendar was produced by the Bab. Baha'Ullah modified the 
   Badi calendar, clarifying the position of the Ayyam-i-Ha, which had
   been left unstated. The Badi calendar also provides for a system of
   naming, rather than numbering, the years within a Vahid. The Badi 
   format and nomenclature system for dates were not expressly rejected, 
   but neither have they been encouraged, so while they should probably 
   be considered proper to the Badi calendar, they are also part of the 
   Baha'i calendar as well. 
   
   In the SCDTL system, the largest Gregorian date which may be expressed
   is 32767/12/31, so the largest Baha'i date which can be expressed is 
   the equivalent date, 30924/16/1. The largest Badi date which can be
   expressed is therefore the equivalent 86/13/11/16/1.
*/

struct BADI_DATE
{
   int kull_i_shay;
   int vahid;
   int year;
   int month;
   int day;
};

/* 
   Most of the information in this section is derived from correspondence
   with Ms. Lynne Yancy and Dr. Robert Stockman of the Research Office
   of the Baha'i National Center, 1233 Central Street, Evanston, IL.
   
   The Baha'i calendar may be reformed in the future, by action of the
   Universal House of Justice. The reform has been under consideration
   for some thirty years, as of 1995. Therefore, date equivalents and
   constants should be defined in this header file, rather than spread
   throughout system functions in hard coded fashion. 
   
   Where it already occurs, the 'L' suffix should be preserved in any 
   changes, since the usage of such constants is as 'type long'.
   
   The SCDTL system is issued with the value of the epoch set to 
   Julian Day number 2394647, which is 21 March 1844 A.D. in the 
   Gregorian calendar.
*/

#define BAHAI_EPOCH 2394647L
   
#endif
