/* maya_3.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Header file containing global variables for Maya calendar applications.
   This file should be included only in a main application program, or
   other block where global data resides.
   
   Header files in this series are:
   
   1. "maya_1.h", definitions and data structures.
   2. "maya_2.h", basic function prototypes.
   3. "maya_3.h", global data for main application programs only.
*/

#ifndef __MAYA_3_H
#define __MAYA_3_H

/* Declaration of array used to hold day numbers for SC_DATE's. 
   This array is loaded by the 'load_sc_array' routine, and is used by 
   the 'sc_date_to_int' routine to convert Sacred Calendar dates to 
   integer numbers, from 1 to 260.
*/

   int sc_array [13] [20];

#endif
