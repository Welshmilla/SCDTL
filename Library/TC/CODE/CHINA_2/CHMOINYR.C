/* chmoinyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of months for a given year in the
   Chinese calendar.
   
   INPUTS:
   1. d, type int, standard dynasty index for Chinese calendar. Valid
      values are 1 through 35.
   2. e, type int, standard emperor index for Chinese calendar. Valid
      values depend upon dynasty index.
   3. n, type int, standard 'nien hao' index for Chinese calendar. 
      Valid values depend upon dynasty and emperor indices.
   4. y, type int, standard year index for Chinese calendar. Valid
      values depend upon dynasty, emperor and 'nien hao' indices.
   5. cd_file_name, string, the name of the data file which contains
      Chinese dates in SCDTL format, being used for the current 
      application.
   OUTPUTS:
   1. Returned by routine, the number of months in the specified year.
   NOTES:
   1. The units of dyansty, emperor, 'nien hao' and year are treated
      as time units of descending order. Since all units are functions
      of historical record, the validity of a given value depends upon
      the values of higher units, and the historical (or accepted) data.
      
   2. The Chinese year normally contains either 12 or 13 months, since
      the calendar is essentially lunar. There are a handful of historical
      exceptions to this rule, which concern political issues, not 
      astronomical ones. The maximum number of months in one year is 15, 
      the minimum is 11.
  
   3. The number of months given by this routine is the number of actual
      counting months recorded in the year. The Chinese also maintained
      a record of formal 'astronomical' months, which are useless for 
      counting purposes, since intercalary months were ignored.
      
   4. The file name submitted to this routine can be the name of any
      file which consists of a series of CHI_DATA_REC records in 
      standard chronological order. See the header file "china_1.h"
      for details regarding the format. Different applications can
      study different dynasties and time periods by varying the file
      submitted. The file must be consistent in its contents with
      the functions in the Chinese calendar series.
  
   5. The value returned by the routine is the value contained in
      the field 'num_months' in the CHI_DATA_REC record. This value
      contains the number of actual months in the year specified
      by the units dynasty-emperor-nien_hao-year.
      
   6. The routine returns a value of '0' under three conditions:
   
      6.1. Invalid inputs of d, e, n or y.
      6.2. The specified data file cannot be opened.
      6.2. A record matching the specified values of d, e, n and y
           cannot be found in the specified data file.
*/

#include <stdio.h>
#include "china_2.h"

int chinese_months_in_year (int d, int e, int n, int y, char *cd_file_name)
{
   int num_recs, stop, rec_count, found;
   long cp, fl;
   FILE *cd_file;
   struct CHI_DATA_REC cd_rec;
  
   if (!valid_year_chinese (d, e, n, y))
      return (0);
   
   cd_file = fopen (cd_file_name, "rb");
   
   if (cd_file == NULL)
      return (0);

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
      return (0);      
      
   return (cd_rec.num_months);
}
