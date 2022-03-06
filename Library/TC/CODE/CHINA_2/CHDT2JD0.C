/* chdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a date in the Chinese calendar to the corresponding 
   Julian Day number. 
   
  INPUTS:
  1. cdate, pointer to a CHI_DATE_INFO structure containing the Chinese
     date to be converted to its corresponding Julian day number.
  2. cd_file_name, string, the name of the data file containing
      Chinese dates to use for the application.
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number which
      corresponds to the given Chinese date.
   NOTES:
   1. The routine uses an external file, consisting of records
      formatted as CHI_DATA_REC structures, to perform date
      conversion. Different applications may use different
      files to investigate different time periods or different 
      dynasties. In particular, dynasties which are 'principal'
      dynasties may be explored by using different data files.
   2. This routine returns a value of '0.0' for the following reasons:
      2.1. The input date is invalid.
      2.2. The indicated data file cannot be opened.
      2.3. No record can be found on the indicated file for the given date.
   3. The Chinese-date-to_JD# conversion is a many-to-one problem,
      since more than one dynasty can exist at the same time.     
*/

#include <stdio.h>
#include "china_1.h"

double chinese_date_to_JD0 (struct CHI_DATE_INFO *cdate, char *cd_file_name)
{
   double jd;
   int num_recs, stop, rec_count, found;
   int dyn, emp, nh, yr;
   long jdl, cp, fl;
   FILE *cd_file;
   struct CHI_DATA_REC cd_rec;
   
   cd_file = fopen (cd_file_name, "rb");
   
   if (cd_file == NULL)
      return (0.0);

   cp = ftell (cd_file);
   fseek (cd_file, 0L, SEEK_END);
   fl = ftell (cd_file);
   fseek (cd_file, cp, SEEK_SET);
   num_recs = (int) (fl / sizeof (cd_rec));

   dyn = cdate->dynasty;
   emp = cdate->emperor;
   nh = cdate->nien_hao;
   yr = cdate->year;

   rec_count = 0;
   found = 0;   
   stop = 0;
   
   while (stop == 0)
         {
         fread (&cd_rec, sizeof (cd_rec), 1, cd_file);
         rec_count++;
         
         if (dyn == cd_rec.dynasty)
            {
            if (emp == cd_rec.emperor)
               {
               if (nh == cd_rec.nien_hao)
                  {
                  if (yr == cd_rec.year)
                     {
                     stop = 1;
                     found = 1;
                     }
                  else
                     {
                     if (yr < cd_rec.year)
                        stop = 1;
                     }   
                  }
               else
                  {
                  if (nh < cd_rec.nien_hao)
                     stop = 1;
                  }   
               }
            else
               {
               if (emp < cd_rec.emperor)
                  stop = 1;
               }   
            }
         else
            {
            if (dyn < cd_rec.dynasty)
               stop = 1;
            }   
            
         if (rec_count >= num_recs)
            stop = 1;               
         }

   fclose (cd_file);
   
   if (found == 0)
      return (0.0);
      
   jdl = cd_rec.m_tab [cdate->month - 1];
   jdl += (long) (cdate->day - 1);
   jd = (double) jdl;
   
   return (jd);         
}
