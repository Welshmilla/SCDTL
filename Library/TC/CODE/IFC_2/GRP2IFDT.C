/* grp2ifdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Gregorian proleptic date to an equivalent date
   in the International Fixed Calendar (IFC) system.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the Gregorian
      proleptic date to be converted.
         
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the 
      International Fixed Calendar equivalent date.
      
   NOTES:
   1. This routine validates the input, and returns a date of all
      zeroes for invalid inputs.
*/

#include "scdtl_2.h"

struct DATE_INFO gregorian_proleptic_to_ifc_date (struct DATE_INFO *date)
{
   int y, m, d, y1, m1, d1;
   struct DATE_INFO date1;
   
   y = date->year;
   m = date->month;
   d = date->day;

   y1 = 0;
   m1 = 0;
   d1 = 0;
   
   date1.year = y1;
   date1.month = m1;
   date1.day = d1;

   if (!valid_date_gregorian (date))
      return (date1);
      
   y1 = y;
   
   if (gregorian_leap_year (y))
      {
      switch (m)
             {
             case 1:
                  if ((d > 28) && (d < 32))
                     {
                     m1 = 2;
                     d1 = d - 28;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d;
                     }
                        
                  break;
                  
             case 2: 
                  if ((d > 25) && (d < 30))
                     {
                     m1 = 3;
                     d1 = d - 25;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 3;
                     }
                  break;
                  
             case 3: 
                  if ((d > 24) && (d < 32))
                     {
                     m1 = 4;
                     d1 = d - 24;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 4;
                     }
                                       
                  break;         
             
             case 4:
                  if ((d > 21) && (d < 31))
                     {
                     m1 = 5;
                     d1 = d - 21;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 7;
                     }
             
                  break;
                  
             case 5:
                  if ((d > 19) && (d < 32))
                     {
                     m1 = 6;
                     d1 = d - 19;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 9;
                     }
                     
                  break;
                        
             case 6:
                  if ((d > 17) && (d < 31))
                     {
                     m1 = 7;
                     d1 = d - 17;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 12;
                     }
                  
                  break;
                  
             case 7:
                  if ((d > 15) && (d < 32))
                     {
                     m1 = 8;
                     d1 = d - 15;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 13;
                     }
                     
                  break;
                        
             case 8:
                  if ((d > 12) && (d < 32))
                     {
                     m1 = 9;
                     d1 = d - 12;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 16;
                     }
                  
                  break;
                        
             case 9:
                  if ((d > 9) && (d < 31))
                     {
                     m1 = 10;
                     d1 = d - 9;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 19;
                     }
             
                  break;
                  
             case 10:
                  if ((d > 7) && (d < 32))
                     {
                     m1 = 11;
                     d1 = d - 7;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 21;
                     }
             
                  break;
                  
             case 11:
                  if ((d > 4) && (d < 31))
                     {
                     m1 = 12;
                     d1 = d - 4;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 24;
                     }
                  
                  break;
                  
             case 12:
                  if ((d > 2) && (d < 32))
                     {
                     m1 = 13;
                     d1 = d - 2;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 26;
                     }
                  
                  break;
             }
      }
   else
      {
      switch (m)
             {
             case 1:
                  if ((d > 28) && (d < 32))
                     {
                     m1 = 2;
                     d1 = d - 28;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d;
                     }
             
                  break;
                  
             case 2:
                  if ((d > 25) && (d < 29))
                     {
                     m1 = 3;
                     d1 = d - 25;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 3;
                     }
             
                  break;
                  
             case 3:
                  if ((d > 25) && (d < 32))
                     {
                     m1 = 4;
                     d1 = d - 25;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 3;
                     }
                         
                  break;
                  
             case 4:
                  if ((d > 22) && (d < 31))
                     {
                     m1 = 5;
                     d1 = d - 22;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 6;
                     }
                     
                  break;
                        
             case 5:
                  if ((d > 20) && (d < 32))
                     {
                     m1 = 6;
                     d1 = d - 20;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 8;
                     }
                     
                  break;
                        
             case 6:
                  if ((d > 17) && (d < 31))
                     {
                     m1 = 7;
                     d1 = d - 17;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 11;
                     }
                     
                  break;
                        
             case 7:
                  if ((d > 15) && (d < 32))
                     {
                     m1 = 8;
                     d1 = d - 15;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 13;
                     } 
                     
                  break;
                        
             case 8:
                  if ((d > 12) && (d < 32))
                     {
                     m1 = 9;
                     d1 = d - 12;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 16;
                     }
                     
                  break;
                        
             case 9:
                  if ((d > 9) && (d < 31))
                     {
                     m1 = 10;
                     d1 = d - 9;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 19;
                     }
             
                  break;
                  
             case 10:
                  if ((d > 7) && (d < 32))
                     {
                     m1 = 11;
                     d1 = d - 7;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 21;
                     }
             
                  break;
                  
             case 11:
                  if ((d > 4) && (d < 31))
                     {
                     m1 = 12;
                     d1 = d - 4;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 24;
                     }
             
                  break;
             
             case 12:
                  if ((d > 2) && (d < 32))
                     {
                     m1 = 13;
                     d1 = d - 2;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 26;
                     }
             
                  break;     
             }
      }
               
   date1.year = y1;
   date1.month = m1;
   date1.day = d1;
   
   return (date1);   
}
