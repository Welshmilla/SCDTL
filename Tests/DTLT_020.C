/* dtlt_020.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'all_soul_day' function, an 'immovable feast' which 
   can actually move from 2 November to 3 November, if 2 November falls 
   on a Sunday.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_3.h"

struct DATE_INFO all_soul_day (int year);

void main (void)
{
   char buff [81];
   int index, y, stop;
   double jd;
   struct DATE_INFO date_1, date_2;
   
   printf ("1. Test last year All Soul's Day moved to 3 November.\n\n");
   
   date_1 = get_system_date ();
   jd = date_to_JD0 (&date_1);
   index = day_of_week_index_JD0 (jd);
   format_date_military (&date_1, buff);
   printf ("%20s   %11s   %9s\n", "Today :", 
           buff, day_of_week_name (index));
   
   y = date_1.year;
   stop = 0;
   
   while (stop == 0)
         {
         date_2 = all_soul_day (y);
         
         if (date_2.day == 3)
            {
            jd = date_to_JD0 (&date_2);
            index = day_of_week_index_JD0 (jd);
            format_date_military (&date_2, buff);
            printf ("%20s   %11s   %9s\n", "Last time :", 
                    buff, day_of_week_name (index));
            stop = 1;        
            }
         else
            y--;    
         }
   
   printf ("\n2. Test next year All Soul's Day moves to 3 November.\n\n");
         
   y = date_1.year;
   stop = 0;
   
   while (stop == 0)
         {
         date_2 = all_soul_day (y);
         
         if (date_2.day == 3)
            {
            jd = date_to_JD0 (&date_2);
            index = day_of_week_index_JD0 (jd);
            format_date_military (&date_2, buff);
            printf ("%20s   %11s   %9s\n", "Next time :", 
                    buff, day_of_week_name (index));
            stop = 1;        
            }
         else
            y++;    
         }      

   printf ("\n3. Test dates of All Soul's Day in the 20th century.\n\n");
   printf ("       Day Name           Date       Day of week\n");
   printf ("--------------------   -----------   -----------\n\n");

   for (y = 1901; y < 2001; y++)
       {
       date_2 = all_soul_day (y);
       jd = date_to_JD0 (&date_2);
       index = day_of_week_index_JD0 (jd);
       format_date_military (&date_2, buff);
       printf ("%20s   %11s   %9s\n", "All Soul Day", 
               buff, day_of_week_name (index));
       }
         
   printf ("\nEnd of test of All Soul Day.\n");
       
   return;  
}

struct DATE_INFO all_soul_day (int year)
{
   struct DATE_INFO date;
   
   date = make_date (year, MONTH_NOVEMBER, 2);
   
   if (is_day_of_week (&date, DOW_SUNDAY))
      date.day = 3;
      
   return (date);
}
