/* emp4dych.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of emperors in a given dynasty for the Chinese
   calendar. 

   INPUTS:
   1. dyn_index, type int, the standard index for dynasty for the
      Chinese calendar. Valid values are 1 through 35.   
   OUTPUTS:
   1. Returned by routine, type int, the number of emperors in the
      given dynasty.
   NOTES:
   1. The routine returns a value of '0' for invalid values of the
      input 'dyn_index'. No other validation is performed, and no
      warning is issued in this case.
   2. The output of this routine may be used as a standard index
      for emperor for routines in this series which require it.
*/

int emperors_for_dynasty (int dyn_index)
{
   int tab1 [35] = {1, 1, 1, 2, 1, 1, 18, 17, 12, 35, 5, 14, 1, 12, 
                    2, 1, 4, 11, 7, 5, 4, 5, 3, 23, 2, 4, 2, 2, 2, 
                    9, 9, 9, 19, 9, 1};

   if ((dyn_index < 1) || (dyn_index > 35))
      return (0);

   return (tab1 [dyn_index - 1]);
}
