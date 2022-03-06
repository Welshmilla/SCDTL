/* wyr2stix.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the index which identifies the Celestial Stem
   of the Chinese calendar for a given year in the Western calendar.
   
   INPUTS:
   1. w_year, type int, the year in the Western calendar. This is the 
      astronomical year. A year -N expresses the year (N+1) B.C. Thus,
      the year -4712 is the year 4713 B.C.
      
   OUTPUTS:
   1. Returned by routine, type int, the index for the Western year, 
      identifying the Celestial Stem of that year in the Chinese calendar.
      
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
      The Chinese traditional calendar assigns to each year a pair of
      designations, in a cycle of 60. There are 10 'Celestial Stems' and
      12 'Earthly Branches'. Only half of the possible combinations are 
      used. The 'Celestial Stem' is not as well known to Western peoples
      as the more common 'Earthly Branch'.

   2. Use the routine 'year_branch_index ()' to obtain the index for the
      'Earthly Branch'.

   3. The English name designations are derived from Wieger, "Chinese
      Characters", Dover, New York, 1965. This is a reprint of the second
      edition, published in 1927.
*/

int western_year_to_stem_index (int w_year)
{
   int rem;
   
   rem = (w_year - 4) % 10;
   
   if (rem < 0)
      rem += 10;
      
   return (rem);   
}
