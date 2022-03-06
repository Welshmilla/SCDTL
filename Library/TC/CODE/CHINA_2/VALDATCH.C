/* valdatch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates a date in the Chinese calendar.

   INPUTS:
   1. cd, pointer to CHI_DATE_INFO structure containing the date in the
      Chinese calendar to be validated.
   2. cd_file_name, string, the name of the data file to use for the
      purpose of validating specific Chinese dates.
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the given 
      Chinese date is valid. Return values are:
      
      0 = one or more of the dynasty, emperor, 'nien hao', year, month
          or day indices is invalid.
      1 = all date indices are valid and found on indicated file.
      2 = dynasty, emperor, 'nien hao' and year indices are valid,
          but the indicated file cannoy be opened to check the
          month and day.
      3 = dynasty, emperor, 'nien hao' and year indices are valid,
          but a record could not be found on the indicated file
          for the indicated indices.
   NOTES:
   1. The routine assumes the use of the SCDTL standard indices
      for the Chinese calendar. 

   2. The last dynasty index is 35, which indicates the Republic of 
      China, founded in A.D. 1912. Common Chinese scholarly practice
      is to use the 1912 date as an era for Chinese dates. The change
      of government in 1949 is not recognized in the calendar, in
      current Chinese usage.
      
   3. The 'nien hao' is the 'regnal period', and may be treated as
      a time unit, intermediate between 'emperor' and 'year'.
      
   4. NOTE that this routine returns more than just 2 possible values,
      unlike most validation routines. The values of '0' and '1' have
      their usual 'invalid' and 'valid' meanings. In addition, values
      '2' and '3' indicate partial validity. In these cases, the 
      checks performed by the SCDTL validation functions are passed, 
      but the checks performed using the data file cannot be completed.
      Possible sources for these values are:
      
      4.1. Missing data file (2).
      4.2. Incorrectly spelled data file name (2).
      4.3. Data file not formatted correctly (3).
      4.4. Data file does not contain the desired date (3).
      4.5. The date is invalid (3).
      4.6. An historical exception situation exists which causes
           the historical date to differ from its SCDTL representation.
*/

#include <stdio.h>
#include "china_2.h"

int valid_date_chinese (struct CHI_DATE_INFO *cd, char *cd_file_name)
{
   int num_recs, stop, rec_count, found;
   int d, e, n, y, m, da, days;
   long cp, fl, dl;
   FILE *cd_file;
   struct CHI_DATA_REC cd_rec;
  
   d = cd->dynasty;
   e = cd->emperor;
   n = cd->nien_hao;
   y = cd->year;
   m = cd->month;
   da = cd->day;

   if ((m < 1) || (m > 15))
      return (0);
      
   if ((da < 1) || (da > 30))
      return (0);   
    
   if (!valid_year_chinese (d, e, n, y))
      return (0);
   
   cd_file = fopen (cd_file_name, "rb");
   
   if (cd_file == NULL)
      return (2);

   cp = ftell (cd_file);
   fseek (cd_file, 0L, SEEK_END);
   fl = ftell (cd_file);
   fseek (cd_file, cp, SEEK_SET);
   num_recs = (int) (fl / sizeof (cd_rec));

   rec_count = 0;
   found = 0;   
   stop = 0;
   
   while (stop == 0)
         {
         fread (&cd_rec, sizeof (cd_rec), 1, cd_file);
         rec_count++;
         
         if (d == cd_rec.dynasty)
            {
            if (e == cd_rec.emperor)
               {
               if (n == cd_rec.nien_hao)
                  {
                  if (y == cd_rec.year)
                     {
                     stop = 1;
                     found = 1;
                     }
                  else
                     {
                     if (y < cd_rec.year)
                        stop = 1;
                     }   
                  }
               else
                  {
                  if (n < cd_rec.nien_hao)
                     stop = 1;
                  }   
               }
            else
               {
               if (e < cd_rec.emperor)
                  stop = 1;
               }   
            }
         else
            {
            if (d < cd_rec.dynasty)
               stop = 1;
            }   
            
         if (rec_count >= num_recs)
            stop = 1;               
         }

   fclose (cd_file);
   
   if (found == 0)
      return (3);      
      
   if (m > cd_rec.num_months)
      return (0);     
      
   if (m == cd_rec.num_months)
      dl = (cd_rec.jd_last + 1L) - (cd_rec.m_tab [m - 1]);
   else
      {
      if (m > cd_rec.num_months)
         return (0);
      else   
         dl = (cd_rec.m_tab [m]) - (cd_rec.m_tab [m - 1]);   
      }

   days = (int) dl;   
      
   if (da > days)
      return (0);     
      
   return (1);
}
