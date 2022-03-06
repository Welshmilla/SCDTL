/* stnameen.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name, in English, for the Celestial Stem corresponding to 
   a given index, from 0 to 9.
   
   INPUTS:
   1. stem_index, type int, the stem index for which the corresponding 
      Celestial Stem name is desired. Valid value are 0 through 9.
      
   OUTPUTS:
   1. Returned by routine, string, the name in English of the
      Celestial Stem for the given stem index. The correspondence 
      between stem index and name is:
      
      Stem Index     Stem name  
      -------------  -----------  
                   
            0        Helmet       
            1        Germination
            2        Fire          
            3        Nail          
            4        Halberd   
            5        Self        
            6        Age            
            7        Bitterness   
            8        Burden      
            9        Grass         
      
   NOTES:
   1. The "Explanatory Supplement to the Astronomical Almanac", 
      page 595, states that, "The Celestial Stems are specified 
      by Chinese characters that have no English translation". 
      
      This statement is patently false. See Wieger, "Chinese Characters",
      for translations and origins for each of these characters. In 
      addition, see the series documentation for the Celestial Stems 
      for more information. The other reference here is Williamson, H.R.,
      "Teach Yourself Chinese", London, The English Universities Press,
      1966.
      
      For these characters, see the following pages in Wieger:
      
      Character  Page(s) in Wieger
      ---------  -----------------
      
      chia       318, 421
      yi         34
      ping       114, 413
      ting       151, 399
      wu         178, 657
      chi        217, 399   (see also Williamson, page 462)
      keng       247, 611   (see also Williamson, page 454)
      hsin       250, 600   (see also Williamson, page 513)
      jen        213, 411, 608
      kuei       266, 458, 362, 614
      
    2. The routine intercepts values of stem index less than 0 and sets
       them to 0. It likewise intercepts values greater than 9, and 
       sets them to 9. No warning is issued in these cases, and no other
       validations are performed. This validation is done to prevent
       'wild' array subscripting.
        
    3. If the output of this routine is assigned to an area, the length 
       of the area should be large enough to accomodate the largest string
       which can be returned, which is 12 characters, including the null
       terminator.   
*/


char *stem_name_english (int stem_index)
{
   int index;
   
   char *tab [10] = {"Helmet", "Germination", "Fire", "Nail", "Halberd", 
                     "Self", "Age", "Bitterness", "Burden", "Grass"};
                     
   index = stem_index;
   
   if (index < 0)
      index = 0;
      
   if (index > 9)
      index = 9;
      
   return (tab [index]);
}
