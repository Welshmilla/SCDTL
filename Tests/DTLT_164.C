/* dtlt_164.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Test of time zone functions.
   
*/

#include <stdio.h>

void print_util_1 (int h, int m, int n);
void print_util_2 (int h, int m, int n);
void print_util_3 (int h, int m, int n);
int HM_to_tz_index (int hours, int minutes, int neg_ind);
char *tz_abbr_standard (int tz_index);
char *tz_name_standard (int tz_index);
char *tz_abbr_advanced (int tz_index);
char *tz_name_advanced (int tz_index);

void main (void)
{
   int h, m, n;
   
   printf ("\nTest 1. Hours and minutes to time zone index.\n");
   printf ("                  Neg    Calculated\n");
   printf ("Hours   Minutes   Ind       Index  \n");
   printf ("-----   -------   ---   -----------\n");
   
   n = 0;
   
   for (h = 0; h < 16; h++)
       {
       for (m = 0; m < 60; m += 15)
           print_util_1 (h, m, n);
       }

   printf ("\n");
          
   n = -1;
   
   for (h = 0; h < 16; h++)
       {
       for (m = 0; m < 60; m += 15)
           print_util_1 (h, m, n);
       }    

   printf ("\nTest 2. Invalid hours and minutes.\n");
   printf ("                  Neg    Calculated\n");
   printf ("Hours   Minutes   Ind       Index  \n");
   printf ("-----   -------   ---   -----------\n");
   
   print_util_1 (16, 0, 0);    /* h > 15 */
   print_util_1 (0, 60, 0);    /* m != 0, 15, 30 or 45; m > 0  */
   print_util_1 (-1, 0, 0);    /* h < 0  */
   print_util_1 (0, -1, 0);    /* m < 0  */

   printf ("\nTest 3. Time zone names and abbreviations - standard.\n");
   printf ("                  Neg   Zone    Zone          Zone\n");
   printf ("Hours   Minutes   Ind   Index   Abbr          Name\n");
   printf ("-----   -------   ---   -----   ----   ");
   printf ("-----------------------------------\n");

   for (h = 0; h < 16; h++)
       {
       for (m = 0; m < 60; m+=15)
           print_util_2 (h, m, 0);
       }
       
   printf ("\n");
   
   for (h = 0; h < 16; h++)
       {
       for (m = 0; m < 60; m+=15)
           print_util_2 (h, m, -1);
       }
       
   printf ("\nTest 4. Time zone names and abbreviations - advanced.\n");
   printf ("                  Neg   Zone    Zone          Zone\n");
   printf ("Hours   Minutes   Ind   Index   Abbr          Name\n");
   printf ("-----   -------   ---   -----   ----   ");
   printf ("-----------------------------------\n");

   for (h = 0; h < 16; h++)
       {
       for (m = 0; m < 60; m+=15)
           print_util_3 (h, m, 0);
       }
       
   printf ("\n");
   
   for (h = 0; h < 16; h++)
       {
       for (m = 0; m < 60; m+=15)
           print_util_3 (h, m, -1);
       }    

   printf ("\nEnd of time zone function tests.\n");
   
   return;   
}

void print_util_1 (int h, int m, int n)
{
   int index;
   
   index = HM_to_tz_index (h, m, n);
   printf ("%5d   %7d   %3d   %10d\n", h, m, n, index);
   
   return;
}

void print_util_2 (int h, int m, int n)
{
   int index;
   
   index = HM_to_tz_index (h, m, n);
   printf ("%5d   %7d   %3d   %5d   %4s   %35s\n", 
           h, m, n, index, tz_abbr_standard (index), 
           tz_name_standard (index));
   
   return;
}

void print_util_3 (int h, int m, int n)
{
   int index;
   
   index = HM_to_tz_index (h, m, n);
   printf ("%5d   %7d   %3d   %5d   %4s   %35s\n", 
           h, m, n, index, tz_abbr_advanced (index), 
           tz_name_advanced (index));
   
   return;
}

/* hm2tzndx.c

   Routine returns an index for time zone, given the hours and minutes
   of displacement from GMT. This is a utility routine, intended to
   return an index for the purpose of table look-up of time zone
   names and abbreviations.
   
   INPUTS:
   1. hours, type int, the number of hours of displacement from GMT.
      Valid values are the integers 0 through 15.
   2. minutes, type int, the number of minutes of displacement from GMT.
      Valid values are the integers in the set {0, 15, 30, 45}.
   3. neg_ind, type int, indicator of sign of displacement. Valid values
      are:
      0 = positive displacement, indicating longitude EAST of Greenwich.
      non-zero = negative displacement, indicating longitude WEST.
         
   OUTPUTS:
   1. Returned by routine, type int, an index value from 0 to 126, which
      identifies the time zone corresponding to the hour and minute
      displacement.
   
   NOTES:
   1. The routine performs the following validations:
      1.1. hours in range 0 to 15.
      1.2. minutes in set {0, 15,30, 45}.
      
   2. Routine returns a value of -1 under the conditions:
      2.1. invalid hours
      2.2. invalid minutes
    
   3. Time zones do not necessarily correspond to hour-minute 
      displacements from GMT. Logically, no zone should have a 
      displacement greater than 12 hours, but some are assigned
      with values greater than that. This routine accepts inputs
      in increments of 15 minutes, from 0h 0m to 15h 45m in both
      directions. The correspondence of hour-minute displacement
      from GMT to zone index is as follows:
      
      -      ...    -  -  -  -     +  +  +  +   ... +     Sign
      15     ...    01 00 00 00 00 00 00 00 01  ... 15    Hours
      45     ...    00 45 30 15 00 15 30 45 00  ... 45    Minutes
       
      126    ...    67 66 65 64  0  1  2  3  4  ... 63    Index
      
   4. The SCDTL system uses 127 time zone slots, assigned in 15-minute 
      slices. This system is used for several reasons:
      
      4.1. Some time zones already exist which are displaced from
      GMT by 30 or 45 minutes, so the 15-minute unit is the largest
      possible unit which conforms to actual current usage, and is
      the smallest displacement unit used to date. The SCDTL system
      is designed to recognize current usage, and also firewall the
      proliferation of time zones, by establishing a standard at the
      15-minute unit. Displacements smaller than 15 minutes become
      increasingly indistinguishable from the 'local time' which
      the time zone system was designed to replace.
      
      4.2. Some time zones around the International Date Line 
      are quite non-standard, and represent displacements greater than
      12 hours in absolute value. These displacements do not 'wrap around'
      into opposite-sign displacements, but actually require separate
      time zone designations. E.g., the 'Tonga' time zone is defined as
      +13h 0m displacement from GMT, and this zone cannot be wrapped
      around into an equivalent negative displacement, since the date
      is affected. Thus, the SCDTL system allows representation of zones
      displaced from GMT by up to 15h 45m, in both directions. This 
      system creates some zones which are not currently used, and may never
      be used, but does allow current practice to be represented and 
      slightly extended. The largest existing displacment known at the time
      of writing is +14h 0m, used for Zone XII Advanced Time, in the 
      former Soviet Union. 
      
      4.3. The historical trend is toward a larger number of time zones,
      as individual nations adopt 'local' zones. The SCDTL system is 
      designed to anticipate future growth.
      
   5. Information regarding the displacements for time zones is derived
      from 'International Time Tables', Gary L. Fitzpatrick, The Scarecrow
      Press, Metuchen, NJ, 1990, ISBN 0-8108-2341-1.
*/

int HM_to_tz_index (int hours, int minutes, int neg_ind)
{
   if ((minutes !=  0) && (minutes != 15) && 
       (minutes != 30) && (minutes != 45))
      return (-1);
   
   if ((hours < 0) || (hours > 15))
      return (-1);

/* Forces zero return for 0h 0m, regardless of neg_ind value. */

   if ((hours == 0) && (minutes == 0))
      return (0);
      
   if (neg_ind)
      return ((4 * hours) + (minutes / 15) + 63);
   else
      return ((4 * hours) + (minutes / 15));   
}

/* tzabbrs.c

   Routine returns a three-character abbreviation for standard time zone, 
   given a time zone index. 
   
   INPUTS:
   1. tz_index, type int, an index value from 0 to 126, which identifies
      the time zone from among 127 zones established as 15-minute
      interval zones in the SCDTL system. Valid input values are the
      integers 0 through 126.
         
   OUTPUTS:
   1. Returned by routine, type string, a three-character string 
      containing the abbreviation of the designated standard time zone.
   
   NOTES:
   1. The routine returns NULL in the event that the tz_index input
      is outside the range of 0 through 126. No other validation is
      performed, and no warning is issued in this case.
      
   2. If the output of this routine is received by an output buffer,
      the length of the storage area should be large enough to accomodate
      a three-character string and its termintaing null, for a total of
      4 characters.
    
   3. The time zone index represents one of the 127 zones used by the
      SCDTL system. Use the routine 'HM_to_tz_index ()' in this series
      to calculate the index for a given displacement from GMT in hours
      and minutes.
      
      The correspondence of hour-minute displacement from GMT to zone 
      index is as follows:
      
      -      ...    -  -  -  -     +  +  +  +   ... +     Sign
      15     ...    01 00 00 00 00 00 00 00 01  ... 15    Hours
      45     ...    00 45 30 15 00 15 30 45 00  ... 45    Minutes
       
      126    ...    67 66 65 64  0  1  2  3  4  ... 63    Index

   4. The SCDTL system uses those existing abbreviations which are
      'standard', in the sense that they are in wide use in certain 
      countries, if they exist. Most of the abbreviations used in this 
      routine are standard only within the SCDTL system. These abbreviations
      may or may not be used or accepted in a given nation.
      
   5. Time zones with the entry of "UNK" are those which are not 
      currently  assigned within the SCDTL system. 
      
   6. The table method has been used to permit individual users to easily
      alter the time zone abbreviations in order to conform to local usage
      whenever a routine is required for that purpose. The SCDTL system
      cannot guarantee compatibility with such routines, so the recommended
      approach is to use this routine as a template for creating a local
      version.
      
   7. This routine supplies abbreviations for 'standard' time only. For
      'advanced' time (alias 'daylight savings time' or 'summer time'),
      use the 'tz_abbr_advanced ()' routine in this series.
*/

char *tz_abbr_standard (int tz_index)
{
   char *tab1 [127] = 
   {"GMT", "UNK", "UNK", "UNK", "CET", "UNK", "UNK", "UNK",
    "ACT", "UNK", "UNK", "UNK", "AET", "UNK", "IRT", "UNK",
    "OST", "UNK", "AFT", "UNK", "PKT", "UNK", "IST", "NST",
    "WST", "UNK", "MMT", "UNK", "TST", "UNK", "UNK", "UNK",
    "CHT", "UNK", "UNK", "UNK", "JST", "UNK", "CAT", "UNK",
    "EAT", "UNK", "LHT", "UNK", "MFT", "UNK", "NIT", "UNK",
    "NZT", "UNK", "UNK", "CTT", "TGT", "UNK", "UNK", "UNK",
    "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK",
    "UNK", "UNK", "UNK", "AZT", "UNK", "UNK", "UNK", "MAT",
    "UNK", "UNK", "UNK", "BCT", "UNK", "UNK", "UNK", "AST",
    "UNK", "UNK", "UNK", "EST", "UNK", "UNK", "UNK", "CST",
    "UNK", "UNK", "UNK", "MST", "UNK", "UNK", "UNK", "PST",
    "UNK", "PIT", "UNK", "AKT", "UNK", "MQT", "UNK", "HST",
    "UNK", "UNK", "UNK", "SST", "UNK", "UNK", "UNK", "UNK",
    "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK",
    "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK"};
      
   if ((tz_index < 0) || (tz_index > 126))
      return (NULL);
   else
      return (tab1 [tz_index]);
}

/* tznames.c

   Routine returns the name for a standard time zone, given a time 
   zone index. 
   
   INPUTS:
   1. tz_index, type int, an index value from 0 to 126, which identifies
      the time zone from among 127 zones established as 15-minute
      interval zones in the SCDTL system. Valid input values are the
      integers 0 through 126.
         
   OUTPUTS:
   1. Returned by routine, type string, a variable-length string 
      containing the name of the designated standard time zone.
   
   NOTES:
   1. The routine returns NULL in the event that the tz_index input
      is outside the range of 0 through 126. No other validation is
      performed, and no warning is issued in this case.
      
   2. If the output of this routine is received by an output buffer,
      the length of the storage area should be large enough to accomodate
      the largest string returned, which is 35 characters, and its
      its terminating null, for a total of 36 characters.
    
   3. The time zone index represents one of the 127 zones used by the
      SCDTL system. Use the routine 'HM_to_tz_index ()' in this series
      to calculate the index for a given displacement from GMT in hours
      and minutes.
      
      The correspondence of hour-minute displacement from GMT to zone 
      index is as follows:
      
      -      ...    -  -  -  -     +  +  +  +   ... +     Sign
      15     ...    01 00 00 00 00 00 00 00 01  ... 15    Hours
      45     ...    00 45 30 15 00 15 30 45 00  ... 45    Minutes
       
      126    ...    67 66 65 64  0  1  2  3  4  ... 63    Index

   4. The SCDTL system uses those existing names which are 'standard', 
      in the sense that they are in wide use in certain countries, if 
      they exist. Most of the names used in this routine are standard 
      only within the SCDTL system. These names may or may not be used 
      or accepted in a given nation.
      
   5. Time zones with the entry of "UNK" are those which are not 
      currently  assigned within the SCDTL system. 
      
   6. The table method has been used to permit individual users to easily
      alter the time zone names in order to conform to local usage
      whenever a routine is required for that purpose. The SCDTL system
      cannot guarantee compatibility with such routines, so the recommended
      approach is to use this routine as a template for creating a local
      version.
      
   7. This routine supplies names for 'standard' time only. For
      'advanced' time (alias 'daylight savings time' or 'summer time'),
      use the 'tz_name_advanced ()' routine in this series.
*/

char *tz_name_standard (int tz_index)
{
   char *tab1 [127] = 
   {"Greenwich Meridian Time", "UNK", "UNK", "UNK", 
    "Central European Time", "UNK", "UNK", "UNK",
    "African Central Time", "UNK", "UNK", "UNK", 
    "African Eastern Time", "UNK", 
    "Iranian Standard Time", "UNK",
    "Omani Standard Time", "UNK", 
    "Afghani Standard Time", "UNK", 
    "Pakistani Standard Time", "UNK", 
    "Indian Standard Time", "Nepalese Standard Time", 
    "Western Siberian Standard Time", "UNK", 
    "Myanmar Standard Time", "UNK", 
    "Thai Standard Time", "UNK", "UNK", "UNK", 
    "China Sea Standard Time", "UNK", "UNK", "UNK", 
    "Japanese Standard Time", "UNK", 
    "Central Australian Standard Time", "UNK",
    "Eastern Australian Standard Time", "UNK", 
    "Lord Howe Island Standard Time", "UNK", 
    "Micronesian Federated Standard Time", "UNK", 
    "Norfolk Island Standard Time", "UNK",
    "New Zealand Standard Time", "UNK", "UNK", 
    "Chatham Island Standard Time", 
    "Tonga Standard Time", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    
    "UNK", "UNK", "UNK", 
    "Azores Standard Time", "UNK", "UNK", "UNK", 
    "Mid Atlantic Standard Time", "UNK", "UNK", "UNK", 
    "Brazilian Coastal Standard Time", "UNK", "UNK", "UNK", 
    "Atlantic Standard Time", "UNK", "UNK", "UNK", 
    "Eastern Standard Time", "UNK", "UNK", "UNK", 
    "Central Standard Time", "UNK", "UNK", "UNK", 
    "Mountain Standard Time", "UNK", "UNK", "UNK", 
    "Pacific Standard Time", "UNK", 
    "Pitcairn Island Standard Time", "UNK", 
    "Alaskan Standard Time", "UNK", 
    "Marquesas Island Standard Time", "UNK", 
    "Hawaiian Standard Time", "UNK", "UNK", "UNK", 
    "Samoan Standard Time", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK"};
      
   if ((tz_index < 0) || (tz_index > 126))
      return (NULL);
   else
      return (tab1 [tz_index]);
}

/* tzabbra.c

   Routine returns a three-character abbreviation for advanced time zone, 
   given a time zone index. 
   
   INPUTS:
   1. tz_index, type int, an index value from 0 to 126, which identifies
      the time zone from among 127 zones established as 15-minute
      interval zones in the SCDTL system. Valid input values are the
      integers 0 through 126.
         
   OUTPUTS:
   1. Returned by routine, type string, a three-character string 
      containing the abbreviation of the designated advanced time zone.
   
   NOTES:
   1. The routine returns NULL in the event that the tz_index input
      is outside the range of 0 through 126. No other validation is
      performed, and no warning is issued in this case.
      
   2. If the output of this routine is received by an output buffer,
      the length of the storage area should be large enough to accomodate
      a three-character string and its termintaing null, for a total of
      4 characters.
    
   3. The time zone index represents one of the 127 zones used by the
      SCDTL system. Use the routine 'HM_to_tz_index ()' in this series
      to calculate the index for a given displacement from GMT in hours
      and minutes.
      
      The correspondence of hour-minute displacement from GMT to zone 
      index is as follows:
      
      -      ...    -  -  -  -     +  +  +  +   ... +     Sign
      15     ...    01 00 00 00 00 00 00 00 01  ... 15    Hours
      45     ...    00 45 30 15 00 15 30 45 00  ... 45    Minutes
       
      126    ...    67 66 65 64  0  1  2  3  4  ... 63    Index

   4. The SCDTL system uses those existing abbreviations which are
      'standard', in the sense that they are in wide use in certain 
      countries, if they exist. Most of the abbreviations used in this 
      routine are standard only within the SCDTL system. These abbreviations
      may or may not be used or accepted in a given nation.
      
   5. Time zones with the entry of "UNK" are those which are not 
      currently  assigned within the SCDTL system. 
      
   6. The table method has been used to permit individual users to easily
      alter the time zone abbreviations in order to conform to local usage
      whenever a routine is required for that purpose. The SCDTL system
      cannot guarantee compatibility with such routines, so the recommended
      approach is to use this routine as a template for creating a local
      version.
      
   7. This routine supplies abbreviations for 'advanced' time only. For
      'standard' time, use the 'tz_abbr_standard ()' routine in this 
      series.
*/

char *tz_abbr_advanced (int tz_index)
{
   char *tab1 [127] = 
   {"AZA", "UNK", "UNK", "UNK", "GMA", "UNK", "UNK", "UNK", 
    "CEA", "UNK", "UNK", "UNK", "ACA", "UNK", "UNK", "UNK", 
    "IQA", "UNK", "UNK", "UNK", "GGA", "UNK", "UNK", "UNK", 
    "TMA", "UNK", "UNK", "UNK", "TJA", "UNK", "UNK", "UNK", 
    "WMA", "UNK", "UNK", "UNK", "CHA", "UNK", "UNK", "UNK", 
    "EMA", "UNK", "CAA", "UNK", "EAA", "UNK", "LHA", "UNK", 
    "VAA", "UNK", "UNK", "UNK", "NZA", "UNK", "UNK", "CIA", 
    "ADA", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "SGA", "UNK", "NFA", "UNK", "BCA", 
    "UNK", "UNK", "UNK", "ADT", "UNK", "UNK", "UNK", "EDT", 
    "UNK", "UNK", "UNK", "CDT", "UNK", "UNK", "UNK", "MDT", 
    "UNK", "UNK", "UNK", "PDT", "UNK", "UNK", "UNK", "ALA", 
    "UNK", "UNK", "UNK", "HDT", "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", "UNK", "UNK", "UNK"};

      
   if ((tz_index < 0) || (tz_index > 126))
      return (NULL);
   else
      return (tab1 [tz_index]);
}

/* tznamea.c

   Routine returns the name for an advanced time zone, given a time 
   zone index. 
   
   INPUTS:
   1. tz_index, type int, an index value from 0 to 126, which identifies
      the time zone from among 127 zones established as 15-minute
      interval zones in the SCDTL system. Valid input values are the
      integers 0 through 126.
         
   OUTPUTS:
   1. Returned by routine, type string, a variable-length string 
      containing the name of the designated advanced time zone.
   
   NOTES:
   1. The routine returns NULL in the event that the tz_index input
      is outside the range of 0 through 126. No other validation is
      performed, and no warning is issued in this case.
      
   2. If the output of this routine is received by an output buffer,
      the length of the storage area should be large enough to accomodate
      the largest string returned, which is 35 characters, and its
      its terminating null, for a total of 36 characters.
    
   3. The time zone index represents one of the 127 zones used by the
      SCDTL system. Use the routine 'HM_to_tz_index ()' in this series
      to calculate the index for a given displacement from GMT in hours
      and minutes.
      
      The correspondence of hour-minute displacement from GMT to zone 
      index is as follows:
      
      -      ...    -  -  -  -     +  +  +  +   ... +     Sign
      15     ...    01 00 00 00 00 00 00 00 01  ... 15    Hours
      45     ...    00 45 30 15 00 15 30 45 00  ... 45    Minutes
       
      126    ...    67 66 65 64  0  1  2  3  4  ... 63    Index

   4. The SCDTL system uses those existing names which are 'standard', 
      in the sense that they are in wide use in certain countries, if 
      they exist. Most of the names used in this routine are standard 
      only within the SCDTL system. These names may or may not be used 
      or accepted in a given nation.
      
   5. Time zones with the entry of "UNK" are those which are not 
      currently  assigned within the SCDTL system. 
      
   6. The table method has been used to permit individual users to easily
      alter the time zone names in order to conform to local usage
      whenever a routine is required for that purpose. The SCDTL system
      cannot guarantee compatibility with such routines, so the recommended
      approach is to use this routine as a template for creating a local
      version.
      
   7. This routine supplies names for 'advanced' time only. For
      'standard' time, use the 'tz_name_standard ()' routine in 
      this series.
*/

char *tz_name_advanced (int tz_index)
{
   char *tab1 [127] = 
   {"Azores Advanced Time", "UNK", "UNK", "UNK",
    "Greenwich Meridian Advanced Time", "UNK", "UNK", "UNK", 
    "Central European Advanced Time", "UNK", "UNK", "UNK",
    "African Central Advanced Time", "UNK", "UNK", "UNK", 
    "Iraqi Advanced Time", "UNK", "UNK", "UNK",
    "Georgian Advanced Time", "UNK", "UNK", "UNK", 
    "Turkmeni Advanced Time", "UNK", "UNK", "UNK", 
    "Tajikistani Advanced Time", "UNK", "UNK", "UNK", 
    "Western Mongolian Advanced Time", "UNK", "UNK", "UNK", 
    "Chinese Advanced Time", "UNK", "UNK", "UNK", 
    "Eastern Mongolian Advanced Time", "UNK", 
    "Central Australian Advanced Time", "UNK",
    "Eastern Australian Advanced Time", "UNK", 
    "Lord Howe Island Advanced Time", "UNK", 
    "Vanuatu Advanced Time", "UNK", "UNK", "UNK",
    "New Zealand Advanced Time", "UNK", "UNK", 
    "Chatham Island Advanced Time", 
    "Anadyr Advanced Time", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    
    "UNK", "UNK", "UNK", 
    "South Georgia Island Advanced Time", "UNK", 
    "Newfoundland Advanced Time", "UNK", 
    "Brazilian Coastal Advanced Time", "UNK", "UNK", "UNK", 
    "Atlantic Dalight Savings Time", "UNK", "UNK", "UNK", 
    "Eastern Daylight Savings Time", "UNK", "UNK", "UNK", 
    "Central Daylight Savings Time", "UNK", "UNK", "UNK", 
    "Mountain Daylight Savings Time", "UNK", "UNK", "UNK", 
    "Pacific Daylight Savings Time", "UNK", "UNK", "UNK", 
    "Alaskan Daylight Savings Time", "UNK", "UNK", "UNK", 
    "Hawaiian Daylight Savings Time", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK", 
    "UNK", "UNK", "UNK", "UNK"};
      
   if ((tz_index < 0) || (tz_index > 126))
      return (NULL);
   else
      return (tab1 [tz_index]);
}
