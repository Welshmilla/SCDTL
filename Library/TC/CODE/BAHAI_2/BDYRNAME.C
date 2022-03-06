/* bdyrname.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   In the Badi calendar, from which the Baha'i calendar is derived, years
   are grouped into 19-year cycles called 'Vahid'. Each year within a 
   'Vahid' has an Arabic name. The nomenclature has not been specifically 
   excluded from the Baha'i calendar, but it is not in common use.
   
   INPUTS:
   1. year, type int, the year number in the 19-year cycle of the 'Vahid'.
      Valid values are 1 through 19.
      
   OUTPUTS:
   1. Returned by routine, string containing the name of the year within
      the 'Vahid'.
      
   NOTES:
   1. For input years outside the valid range of 1 through 19, the routine
      returns NULL. No other validation is performed, and no warning is
      issued in this case.
      
   2. An area assigned to receive the output of this routine should 
      consist of sufficient length to contain the largest string which
      can be returned. This length is 7 characters, including the 
      terminating null.
      
   3. The names are given as ASCII characters, without any orthorgraphic
      marks.
      
   4. Information is from "The Baha'i World", volume xviii, page 601,
      Baha'i World Centre, Haifa, Israel, 1986, provided by Dr. Robert H.
      Stockman of the Baha'i National Center, Evanston, IL. The list
      is:
      
      Year   Arabic Name   English Translation
      ----   -----------   -------------------
       1     Alif          A
       2     Ba'           B
       3     Ab            Father
       4     Dal           D
       5     Bab           Gate
       6     Vav           V
       7     Abad          Eternity
       8     Jad           Generosity
       9     Baha          Splendor
      10     Hubb          Love
      11     Bahhaj        Delightful
      12     Javab         Answer
      13     Ahad          Single
      14     Vahhab        Bountiful
      15     Vidad         Affection
      16     Badi'         Beginning
      17     Bahi          Luminous
      18     Abha          Most Luminous
      19     Vahid         Unity
      
*/

#include <stdio.h>

char *badi_year_name (int year)
{
   char *tab [19] = {"Alif", "Ba'", "Ab", "Dal", "Bab", "Vav", "Abad",
                     "Jad", "Baha", "Hubb", "Bahhaj", "Javab", "Ahad",
                     "Vahhab", "Vidad", "Badi'", "Bahi", "Abha", "Vahid"};
   
   if ((year < 1) || (year > 19))
      return (NULL);
      
   return (tab [year - 1]);   
}
