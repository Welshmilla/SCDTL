/* timeinfo.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Header file containing the definition of the elementary time 
   structure, TIME_INFO, in the SCDTL system.
*/

#ifndef __TIMEINFO_H
#define __TIMEINFO_H

struct TIME_INFO             /* general time structure, 24 hour clock    */
{
   int hours;                /* hours,   00 - 23                         */
   int minutes;              /* minutes, 00 - 59                         */
   int seconds;              /* seconds, 00 - 59                         */
};

#endif
