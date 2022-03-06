/* brnamewd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name, in the Wade system of romanization, for the
   Earthly Branch corresponding to a given index, from 0 to 11.
   
   INPUTS:
   1. branch_index, type int, the branch index for which the
      corresponding Earthly Branch name is desired. Valid value are
      0 through 11.
      
   OUTPUTS:
   1. Returned by routine, string, the name in the Wade system of the
      Earthly Branch for the given branch index. The correspondence 
      between branch index and name is:
      
      Branch Index   Branch name  
      -------------  -----------  
                   
            0        tzu          
            1        ch'ou        
            2        yin          
            3        mao          
            4        ch'en        
            5        ssu          
            6        wu           
            7        wei          
            8        shen         
            9        yu           
           10        hsu          
           11        hai          
      
   NOTES:
   1. The names used are those in Tung Tso-pin, "Chronological Tables of
      Chinese History", Hong Kong University Press, Hong Kong, 1960.   
      The Wade, or Wade-Giles, system of romanization has been in use
      for many years, and most texts published prior to the recent switch
      to 'modern' romanization use it.
      
    2. The routine intercepts values of branch index less than 0 and sets
       them to 0. It likewise intercepts values greater than 11, and 
       sets them to 11. No warning is issued in these cases, and no other
       validations are performed. This validation is done to prevent
       'wild' array subscripting.
        
     3. The Wade system uses certain special characters, such as umlaut 'u'
        and circumflex 'e'. These may present a problem for some character 
        sets, and have been converted to the corresponding 'ordinary'
        characters, such as 'u' and 'e'. This applies to 'tzu', 'ch'en',
        'ssu', 'shen' and 'hsu'.
        
     4. If the output of this routine is assigned to an area, the length 
        of the area should be large enough to accomodate the largest string
        which can be returned, which is 6 characters, including the null
        terminator.
*/

char *branch_name_wade (int branch_index)
{
   int index;
   
   char *tab [12] = {"tzu", "ch'ou", "yin", "mao", "ch'en", "ssu",
                     "wu", "wei", "shen", "yu", "hsu", "hai"};
                     
   index = branch_index;
   
   if (index < 0)
      index = 0;
      
   if (index > 11)
      index = 11;
      
   return (tab [index]);
}
