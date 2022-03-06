/* dtlt_062.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test program for Maya calendar system utility functions.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "maya_2.h"
#include "maya_3.h"

void main (void)
{
   char buff [10];
   int i;
   long sum;
   struct CR_DATE cr;
   struct HAAB_DATE hd;
   struct SC_DATE sc;
   
   printf ("Tests of Maya calendar utility routines.\n\n");
   printf ("1. Test of integer to SC_DATE routine.\n");
   printf ("          - SC_DATE -\n");
   printf ("Integer   Day   Index\n");
   printf ("-------   ---   -----\n\n");
   
   for (i = 0; i < 262; i++)
       {
       sc = int_to_sc_date (i);
       printf ("   %3d     %2d     %2d\n", i, sc.day, sc.index);
       }

   printf ("\n2. Test of CR_DATE-long conversion routines.\n");
   printf ("    Long     Cyc   Kat   Tun   Uin   Day\n");
   printf ("----------   ---   ---   ---   ---   ---\n\n");
   
   for (sum = 1703870L; sum < 1703891L; sum++)
       {
       cr = long_to_cr_date (sum);
       printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
               sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);
       }
       
   printf ("\n");
   
   cr = make_cr_date (0, 0, 0, 0, 0);
   sum = cr_date_to_long (&cr);
   printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
           sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);

   cr = make_cr_date (0, 0, 0, 0, 1);
   sum = cr_date_to_long (&cr);
   printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
           sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);

   cr = make_cr_date (0, 0, 0, 1, 0);
   sum = cr_date_to_long (&cr);
   printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
           sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);

   cr = make_cr_date (0, 0, 1, 0, 0);
   sum = cr_date_to_long (&cr);
   printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
           sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);

   cr = make_cr_date (0, 1, 0, 0, 0);
   sum = cr_date_to_long (&cr);
   printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
           sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);

   cr = make_cr_date (1, 0, 0, 0, 0);
   sum = cr_date_to_long (&cr);
   printf ("%10ld   %3d   %3d   %3d   %3d   %3d\n", 
           sum, cr.cycle, cr.katun, cr.tun, cr.uinal, cr.kin);
               
   printf ("\n3. Test of CR sum normalization.\n");
   printf ("   Long      Normalized\n");
   printf ("----------   ----------\n\n");
   
   for (sum = -5L; sum < 6L; sum++)
       {
       i = normalize_cr_sum (sum);
       printf ("%10ld      %5d\n", sum, i);
       }
       
   for (sum = 18975L; sum < 18986L; sum++)
       {
       i = normalize_cr_sum (sum);
       printf ("%10ld      %5d\n", sum, i);
       }    
        
   for (sum = 94895L; sum < 94906L; sum++)
       {
       i = normalize_cr_sum (sum);
       printf ("%10ld      %5d\n", sum, i);
       }     
        
   for (sum = 2467395L; sum < 2467406L; sum++)
       {
       i = normalize_cr_sum (sum);
       printf ("%10ld      %5d\n", sum, i);
       }     

   printf ("\n4. Test of haab date.\n");
   printf ("Integer   Uinal   Day   Uinal Name\n");
   printf ("-------   -----   ---   ----------\n\n");
   
   for (i = -5; i < 371; i++)
       {
       hd = int_to_haab_date (i);
       uinal_name (hd.uinal, buff);
       printf ("%7d   %5d   %3d   %10s\n", i, hd.uinal, hd.day, buff);
       }
       
   printf ("\n");

   for (hd.uinal = 1; hd.uinal < 20; hd.uinal++)
       {
       for (hd.day = 0; hd.day < 20; hd.day++)
           {
           i = haab_date_to_int (&hd);
           uinal_name (hd.uinal, buff);
           printf ("%7d   %5d   %3d   %10s\n", i, hd.uinal, hd.day, buff);
           }
       }   
   
   printf ("\nEnd of Maya utility function tests.\n");
     
   return;
}
