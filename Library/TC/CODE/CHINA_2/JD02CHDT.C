/* jd02chdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to a corresponding date in
   the Chinese calendar. 

   INPUTS:
   1. jd, type double, the Julian Day number to be converted to
      a corresponding Chinese date.
   2. cd_file_name, string, the name of the data file containing
      Chinese dates to use for the application.
   OUTPUTS:
   1. Returned by routine, a CHI_DATE_INFO structure containing the
      Chinese date corresponding to the given Julian Day number.
   NOTES:
   1. The routine uses an external file, consisting of records
      formatted as CHI_DATA_REC structures, to perform date
      conversion. Different applications may use different
      files to investigate different time periods or different 
      dynasties. In particular, dynasties which are 'principal'
      dynasties may be explored by using different data files.
   2. The routine returns a date consisting of zero values in all
      units if a record cannot be found on the given file which
      includes the given Julian Day number in its range.
   3. The JD#-to-Chinese-date conversion is a one-to-many problem,
      since more than one dynasty can exist at the same time.
*/

#include <stdio.h>
#include "china_2.h"

struct CHI_DATE_INFO JD0_to_chinese_date (double jd, char *cd_file_name)
{
   int i, num_recs, stop, found, rec_count;
   long jdl, cp, fl;
   FILE *cd_file;
   struct CHI_DATA_REC cd_rec;
   struct CHI_DATE_INFO cdate;

   cdate = make_chinese_date (0, 0, 0, 0, 0, 0);
      
   cd_file = fopen (cd_file_name, "rb");
   
   if (cd_file == NULL)
      return (cdate);
      
   cp = ftell (cd_file);
   fseek (cd_file, 0L, SEEK_END);
   fl = ftell (cd_file);
   fseek (cd_file, cp, SEEK_SET);
   num_recs = (int) (fl / sizeof (cd_rec));
   jdl = (long) jd;
   
   rec_count = 0;
   found = 0;
   stop = 0;      
   
   while (stop == 0)
         {
         fread (&cd_rec, sizeof (cd_rec), 1, cd_file);
         rec_count++;
         
         if ((jdl >= cd_rec.m_tab [0]) && (jdl <= cd_rec.jd_last))
            {
            found = 1;
            stop = 1;
            }
         else
            {
            if (rec_count >= num_recs)
               stop = 1;
            }   
         }
         
   fclose (cd_file);
   
   if (found == 0)
      return (cdate);

   cdate = make_chinese_date (cd_rec.dynasty, cd_rec.emperor, 
                              cd_rec.nien_hao, cd_rec.year, 0, 0);
   
   i = 0;   
   stop = 0;
   
   while (stop == 0)
         {
         if (jdl >= cd_rec.m_tab [i])
            {
            if (i == (cd_rec.num_months - 1))
               {
               stop = 1;
               cdate.month = cd_rec.num_months;
               cdate.day = (int) (jdl - cd_rec.m_tab [i] + 1L);
               }
            else
               i++;
            }
         else
            {
            stop = 1;
            cdate.month = i;
            cdate.day = (int) (jdl - cd_rec.m_tab [i - 1] + 1L);
            }   
         }   
 
   return (cdate);  
}
