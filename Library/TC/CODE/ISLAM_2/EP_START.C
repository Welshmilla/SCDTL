/* ep_start.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine is in the Islamic calendar system to distinguish 
   between the use of civil and astronomical epoch, as a starting point
   for the Islamic calendar.
   
   See the header file "islam_1.h" for details.
   
   INPUTS:
   1. epoch_indicator, type int, indicator which distinguishes the
      kind of epoch used. Values are:
      
      0     = use astronomical epoch.
      non-0 = use civil        epoch.
      
      The header file "islam_1.h" defines values for this input as:
      
      ISLAM_ASTRO = 0
      ISLAM_CIVIL = 1
      EPOCH_DEFAULT = 1
      
      That is, the civil epoch is the default defined for the system as 
      it is issued, but may be altered by changing the value in the header 
      file.
      
   OUPUTS:
   1. returned by routine, type long, the Julian Day number corresponding
      to the date which is selected by the epoch indicator. Julian Day
      number 1948439 corresponds to A.D. 622 July 15, while Julian Day
      number 1948440 corresponds to A.D. 622 July 16. One of the two dates
      must be selected as the starting epoch for calculations involving
      conversions to Julian Day numbers, and hence, to other calendrical
      systems.
      
   NOTES:
   1. Any non-zero value for 'epoch_indicator' will result in the selection
      of the civil epoch.

   2. This routine is used as a utility by several other routines in the
      Islamic calendar system application group.
*/

long epoch_start (int epoch_indicator)
{
   if (epoch_indicator)
      return (1948440L);
   else
      return (1948439L);   
}
