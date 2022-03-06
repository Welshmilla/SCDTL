/* jwda2dow.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
    
   Routine returns the Western name of the day of the week which 
   corresponds to the value for 'days' in the LUNATION structure.

   INPUTS:
   1. day_index, type int, the index for the day of the week in the 
      Jewish calendar system.
   
   OUTPUTS:
   1. Returned by routine, string, the name of the Western day of the
      week corresponding to the given index.
   
   NOTES:
   1. This is a utility routine used for obtaining the day of the 
      week for a given lunation value, such as the Molad Tishri.
   
   2. These are not the names of the day of the week in the Jewish 
      calendar itself. In the Jewish calendar, the days of the week 
      are not named, but numbered, except for the seventh day, which 
      is called 'Sabbath'.
      
      The correspondence is as follows:
   
      Western Name   Jewish Name   Index Value
      ------------   -----------   -----------
   
      Sunday           Day 1           1
      Monday           Day 2           2
      Tuesday          Day 3           3
      Wednesday        Day 4           4
      Thursday         Day 5           5
      Friday           Day 6           6
      Saturday         Sabbath         0, or 7
   
   3. Negative values of 'day_index' are intercepted, and the absolute 
      value is used. No warning is issued in this case.
      
   4. Values outside the range 0 to 6 are converted to values in this
      range by modulo 7 assignment. In particular, some authors prefer
      to use '7' for the Sabbath, rather than '0', and this conversion
      is performed  automatically by the routine, so no external change
      is required to the index. No warning is issued in this case, since
      the value of '7' is a variant, rather than an error, and the
      modulo 7 operation properly deals with day numbers in excess of 6
      by assigning them to their proper corresponding day of week 
      position. No other validation is performed.
      
   5. If the output of the routine is assigned to an output area, this
      area must be large enough to hold the result, which is a maximum 
      of 10 characters, including the terminating null.   
*/    

char *jewish_day_number_to_dow_name (int day_index)
{
   char *tab [7] = {"Saturday", "Sunday", "Monday", "Tuesday",
                    "Wednesday", "Thursday", "Friday"};
   int index;
   
   index = day_index;
                    
   if (index < 0)
      index = -index;
      
   index = index % 7;
   
   return (tab [index]);                      
}
