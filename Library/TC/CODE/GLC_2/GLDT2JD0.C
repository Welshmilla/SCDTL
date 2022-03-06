/* gldt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given 
   date in the 'Goddess Lunar Calendar' (GLC) system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the GLC date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number 
      corresponding to the GLC date input.
      
   NOTES:
   1. This routine is a function in the SCDTL series for the 'GLC',
      the 'Goddess Lunar Calendar'. The GLC is the invention of Peter
      Meyer, who defined the calendar and its rules in the period
      1994-1996. Mr. Meyer did not write this routine, and is not
      responsible for any errors of implementation of the GLC in the
      SCDTL system.
      
      Mr. Meyer can be contacted for further information regarding 
      the GLC and its application area using the following information, 
      current as of 30 June 1997:
      
      Physical address:
      
         54 Cavendish Road 
         London N4 1RS
         England, U.K.
      
      Internet URL : http://serendipity.magnet.ch/
      Mirror site  : http://www.cia.com.au/serendipity/
      e-mail       : serendipity@magnet.ch
   
   2. This routine returns a value of '0.0' for invalid dates.
      The validity of input dates is determined by the routine
      in this series, 'valid_date_glc ()'. In particular, this
      routine rejects negative values of date year as invalid.

   3. This routine uses simple table look-up methods. 
   
   4. The Julian Day number returned by this routine has a 
      fractional part of zero, indicating noon on the input date.
*/

#include "glc_2.h"

double glc_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   int y, m, d, a, b;
   long jdl;
   long tab1 [205] = {   0L,    739L,   1477L,   2215L,   2953L, 
                      3692L,   4430L,   5168L,   5906L,   6645L, 
                      7383L,   8121L,   8859L,   9598L,  10336L, 
                     11074L,  11812L,  12551L,  13289L,  14027L, 
                     14765L,  15504L,  16242L,  16980L,  17718L, 
                     18457L,  19195L,  19933L,  20671L,  21410L, 
                     22148L,  22886L,  23624L,  24363L,  25101L, 
                     25839L,  26577L,  27316L,  28054L,  28792L, 
                     29530L,  30269L,  31007L,  31745L,  32483L, 
                     33222L,  33960L,  34698L,  35436L,  36175L, 
                     36913L,  37651L,  38390L,  39129L,  39867L, 
                     40605L,  41343L,  42082L,  42820L,  43558L, 
                     44296L,  45035L,  45773L,  46511L,  47249L, 
                     47988L,  48726L,  49464L,  50202L,  50941L, 
                     51679L,  52417L,  53155L,  53894L,  54632L, 
                     55370L,  56108L,  56847L,  57585L,  58323L, 
                     59061L,  59800L,  60538L,  61276L,  62014L, 
                     62753L,  63491L,  64229L,  64967L,  65706L, 
                     66444L,  67182L,  67920L,  68659L,  69397L, 
                     70135L,  70873L,  71612L,  72350L,  73088L, 
                     73826L,  74565L,  75303L,  76042L,  76780L, 
                     77519L,  78257L,  78995L,  79733L,  80472L, 
                     81210L,  81948L,  82686L,  83425L,  84163L, 
                     84901L,  85639L,  86378L,  87116L,  87854L, 
                     88592L,  89331L,  90069L,  90807L,  91545L, 
                     92284L,  93022L,  93760L,  94498L,  95237L, 
                     95975L,  96713L,  97451L,  98190L,  98928L, 
                     99666L, 100404L, 101143L, 101881L, 102619L, 
                    103357L, 104096L, 104834L, 105572L, 106310L, 
                    107049L, 107787L, 108525L, 109263L, 110002L, 
                    110740L, 111478L, 112216L, 112955L, 113694L, 
                    114432L, 115170L, 115909L, 116647L, 117385L, 
                    118123L, 118862L, 119600L, 120338L, 121076L, 
                    121815L, 122553L, 123291L, 124029L, 124768L, 
                    125506L, 126244L, 126982L, 127721L, 128459L, 
                    129197L, 129935L, 130674L, 131412L, 132150L, 
                    132888L, 133627L, 134365L, 135103L, 135841L, 
                    136580L, 137318L, 138056L, 138794L, 139533L, 
                    140271L, 141009L, 141747L, 142486L, 143224L, 
                    143962L, 144700L, 145439L, 146177L, 146915L, 
                    147653L, 148392L, 149130L, 149868L, 150606L};
   long tab2 [25] = {  0L,  30L,  59L,  89L, 118L, 
                     148L, 177L, 207L, 236L, 266L, 
                     295L, 325L, 354L, 384L, 413L, 
                     443L, 472L, 502L, 531L, 561L, 
                     590L, 620L, 649L, 679L, 708L};

   if (!valid_date_glc (date))
      return (0.0);

   y = date->year;
   m = date->month;
   d = date->day;   
   
   a = y / 204;
   b = y % 204;
   jdl = 237819L;
   jdl += (long) a * 150606L;
   jdl += tab1 [b];
   
   if (glc_leap_year (y))
      tab2 [24]++;
      
   jdl += tab2 [m - 1];
   jdl += (long) d - 1L;
   jd = (double) jdl;
   
   return (jd);               
}
