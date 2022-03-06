/* chdatgen.c

   Utility program in the SCDTL series for the Chinese calendar.
   
   This program reads an ASCII text file containing data for Chinese
   dates in a prescribed format, and outputs a binary file which contains
   the information in a slightly different form.

   The program accepts input and output file names as command-line
   parameters. 

   The input file is ASCII text. Each record is one line of 147 characters,
   with fixed-column formats. Each record represents one Chinese year. 
   Field separators are spaces. Each line is terminated by a CR/LF pair. 
   The input file is terminated by an EOF. Record format is as follows:
   
   Field name        Columns
   --------------  ----------
   dynasty #         1 -   2
   emperor #         5 -   6
   nien hao #        9 -  10
   regnal year #    12 -  14 
   # of months      18 -  19
   mtab [0]         23 -  29
   mtab [1]         31 -  37
   mtab [2]         39 -  45
   mtab [3]         47 -  53
   mtab [4]         55 -  61
   mtab [5]         63 -  69
   mtab [6]         71 -  77
   mtab [7]         79 -  85
   mtab [8]         87 -  93
   mtab [9]         95 - 101
   mtab [10]       103 - 109
   mtab [11]       111 - 117
   mtab [12]       119 - 125
   mtab [13]       127 - 133
   mtab [14]       135 - 141 
   year length     143 - 145
   CR              146 - 146
   LF              147 - 147
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct CHI_DATA_REC
{
   int dynasty;
   int emperor;
   int nien_hao;
   int year;
   int num_months;
   long m_tab [15];
   long jd_last;
};

void main (int argc, char *argv [])
{
   FILE *in_file, *out_file;
   int year_length, rec_count, status;
   long diff;
   struct CHI_DATA_REC cd_rec;

   if (argc != 3)
      {
      printf ("Call format is : CHDATGEN <in_file_name> <out_file_name>\n");
      return;
      }

   in_file = fopen (argv [1], "r");
   
   if (in_file == NULL)
      {
      printf ("Cannot open input file %s for text read.\n", argv [1]);
      return;
      }
      
   out_file = fopen (argv [2], "wb");
   
   if (out_file == NULL)
      {
      printf ("Cannot open output file %s for binary write.\n", argv [2]);
      fclose (in_file);        
      return;
      }   

   rec_count = 0;
   status = 1;
   
   while ((status != 0) && (status != EOF))
         {
         status = fscanf (in_file,
         "%2d  %2d  %2d %3d   %2d   %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %7ld %3d\n",
         &cd_rec.dynasty, &cd_rec.emperor, &cd_rec.nien_hao, &cd_rec.year,
         &cd_rec.num_months, &cd_rec.m_tab [0], &cd_rec.m_tab [1],
         &cd_rec.m_tab [2], &cd_rec.m_tab [3], &cd_rec.m_tab [4],
         &cd_rec.m_tab [5], &cd_rec.m_tab [6], &cd_rec.m_tab [7],
         &cd_rec.m_tab [8], &cd_rec.m_tab [9], &cd_rec.m_tab [10],
         &cd_rec.m_tab [11], &cd_rec.m_tab [12], &cd_rec.m_tab [13],
         &cd_rec.m_tab [14], &year_length);

         if ((status != 0) && (status != EOF))
            {
            diff = cd_rec.m_tab [cd_rec.num_months - 1] - cd_rec.m_tab [0];
            diff = (long) year_length - diff;
            cd_rec.jd_last = cd_rec.m_tab [cd_rec.num_months - 1] + diff - 1L;
   
            fwrite (&cd_rec, sizeof (cd_rec), 1, out_file);
            rec_count++;
            }
         }
   
   fclose (in_file);
   fclose (out_file);
   
   printf ("\nRecords written : %d\n", rec_count);
   
   return;
}
