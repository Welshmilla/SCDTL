/* dtlt_144.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Test of a sample application for day-of-observance functions for
   the mythical country of Upper Slobovia. Any resemblance to any
   actual country, living or dead, is entirely coincidental. The test
   demonstrates a method for dealing with the general problem of date
   overlap. 
   
   There are two programs in this test. The first is DTLT_143.C, which 
   produces an unsorted data file of dates, DTLT_143.UST. The second 
   program, this one, reads a file, DTLT_143.SRT, which is assumed to 
   have been sorted by an external sort into ascending order by Julian 
   Day number, and produces a printed report by year.
   
*/
   
#include <stdio.h>

/* Function prototypes */

int read_record (void);
void print_date (void);

/* Global data */

char month [11], name [21];
FILE *stream;
int year, old_year, day;
long jdl;

void main (void)
{
   char *filename = "DTLT_143.SRT";
   int stop;
   
   printf ("Holidays in Upper Slobovia, A.D. 1990 - 2000.\n");

   stream = fopen (filename, "rt");
   
   if (stream == NULL)
      printf ("Cannot open file %s for text read. Abort.\n", filename);
   else
   {
      stop = read_record();
      old_year = year - 1;

      while (stop == 0)
      {
         print_date();
         stop = read_record();
      }

      fclose(stream);
   }

   printf ("\nEnd of Upper Slobovian holiday report.\n");
   
   return;
}

int read_record (void)
{
   int i, status;
      
   status = fscanf (stream, "%10ld %4d %10s %2d %20s",
                    &jdl, &year, month, &day, name);

   if ((status == EOF) || (status == 0))
      return (1);

   for (i = 0; i < 20; i++)
       {
       if (name [i] == '[')
          name [i] = ' ';
       }

   status = fseek (stream, 3L, SEEK_CUR); 

   if (status == 0)
      return (0);
   else
      return (1);
}

void print_date (void)
{
   void print_year_header (int year);
   
   if (year > old_year)
      {
      print_year_header (year);
      old_year = year;
      }

   printf ("%20s   %4d   %10s   %3d\n", name, year, month, day);
           
   return;        
}

void print_year_header (int year)
{
   printf ("\n             Year - %4d\n", year);
   printf ("      Name             Year     Month      Day\n");
   printf ("--------------------   ----   ----------   ---\n\n");
   
   return;
}
