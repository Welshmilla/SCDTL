/* mars_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing all definitions
   and data structures for applications involving the Martian calendar 
   system.

   Header files in this series are:
   
   1. "mars_1.h", definitions and data structures.
   2. "mars_2.h", basic function prototypes.   
*/

#ifndef __MARS_1_H
#define __MARS_1_H

/* for long_mod (), make_date () and DATE_INFO */

#include "scdtl_2.h"  

/* Definitions of Martian month names for corresponding month numbers */

#define MONTH_GAHAN 1
#define MONTH_TARA 2
#define MONTH_XODAR 3
#define MONTH_THUVIA 4
#define MONTH_SORAN 5
#define MONTH_DEJAH 6
#define MONTH_KANTOS 7
#define MONTH_OLVIA 8
#define MONTH_DJOR 9
#define MONTH_PHAIDOR 10
#define MONTH_SATOR 11
#define MONTH_LLANA 12

#endif
