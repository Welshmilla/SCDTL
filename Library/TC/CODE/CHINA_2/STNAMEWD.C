/* stnamewd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name, in the Wade system of romanization, for the
   Celestial Stem corresponding to a given index, from 0 to 9.
   
   INPUTS:
   1. stem_index, type int, the stem index for which the corresponding 
      Celestial Stem name is desired. Valid value are 0 through 9.
      
   OUTPUTS:
   1. Returned by routine, string, the name in the Wade system of the
      Celestial Stem for the given stem index. The correspondence 
      between stem index and name is:
      
      Stem Index     Stem name  
      -------------  -----------  
                   
            0        chia          
            1        yi        
            2        ping          
            3        ting          
            4        wu        
            5        chi          
            6        keng           
            7        hsin          
            8        jen         
            9        kuei           
      
   NOTES:
   1. The names used are those in Tung Tso-pin, "Chronological Tables of
      Chinese History", Hong Kong University Press, Hong Kong, 1960.   
      The Wade, or Wade-Giles, system of romanization has been in use
      for many years, and most texts published prior to the recent switch
      to 'modern' romanization use it.
      
    2. The routine intercepts values of branch index less than 0 and sets
       them to 0. It likewise intercepts values greater than 9, and 
       sets them to 9. No warning is issued in these cases, and no other
       validations are performed. This validation is done to prevent
       'wild' array subscripting.
        
     3. The Wade system uses certain special characters, such as circumflex
        'e', which may present a problem for some character sets. Therefore,
        these characters have been converted to the corresponding 'ordinary'
        character, 'e'. This applies to 'keng' and 'ren'.
        
     4. If the output of this routine is assigned to an area, the length 
        of the area should be large enough to accomodate the largest string
        which can be returned, which is 5 characters, including the null
        terminator.
*/

char *stem_name_wade (int stem_index)
{
   int index;
   
   char *tab [10] = {"chia", "yi", "ping", "ting", "wu", 
                     "chi", "keng", "hsin", "jen", "kuei"};
                     
   index = stem_index;
   
   if (index < 0)
      index = 0;
      
   if (index > 9)
      index = 9;
      
   return (tab [index]);
}
