/* makedate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Builds a DATE_INFO structure from integer inputs.

   INPUTS:
   1. year, type int , assumed to be a complete year (i.e., '1992', not '92').
   2. month, type int, 1 - 12
   3. day, type int, 1 - 31
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, representing the input 
      date.
   
   NOTES:
   1. This routine can be used for testing functions which use DATE_INFO 
      inputs, as well as as building dates after data entry and validation.
   
   2. This routine does not validate the inputs.      
*/

#include "scdtl_1.h"

struct DATE_INFO make_date (int year, int month, int day)
{
   struct DATE_INFO d;
   
   d.day = day;
   d.month = month;
   d.year = year;
   
   return (d);
}
