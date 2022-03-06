/* valcrdat.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to validate a CR_DATE structure Calendar Round date. 
   Routine returns '0' if any portion of the date is invalid, and returns 
   'not-0' if the CR_DATE structure passes validation.
   
   INPUTS:
   1. cr, pointer to CR_DATE structure, containing the date to be validated.
   
   OUTPUTS:
   1. returned by routine, indicating validation status:
   
      0      = CR_DATE input is invalid.
      non-0  = CR_DATE input is valid.
   
   NOTES:
   1. The minimum valid CR_DATE is (0.0.0.0.0), and the maximum valid 
      CR_DATE is (19.19.19.17.19).
   
   2. The routine indicates only validity/invalidity. It does not indicate
      the number or kind or errors.
*/

#include "maya_1.h"

int valid_cr_date (struct CR_DATE *cr)
{
   if ( (cr->cycle < 0) || (cr->cycle > 19) )
      return (0);
      
   if ( (cr->katun < 0) || (cr->katun > 19) )
      return (0);   
      
   if ( (cr->tun < 0) || (cr->tun > 19) )
      return (0);   
      
   if ( (cr->uinal < 0) || (cr->uinal > 17) )
      return (0);   
      
   if ( (cr->kin < 0) || (cr->kin > 19) )
      return (0);   

   return (!0);
}
