/* brnamemo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name, in the 'modern' system of romanization, for the
   Earthly Branch corresponding to a given index, from 0 to 11.
   
   INPUTS:
   1. branch_index, type int, the branch index for which the
      corresponding Earthly Branch name is desired. Valid value are
      0 through 11.
      
   OUTPUTS:
   1. Returned by routine, string, the name in the 'modern' system of the
      Earthly Branch for the given branch index. The correspondence 
      between branch index and name is:
      
      Branch Index   Branch name  
      -------------  -----------  
                   
            0        zi          
            1        chou        
            2        yin          
            3        mao          
            4        chen        
            5        si          
            6        wu           
            7        wei          
            8        shen         
            9        you           
           10        xu          
           11        hai          
      
   NOTES:
   1. The names used are those in "Explanatory Supplement to the 
      Astronomical Almanac", Table 12.61.1, page 595.
      
    2. The routine intercepts values of branch index less than 0 and sets
       them to 0. It likewise intercepts values greater than 11, and 
       sets them to 11. No warning is issued in these cases, and no other
       validations are performed. This validation is done to prevent
       'wild' array subscripting.
        
    3.  The user may prefer the modern system, in the case that the 
        special characters, such as umlaut 'u', in the Wade system, 
        present a problem; or in the case that the user simply wishes to
        use the 'modern' system.       
        
    4. If the output of this routine is assigned to an area, the length 
       of the area should be large enough to accomodate the largest string
       which can be returned, which is 5 characters, including the null
       terminator.   
*/

char *branch_name_modern (int branch_index)
{
   int index;
   
   char *tab [12] = {"zi", "chou", "yin", "mao", "chen", "si",
                     "wu", "wei", "shen", "you", "xu", "hai"};
                     
   index = branch_index;
   
   if (index < 0)
      index = 0;
      
   if (index > 11)
      index = 11;
      
   return (tab [index]);
}
