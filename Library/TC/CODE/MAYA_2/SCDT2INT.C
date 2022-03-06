/* scdt2int.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the corresponding day_number, 1 to 260, 
   for a given SC_DATE structure in the Sacred Calendar of 260 days. 
   This is done by table lookup, using the variable 'sc_array', which 
   must be loaded by the 'load_sc_array' routine, prior to calls to 
   this routine.
   
   INPUTS:
   1. sc, a pointer to a SC_DATE structure containing the date for which 
      the day number is desired.
      
   2. sc_array, type int array, 13 rows by 20 columns, which has been
      loaded with day numbers by the 'load_sc_array' routine, prior to
      a call of this routine.
   
   OUTPUTS:
   1. returned by routine, type int, representing the day number which 
      corresponds to the SC_DATE given as input. 
   
   NOTES:
   1. The sc_array must be loaded by the 'load_sc_array' routine prior to
      calling this array.
      
   2. This method is table lookup. It is not elegant, but it is fast
      in operation, and simple to use and understand. There is no simple
      mathematical relationship for deriving day number from SC_DATE, so 
      this method saves calculation time in execution.    
*/

#include "maya_2.h"

int sc_date_to_int (struct SC_DATE *sc, int sc_array [] [20])
{
   return (sc_array [sc->day - 1] [sc->index - 1]);
}
