/* china_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Standard C date/time library header file containing the definitions
   and data structures for applications involving the Chinese calendar 
   system.
   
   The header files in this series are:
   
   1. "china_1.h", definitions and data structures.
   2. "china_2.h", prototypes for basic functions.
   
*/

#ifndef __CHINA_1_H
#define __CHINA_1_H

/*
   1. Data structures. SCDTL defines two data structures for the Chinese 
      calendar. These are:
   
      1. 1. The CHI_DATE_INFO structure, which contains information
      about a specific date, expressed using the format of the 
      traditional Chinese calendar. 
      
      The SCDTL system treats the four identifiers of 'year' as a sequence
      of descending units. This rule is not strictly true, but produces a
      workable and simple system for which the exceptions are well known
      and easily isolated. These exceptions are discussed in the SCDTL
      book text. The order of units, from largest to smallest, is:
      
         1.1.1. dynasty
         1.1.2. emperor
         1.1.3. 'nien hao' (regnal period)
         1.1.4. year
         1.1.5. month
         1.1.6. day
      
      A date in the Chinese calendar is therefore expressed as a
      series of 'units', but the number of units required to express
      a 'year' is 4, since the Chinese employed the concept of
      regnal years, rather than a linear numerical year count extending
      across the reigns of different rulers.
   
      1. 2. The CHI_DATA_REC structure, which contains information about
      one entire year, in a format which carries all information
      about the year and allows the reconstruction of necessary details.

      This structure is intended to define a record for the purpose
      of external storage of large numbers of Chinese dates, organized
      by historical periods. 
      
      This structure identifies the year by dynasty, emperor, 'nien hao'
      and year. It carries the information about the year in the form
      of a table, which contains the Julian Day numbers of the first 
      day of every month for the year. Two auxiliary variables define
      the number of months in the year and the Julian Day number of the
      last day of the year.
   
   2. Standard indices. Both structures use a system of standard indices 
      defined for, and by, SCDTL for the Chinese calendar. These indices 
      establish a number for each unit of dynasty, emperor within dynasty, 
      'nien hao' for emperor and year within 'nien hao'. A set of utility 
      functions defines the indices. These indices are not considered
      'standard' outside of the SCDTL system at the time of writing.
   
   3. Details of units. The unit 'dynasty' includes the 'clan' of earlier 
      periods. For the unit 'emperor', the SCDTL indices reflect the more 
      common 'title' name, which is the shortened form of the title by 
      which the ruler was posthumously canonized. The personal and family 
      name of the emperor, the 'hsing-ming', is not included. 
      
      The unit 'nien-hao' is the title of the reign, or name given to 
      the reign period. These first appear with the reign of Wu Ti, of 
      the Western Han, in 140 B.C., and were abolished with the 
      establishment of the Republic, in A.D. 1912. 
      
      A ruler could declare a new reign for several different reasons, so 
      a year may actually have two reign names associated with it. Only 
      the one in place at the beginning of the year is considered for the 
      indices, so this data field should be considered the 'reign name 
      current at the beginning of the year'.
      
      The unit 'year' is the sequential number of the year of the reign 
      period. In the SCDTL system, each 'nien hao' begins with year '1'.
      Historically, however, there are a handful of exceptions, which are
      discussed in the SCDTL book text.
      
   4. Organization of the file record. The monthly table, or 'm_tab', is 
      an array of 15 'type long' items. The array contains the 12, or 13, 
      Julian Day numbers, expressed as 'type long', which correspond to 
      the first of each Chinese month during the year. The first of the 
      month is a new moon. This array is easily the most important part 
      of the record for historical purposes. 
     
      Virtually all records have either 12 or 13 entries, since a lunar 
      calendar will have either 12 or 13 new moons per solar year. There 
      are, however, a few instances in which the definition of the beginning 
      of the new year introduced a few records containing fewer or more new 
      moons. These are:
       
      4.1. Year 104 B.C., The emperor Wu Ti of the Western Han changed the
      beginning of the year from a new moon before the winter solstice 
      to the second new moon after the winter solstice. The result is 
      a 'long' year of 442 days and 15 new moons.
       
      4.2. The T'ang dynasty ended in A.D. 689, after a very short reign
      of less than a year, and a 'short year' of 325 days and 11 new
      moons resulted.
          
      4.3. The Chou dynasty, which followed the T'ang in A.D. 690, reverted
      to the 'old' system of year beginnings for several years. The
      'new' system introduced by Wu Ti was again adopted in A.D. 700,
      resulting in another 'long' year of 444 days, and 15 new moons.
   
   5. Derivative information. The Chinese calendar makes use of certain 
   other information to identify years and days as well. This information 
   frequently appears in concordances, but is considered redundant in 
   SCDTL, since it can be derived from the given information in the 
   following ways:
       
   5.1. Celestial Stem and Earthly Branch of the year is calculated from 
       the Western year, which is calculated from Julian Day number.
          
   5.2. Celestial Stem and Earthly Branch of the first day of each month 
        is calculated from the Julian Day number for the day. The Stem
        and Branch is therefore calculated for any day by calculating
        the Julian Day number for the day and applying the same simple
        formula.
          
   5.3. The Julian, Islamic, pre-Republican or other calendar year is 
        calculated from the Julian Day number.
       
   5.4. The length of the year in days is calculated from the Julian Day 
        number of the first new moon of the year and the last Julian
        Day number for the year.
*/

struct CHI_DATE_INFO
{
   int dynasty;
   int emperor;
   int nien_hao;
   int year;
   int month;
   int day;
};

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

#endif
