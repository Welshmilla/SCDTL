/* brnameen.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name, in English, for the Earthly Branch corresponding to 
   a given index, from 0 to 11.
   
   INPUTS:
   1. branch_index, type int, the branch index for which the
      corresponding Earthly Branch name is desired. Valid value are
      0 through 11.
      
   OUTPUTS:
   1. Returned by routine, string, the name in English of the
      Earthly Branch for the given branch index. The correspondence 
      between branch index and name is:
      
      Branch Index   Branch name  
      -------------  -----------  
                   
            0        Rat          
            1        Ox        
            2        Tiger        
            3        Hare         
            4        Dragon      
            5        Snake       
            6        Horse        
            7        Sheep        
            8        Monkey      
            9        Rooster    
           10        Dog         
           11        Boar         
      
   NOTES:
   1. The names used are those in "Explanatory Supplement to the 
      Astronomical Almanac", Table 12.61.1, page 595, with the exception
      that the more traditional 'Rooster' is substituted for the 'Fowl'
      in the Table, and the more traditional 'Boar' is substituted for the
      'Pig' in the Table.
      
    2. The routine intercepts values of branch index less than 0 and sets
       them to 0. It likewise intercepts values greater than 11, and 
       sets them to 11. No warning is issued in these cases, and no other
       validations are performed. This validation is done to prevent
       'wild' array subscripting.

    3. If the output of this routine is assigned to an area, the length 
        of the area should be large enough to accomodate the largest string
        which can be returned, which is 8 characters, including the null
        terminator.        
*/

char *branch_name_english (int branch_index)
{
   int index;
   
   char *tab [12] = {"Rat", "Ox", "Tiger", "Hare", "Dragon", "Snake",
                     "Horse", "Sheep", "Monkey", "Rooster", "Dog", "Boar"};
                     
   index = branch_index;
   
   if (index < 0)
      index = 0;
      
   if (index > 11)
      index = 11;
      
   return (tab [index]);
}
