/* jd02brix.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the index which identifies the Earthly Branch
   of the Chinese calendar for a given Julian Day number.
   
   INPUTS:
   1. jd, type double, the Julian Day number, for which the 'Earthly Branch'
      index is desired. Valid values are > 0.0 .
      
   OUTPUTS:
   1. Returned by routine, type int, the index for the input Julian Day
      number, identifying the Earthly Branch of that day in the Chinese 
      calendar.
      
      The correspondence is:
      
      Branch number   Branch name  Branch Index returned
      -------------   -----------  ---------------------
      
            1         Tzu (Rat)          0
            2         Ch'ou (Ox)         1
            3         Yin (Tiger)        2
            4         Mao (Hare)         3
            5         Ch'en (Dragon)     4
            6         Ssu (Snake)        5
            7         Wu (Horse)         6
            8         Wei (Sheep)        7
            9         Shen (Monkey)      8
           10         Yu (Rooster)       9
           11         Hsu (Dog)         10
           12         Hai (Boar)        11
           
   NOTES:
   1. This routine returns an index for the traditional 'Chinese day'.
      The Chinese traditional calendar assigns to each day a pair of
      designations, in a cycle of 60. There are 10 'Celestial Stems' and
      12 'Earthly Branches'. Only half of the possible combinations are 
      used.

   2. Use the routine 'JD0_to_stem_index ()' to obtain the index for the
      'Celestial Stem'.

   3. This routine intercepts values of 'jd' less than zero, and sets 
      them to zero, as the minimum valid value. Values less than zero 
      are invalid.

   4. The names used are those in Tung Tso-pin, "Chronological Tables of
      Chinese History", Hong Kong University Press, Hong Kong, 1960.         
*/

int JD0_to_branch_index (double jd)
{
   int irem;
   long jdl, rem;
   
   jdl = (long) jd;
   
   if (jdl < 0L)
      jdl = 0L;
      
   rem = jdl - ((jdl / 12L) * 12L) + 1L;
   
   if (rem > 11L)
      rem -= 12L;
      
   irem = (int) rem;
   
   return (irem);   
}
