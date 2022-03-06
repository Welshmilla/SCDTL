/* jd02gldt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the date in the 'Goddess Lunar Calendar' (GLC)
   system corresponding to a given Julian Day number.

   INPUTS:
   1. jd, type double, the Julian Day number for which the 
      corresponding date in the GLC system is desired. Valid values
      are 237829.0 through 24429276.0 .
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the GLC
      date corresponding to the Julian Day number input.
      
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
   
   2. This routine returns a date of all zeroes {0, 0, 0} for invalid 
      inputs. Valid inputs are those from 237819.0 to 24429276.0 .
      Inputs smaller than the first represent dates before the epoch
      of year 0, month 1, day 1. Inputs larger than the second represent
      dates past the last representable date in the SCDTL system, year
      32767, month 25, day 30. Later dates carry the year past INT_MAX.
      
      No other validation is performed, and no warning is issued in this
      case.
      
   3. The routine uses a simple table look-up method and summation-of-days
      to produce a result.
      
   4. The Julian Day number input is treated as having a fractional part
      of zero (noon).

   5. Years in the GLC are calendric years, not solar years. Each GLC
      year is roughly the equivalent of 2.02 solar years.      
*/

#include "glc_2.h"

struct DATE_INFO JD0_to_glc_date (double jd)
{
   int i, c;
   long jdl, a, b, d;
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
   long tab2 [26] = {  0L,  30L,  59L,  89L, 118L, 
                     148L, 177L, 207L, 236L, 266L, 
                     295L, 325L, 354L, 384L, 413L, 
                     443L, 472L, 502L, 531L, 561L, 
                     590L, 620L, 649L, 679L, 708L, 738L};
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   jdl = (long) jd;
   
/* Test for JD# equivalent of last representable date - 32767/25/30 */
   
   if (jdl > 24429276L)   
      return (date);   
          
   jdl -= 237819L;
   
   if (jdl < 0L)
      return (date);
      
   a = jdl / 150606L;
   b = jdl % 150606L;
   
   i = 0;

   while (b >= tab1 [i])
         i++;
         
   c = (i - 1);
   date.year = (int) (a * 204L) + c;
   
   if (glc_leap_year (date.year))
      {
      tab2 [24]++;
      tab2 [25]++;
      }
      
   d = b - tab1 [c];
   
   i = 0;
   
   while (d >= tab2 [i])
         i++;
         
   date.month = i;
   date.day = (int) (d - tab2 [i - 1] + 1L);
   
   return (date);               
}
