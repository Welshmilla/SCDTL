/* ifdt2grp.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts an International Fixed Calendar date to an equivalent 
   Gregorian proleptic calendar date.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the IFC date
      to be converted.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the proleptic
      Gregorian date.
      
   NOTES:
   1. This routine validates the input, and returns a date of all zeroes
      for invalid inputs. 
*/

#include "ifc_2.h"

struct DATE_INFO ifc_date_to_gregorian_proleptic (struct DATE_INFO *date)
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
   
   if (!valid_date_ifc (date))
      return (date1);
   
   if (ifc_leap_year (y))
      {
      switch (m)
             {
             case 1:
                  m1 = m;
                  d1 = d;
                  break;
                  
             case 2:
                  if ((d > 0) && (d < 4))
                     {
                     m1 = 1;
                     d1 = d + 28; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 3;
                     }
                     
                  break;
                        
             case 3:
                  if ((d > 0) && (d < 5))
                     {
                     m1 = 2;
                     d1 = d + 25; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 4;
                     }     
             
                  break;
                   
             case 4:
                  if ((d > 0) && (d < 8))
                     {
                     m1 = 3;
                     d1 = d + 24; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 7;
                     }
                     
                  break;
                  
             case 5:
                  if ((d > 0) && (d < 10))
                     {
                     m1 = 4;
                     d1 = d + 21; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 9;
                     }
             
                  break;
                  
             case 6:
                  if ((d > 0) && (d < 13))
                     {
                     m1 = 5;
                     d1 = d + 19; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 12;
                     }
                  
                  break;
                  
             case 7:
                  if ((d > 0) && (d < 14))
                     {
                     m1 = 6;
                     d1 = d + 17; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 13;
                     }
                        
                  break;
                  
             case 8:
                  if ((d > 0) && (d < 17))
                     {
                     m1 = 7;
                     d1 = d + 15; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 16;
                     }
             
                  break;
                  
             case 9:
                  if ((d > 0) && (d < 20))
                     {
                     m1 = 8;
                     d1 = d + 12; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 19;
                     }
             
                  break;
                  
             case 10:
                  if ((d > 0) && (d < 22))
                     {
                     m1 = 9;
                     d1 = d + 9; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 21;
                     }
             
                  break;
                  
             case 11:
                  if ((d > 0) && (d < 25))
                     {
                     m1 = 10;
                     d1 = d + 7; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 24;
                     }
             
                  break;
                  
             case 12:
                  if ((d > 0) && (d < 27))
                     {
                     m1 = 11;
                     d1 = d + 4; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 26;
                     }
             
                  break;
                  
             case 13:
                  m1 = 12;
                  d1 = d + 2;
                  break;
             }
      }
   else
      {
      switch (m)
             {
             case 1:
                  m1 = m;
                  d1 = d;
                  break;
                  
             case 2:
                  if ((d > 0) && (d < 4))
                     {
                     m1 = 1;
                     d1 = d + 28; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 3;
                     }
                     
                  break;
                        
             case 3:
                  if ((d > 0) && (d < 4))
                     {
                     m1 = 2;
                     d1 = d + 25; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 3;
                     }     
             
                  break;
                   
             case 4:
                  if ((d > 0) && (d < 7))
                     {
                     m1 = 3;
                     d1 = d + 25; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 6;
                     }
                     
                  break;
                  
             case 5:
                  if ((d > 0) && (d < 9))
                     {
                     m1 = 4;
                     d1 = d + 22; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 8;
                     }
             
                  break;
                  
             case 6:
                  if ((d > 0) && (d < 12))
                     {
                     m1 = 5;
                     d1 = d + 20; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 11;
                     }
                  
                  break;
                  
             case 7:
                  if ((d > 0) && (d < 14))
                     {
                     m1 = 6;
                     d1 = d + 17; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 13;
                     }
                        
                  break;
                  
             case 8:
                  if ((d > 0) && (d < 17))
                     {
                     m1 = 7;
                     d1 = d + 15; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 16;
                     }
             
                  break;
                  
             case 9:
                  if ((d > 0) && (d < 20))
                     {
                     m1 = 8;
                     d1 = d + 12; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 19;
                     }
             
                  break;
                  
             case 10:
                  if ((d > 0) && (d < 22))
                     {
                     m1 = 9;
                     d1 = d + 9; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 21;
                     }
             
                  break;
                  
             case 11:
                  if ((d > 0) && (d < 25))
                     {
                     m1 = 10;
                     d1 = d + 7; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 24;
                     }
             
                  break;
                  
             case 12:
                  if ((d > 0) && (d < 27))
                     {
                     m1 = 11;
                     d1 = d + 4; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d - 26;
                     }
             
                  break;
                  
             case 13:
                  m1 = 12;
                  d1 = d + 2;
                  break;
             }
      }   
      
   date1.year = y;
   date1.month = m1;
   date1.day = d1;
   
   return (date1);
}
