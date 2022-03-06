/* jewish_3.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the function 
   prototypes for specific dates in the Jewish calendar system.
   
   Related header files are:
   
   1. "jewish_1.h", definitions and data structures.
   2. "jewish_2.h", basic function prototypes.
   3. "jewish_3.h", function prototypes for special dates.   
*/

#ifndef __JEWISH_3_H
#define __JEWISH_3_H

#include "dateinfo.h"

/* Basic function prototypes */

extern struct DATE_INFO fast_of_av (int am);                
extern struct DATE_INFO fast_of_esther (int am);            
extern struct DATE_INFO fast_of_first_born (int am);        
extern struct DATE_INFO fast_of_gedaliah (int am);          
extern struct DATE_INFO fast_of_tammuz (int am);            
extern struct DATE_INFO fast_of_tevet (int am);             
extern struct DATE_INFO hamishah_asar (int am);             
extern struct DATE_INFO hanukah_begin (int am);             
extern struct DATE_INFO hanukah_end (int am);               
extern struct DATE_INFO hoshana_rabba (int am);             
extern struct DATE_INFO lag_baomer (int am);                
extern struct DATE_INFO passover_begin (int am);            
extern struct DATE_INFO passover_end (int am);              
extern struct DATE_INFO purim (int am);                     
extern struct DATE_INFO rosh_hashanah_begin (int am);       
extern struct DATE_INFO shavuoth (int am);                  
extern struct DATE_INFO shemini_atzereth (int am);          
extern struct DATE_INFO shushan_purim (int am);             
extern struct DATE_INFO simhath_torah (int am);             
extern struct DATE_INFO succoth_begin (int am);             
extern struct DATE_INFO yom_kippur (int am);                

#endif
