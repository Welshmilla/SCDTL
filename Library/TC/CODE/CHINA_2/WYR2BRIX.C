/* wyr2brix.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the index which identifies the Earthly Branch
   of the Chinese calendar for a given year in the Western calendar.
   
   INPUTS:
   1. w_year, type int, the year in the Western calendar. This is the 
      astronomical year. A year -N expresses the year (N+1) B.C. Thus,
      the year -4712 is 4713 B. C.
      
   OUTPUTS:
   1. Returned by routine, type int, the index for the Western year, 
      identifying the Earthly Branch of that year in the Chinese calendar.
      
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
   1. This routine returns an index for the traditional 'Chinese year'.
      The Chinese traditional calendar assigns to each year a pair of
      designations, in a cycle of 60. There are 10 'Celestial Stems' and
      12 'Earthly Branches'. Only half of the possible combinations are 
      used.

   2. Use the routine 'western_year_to_stem_index ()' to obtain the index 
      for the 'Celestial Stem'.

   3. The names used are those in Tung Tso-pin, "Chronological Tables of
      Chinese History", Hong Kong University Press, Hong Kong, 1960.         
*/

int western_year_to_branch_index (int w_year)
{
   int rem;
   
   rem = (w_year - 4) % 12;
   
   if (rem < 0)
      rem += 12;
      
   return (rem);   
}
