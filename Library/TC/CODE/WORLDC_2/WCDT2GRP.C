/* wcdt2grp.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a The World Calendar (WC) date to an equivalent Gregorian 
   proleptic calendar date.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the WC date
      to be converted.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the proleptic
      Gregorian date.
      
   NOTES:
   1. This routine validates the input, and returns a date of all zeroes
      for invalid inputs. 
*/

#include "worldc_2.h"

struct DATE_INFO wc_date_to_gregorian_proleptic (struct DATE_INFO *date)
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
   
   if (!valid_date_wc (date))
      return (date1);
   
   if (wc_leap_year (y))
      {
      switch (m)
             {
             case 1:
                  m1 = m;
                  d1 = d;
                  break;
                  
             case 2:
                  if (d == 30)
                     {
                     m1 = 3;
                     d1 = 1; 
                     }
                  else
                     {
                     m1 = m;
                     d1 = d;
                     }
                     
                  break;
                        
             case 3:
                  m1 = m;
                  d1 = d + 1;
                  break;
                   
             case 4:
                  if (d == 31)
                     {
                     m1 = 5;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d;
                     }
                     
                  break;
                  
             case 5:
                  m1 = m;
                  d1 = d + 1;
                  break;
                  
             case 6:
                  if (d == 31)
                     {
                     m1 = 7;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d;
                     }   
                  
                  break;
                  
             case 7:
                  if (d == 31)
                     {
                     m1 = 8;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 1;
                     }
                        
                  break;
                  
             case 8:
                  m1 = m;
                  d1 = d + 1;
                  break;
                  
             case 9:
                  m1 = m;
                  d1 = d;
                  break;
                  
             case 10:
                  m1 = m;
                  d1 = d;
                  break;
                  
             case 11:
                  m1 = m;
                  d1 = d;
                  break;
                  
             case 12:
                  m1 = m;
                  d1 = d;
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
                  if ((d == 29) || (d == 30))
                     {
                     m1 = 3;
                     d1 = d - 28;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d;
                     }
                     
                  break;
                        
             case 3:
                  if (d == 30)
                     {
                     m1 = 4;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 2;
                     }
                     
                  break;
                        
             case 4:
                  if ((d == 30) || (d == 31))
                     {
                     m1 = 5;
                     d1 = d - 29;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 1;
                     }
                     
                  break;
                  
             case 5:
                  if (d == 30)
                     {
                     m1 = 6;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 2;
                     }
                     
                  break;
             
             case 6:
                  if (d == 30)
                     {
                     m1 = 7;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 1;
                     }
                     
                  break;
             
             case 7:
                  if (d == 31)
                     {
                     m1 = 8;
                     d1 = 1;
                     }
                  else
                     {
                     m1 = m;
                     d1 = d + 1;
                     }
                     
                  break;
             
             case 8:
                  m1 = m;
                  d1 = d + 1;
                  break;
                  
             case 9:
                  m1 = m;
                  d1 = d;
                  break;
             
             case 10:
                  m1 = m;
                  d1 = d;
                  break;
             
             case 11:
                  m1 = m;
                  d1 = d;
                  break;
             
             case 12:
                  m1 = m;
                  d1 = d;
                  break;
             }
      }   
      
   date1.year = y;
   date1.month = m1;
   date1.day = d1;
   
   return (date1);
}
