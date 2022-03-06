/* maya_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Definitions and data structures for Maya calendar applications.
   
   Header files in this series are:
   
   1. "maya_1.h", definitions and data structures.
   2. "maya_2.h", basic function prototypes.
   3. "maya_3.h", global data for main application programs only.
*/

#ifndef __MAYA_1_H
#define __MAYA_1_H

/* Definitions of the various moduli used in Maya date calculations. */

#define MOD_13 13
#define MOD_19 19
#define MOD_20 20
#define MOD_260 260
#define MOD_365 365

/* 
   Definition of the offset which establishes the correlation between
   Maya dates and Western calendar dates.
   
   There are several different correlations which have been advanced. 
   The best one is probably the Thompson correlation, which results in
   an offset value of 584283.
   
   Even texts which purport to use the Thompson correlation do so with
   a variety of offset values. Michael Coe, in "The Maya", states (p59)
   that Stela 2, Chiapa de Corzo contains the date 7.16.3.2.13 6 Ben,
   and that this date corresponds to 9 December 36 B.C. He also
   correlates (pp 83-4) a Long Count of 9.1.1.10.10 to "March 18, 457".
   Both of these correlations result in an offset of 584284, which
   to this author's knowledge, has never been advanced by Thompson.
   In the same text, Coe claims (p 149) that "the Thompson correlation"
   implies that the present universe will be annihilated on 24 December
   2011, "when the Great Cycle of the Long Count reaches completion".
   The count of 13.0.0.0.0, set equivalent to 24 December 2011,
   however, results in an offset value of 583920. 
   
   Thompson himself has advanced different offset values. In his
   "Maya Hieroglyphic Writing", page 305, Thompson notes that, "my
   original Ahau equation of 584,285 must be reduced to 584,283", in
   reference to his earlier work of 1935.
   
   Thompson discusses other correlations, including ones by Makemson 
   (offset 489138), Escalona Ramos (offset 679108) and Weitzel (offset 
   774078). 
   
   O.L. Harvey, in his "Calendar Conversions by way of the Julian Day
   Number", page 9, uses the 584285 'benchmark', and mentions an
   alternate of 584284, plus or minus 1, credited to a 'W. A. Schocken',
   although no bibliographical citation is offered.
   
   Morley, in "An Introduction to the Study of the Maya Hieroglyphs",
   page 2, states in a footnote that, "There are at least six other 
   systems of correlation", in addition to his own, and observes that,
   "no two of these agree". The footnote mentions Bowditch (1901),
   Seler (1902-8), Goodman (1905) and Pio Perez (1843), but does not
   define an offset for his own, or any of these other, systems.

   To change the correlation between Maya and Western dates in this
   system, simply alter the value of JD_OFFSET below. The value should
   retain the 'L' suffix, since it is treated as a 'type long' for the
   purposes of calculation. The default issued with the original SCDTL
   system is the Thompson correlation of 584283, which is the offset 
   value which best fits the known facts at the time of writing.
*/   

#define JD_OFFSET 584283L

/* 
   Sacred Calendar (SC) date. The SC consists of 260 days, each of which
   is identified by a particular combination of a day number, from 1 to 13,
   and a day name, of which there were 20. The variable 'index' is the index
   for the names.
*/

struct SC_DATE
{
   int day;   
   int index;   
};

/*
   Calendar Round (CR) date. This is the 'linear' portion of the Maya
   calendrical system. The complete date consists of an indication
   of the total number of days elapsed since an arbitrary 'beginning of
   the world' date - '4 Ahau 8 Cumhu'. This is recorded using a system
   of 5 scaled units, which have the following values:
   
   Unit   Value in prior units   Value in unit days
   ----   --------------------   ------------------
   
   kin    None                   1 (= 1 unit day)
   uinal  20 kin                 20
   tun    18 uinal               360
   katun  20 tun                 7200
   cycle  20 katun               144000

   These dates are typically written (in English) in left-to-right
   order, cycles to the left, separated by periods. As an example,
   Stela M at Copan contains an inscription interpreted by Morley 
   (page 175) as '9.16.5.0.0', or 1,413,000 days.
      
*/

struct CR_DATE
{
   int kin;
   int uinal;
   int tun;
   int katun;
   int cycle;
};

/*
   The 'haab' is the solar year of 365 days. It consists of 18 uinals
   of 20 days and one last uinal of 5 days, totaling 365 days. This
   structure contains the variables to indicate the day index, and the
   uinal index. Days are numbered from 0 to 19 in the Maya system. The
   uinals are indexed from 1 to 19, with 19 representing the last uinal
   of 5 days.
*/

struct HAAB_DATE
{
   int day;
   int uinal;
};

/* 
   This structure represents a date within the Calendar Round, using
   the pair of dates - one for the Sacred Calendar of 260 days, and one
   for the Solar Year of 365 days. There are a total of 18,980 possible
   combinations of the two.
*/

struct COMBO_DATE
{
   struct SC_DATE sc;
   struct HAAB_DATE ha;
};

/*
   This structure represents a complete Maya date, including the necessary
   but only implied beginning date, which is usually '4 Ahau 8 Cumhu' on
   existing inscriptions, but could be another date. Normal inscription
   dates record the count and the 'terminal date' which results from adding
   the elapsed day count to the beginning date. 
   
   An analogy to this convention can be imagined if our calendar only 
   recorded the years 0 thru 99 within a given century (like the 52-year
   Calendar Round) and thus required another linear count, like the Julian
   Day number, to indicate the elapsed number of days from some arbitrary 
   date in the past, to extend the range beyond one century, giving a date
   like '2,448,988 December 31 92' as an arbitrary example.
*/

struct MAYA_DATE
{
   struct COMBO_DATE beg;
   struct CR_DATE cnt;
   struct COMBO_DATE end;
};

#endif
