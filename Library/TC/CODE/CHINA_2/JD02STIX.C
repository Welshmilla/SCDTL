/* jd02stix.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the index which identifies the Celestial Stem
   of the Chinese calendar for a given Julian Day number.
   
   INPUTS:
   1. jd, type double, the Julian Day number for which the 'Celestial Stem'
      is desired.
      
   OUTPUTS:
   1. Returned by routine, type int, the index for the Julian Day number, 
      identifying the Celestial Stem of that day in the Chinese calendar.
      
      The correspondence is:
      
      Stem number     Stem name         Stem Index returned
      -------------   -----------       ---------------------
      
            1         Chia (Helmet)            0
            2         Yi (Germination)         1
            3         Ping (Fire)              2
            4         Ting (Nail)              3
            5         Wu (Halberd)             4
            6         Chi (Self)               5
            7         Keng (Age)               6
            8         Hsin (Bitterness)        7
            9         Jen (Burden)             8
           10         Kuei (Grass)             9
           
   NOTES:
   
   1. This routine returns an index for the traditional 'Celestial Stem'.
      The Chinese traditional calendar assigns to each day a pair of
      designations, in a cycle of 60. There are 10 'Celestial Stems' and
      12 'Earthly Branches'. Only half of the possible combinations are 
      used. The 'Celestial Stem' is not as well known to Western peoples
      as the more common 'Earthly Branch'.

   2. Use the routine 'JD0_to_branch_index ()' to obtain the index for the
      'Earthly Branch'.

   3. The English name designations are derived from Wieger, "Chinese
      Characters", Dover, New York, 1965. This is a reprint of the second
      edition, published in 1927.
*/

int JD0_to_stem_index (double jd)
{
   int irem;
   long jdl, rem;
   
   jdl = (long) jd;
   
   if (jdl < 0L)
      jdl = 0L;
      
   rem = jdl - ((jdl / 10L) * 10L) - 1L;
   
   if (rem < 0L)
      rem += 10L;
      
   irem = (int) rem;
   
   return (irem);   
}
