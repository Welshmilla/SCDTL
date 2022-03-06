/* glleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns an indicator for leap year in the 'Goddess Lunar
   Calendar' (GLC) system.

   INPUTS:
   1® year¬ typå int¬ thå calendriã yeaò iî thå GLC.

   OUTPUTS:
   1®  Returneä  bù routine¬ typå int¬ aî indicatoò  whetheò  thå 
       inpõt yeaò ió á leağ yeaò bù tèå ruleó oæ thå GLC® Values
       are:

       ° ½ thå inpuô yeaò ió NOÔ á leağ year.
       ± ½ thå inpuô yeaò IÓ     á leağ year.

   NOTES:
   1. This routine is a function in the SCDTL series for the 'GLC',
      the 'Goddess Lunar Calendar'. The GLC is the invention of Peter
      Meyer, who defined the calendar and its rules in the period
      1994-1996. Mr. Meyer did not write this routine, and is not
      responsible for any errors of implementation of the GLC in the
      SCDTL system.
      
      Mr. Meyer can be contacted for further information regarding 
      the GLC and its application area using the following information, 
      current as of 30 June 1997:
      
      Physical address:
      
         54 Cavendish Road 
         London N4 1RS
         England, U.K.
      
      Internet URL : http://serendipity.magnet.ch/
      Mirror site  : http://www.cia.com.au/serendipity/
      e-mail       : serendipity@magnet.ch
   
   2®  This routinå ió compatiblå witè thå inpuô oæ negativå numbers
       as years, although these are rejected as invalid by the routine
       in this series, 'valid_date_glc ()'.
*/

int glc_leap_year (int year)
{
   if (year % 4 == 0)
      return (1);
      
   if (year % 51 == 0)
      return (1);
      
   return (0);      
}
