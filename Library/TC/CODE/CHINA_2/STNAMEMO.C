/* stnamemo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name, in the 'modern' system of romanization, for the
   Celestial Stem corresponding to a given index, from 0 to 9.
   
   INPUTS:
   1. stem_index, type int, the stem index for which the corresponding 
      Celestial Stem name is desired. Valid value are 0 through 9.
      
   OUTPUTS:
   1. Returned by routine, string, the name in the 'modern' system of the
      Celestial Stem for the given stem index. The correspondence 
      between stem index and name is:
      
      Stem Index     Stem name  
      -------------  -----------  
                   
            0        jia          
            1        yi        
            2        bing          
            3        ding          
            4        wu        
            5        ji          
            6        geng           
            7        xin          
            8        ren         
            9        gui           
      
   NOTES:
   1. The names used are those in "Explanatory Supplement to the 
      Astronomical Almanac", Table 12.61.1, page 595.
      
    2. The routine intercepts values of stem index less than 0 and sets
       them to 0. It likewise intercepts values greater than 9, and 
       sets them to 9. No warning is issued in these cases, and no other
       validations are performed. This validation is done to prevent
       'wild' array subscripting.
        
    3. If the output of this routine is assigned to an area, the length 
       of the area should be large enough to accomodate the largest string
       which can be returned, which is 5 characters, including the null
       terminator.   
*/

char *stem_name_modern (int stem_index)
{
   int index;
   
   char *tab [10] = {"jia", "yi", "bing", "ding", "wu", 
                     "ji", "geng", "xin", "ren", "gui"};
                     
   index = stem_index;
   
   if (index < 0)
      index = 0;
      
   if (index > 9)
      index = 9;
      
   return (tab [index]);
}
