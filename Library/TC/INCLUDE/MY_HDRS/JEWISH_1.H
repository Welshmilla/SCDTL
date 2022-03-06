/* jewish_1.h

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Header file for Jewish calendar system applications, containing
   definitions and data structures.
   
   Header files in this series are:
   
   1. "jewish_1.h", definitions and data structures.
   1. "jewish_2.h", basic function prototypes.
   2. "jewish_3.h", function prototypes for special dates.
   
*/

#ifndef __JEWISH_1_H
#define __JEWISH_1_H

/* 
   The LUNATION structure serves a specific purpose. It is used to 
   accumulate elapsed times for the calculation of Moladoth Tishri
   and Rosh Hoshanah. The major unit of interest in these calculations
   is the 'days' unit. The 'weeks' unit is typically discarded, and
   no other higher unit is of interest.
   
   The Jewish calendar recognizes the following units. The values 
   allowed for each unit in normalized form are:
   
   1. There are 76 'regaim' in one 'helek'. The term 'regaim' is 
      translated as 'moments' by Spier (1952), 'The Comprehensive
      Hebrew Calendar', page 217. One moment is equal to 5/114 seconds. 
      This unit is not generally used in date calculations, and does 
      not appear in the LUNATION structure. Burnaby ('Elements of the
      Jewish and Muhammadan Calendars', London, George Bell & Sons,
      1901), gives the singular as 'rega' (page 22).
   
   2. There are 1080 halakim (singular 'helek') in one hour. Thus, one
      helek is equal to 3 1/3 seconds. Because of the exact nature of
      the calculations, it is necessary to perform the calculations
      using integer halakim, rather than converting them to floating 
      point seconds. Burnaby indicates that these units, 'Chalakim', 
      are those called 'Ostenta', or 'Scrupulae' by Scaliger.
      
   3. There are 24 hours in one day. The day begins at 6.p.m., which is
      called hour 0, or hour 24. The hour 7 p.m. is hour 1, and so on. 
      Midnight is hour 6, noon is hour 18. This rule has the consequence
      that events which take place between sunset and midnight belong to
      the preceding 'civil' calendar day, but to the following Jewish
      calendar day.
   
   4. There are 7 days in one week. The day is the unit which is of most
      interest in most applications, since the day of the week on which
      the Molad falls, and the day of the week on which Rosh Hashanah
      falls are the main objects of interest in the first steps of Jewish
      calendar calculation.
   
   5. There are 4 weeks in one month. The week is the largest unit which
      is normally accumulated in calculations of the Molad (conjunction,
      or new moon), and in application of the rules of postponement, the
      'dehiyyot', in determining the actual date of Tishri 1, or Rosh 
      Hashanah.
  
   6. Months may simply be accumulated. Each month consists of 28 days,
      since it is 4 weeks of 7 days. The month is often omitted altogether,
      with the week being used as the highest unit for accumulation. Spier,
      in fact, claims that the week is 'the largest invariable unit of the
      calendar' (page 217), and gives constants in terms of days, hours and
      halakim only. The month does not appear in the LUNATION structure.
*/
   
struct LUNATION
{
   int weeks;
   int days;
   int hours;
   int halakim;
};

/*
   The LONG_LUNA structure is similar to the LUNATION structure, but
   differs in two ways:
   
   1. It carries the 'months' unit, as the highest unit.
   2. Its units are type long, not type int.
   
   These changes allow the LONG_LUNA to be used in applications which
   require the correct accumulation of all units of time, without loss.
   The LONG_LUNA is used typically for the purpose of converting a 
   date in the Jewish calendar system to a Julian Day number, which 
   requires the retention of a full count of all relevant units, whereas
   the LUNATION structure is typically used to obtain a 'day of the week'
   value in calculating the Molad Tishri, and thus involves a discard of 
   units higher than days.
*/

struct LONG_LUNA
{
   long months;
   long weeks;
   long days;
   long hours;
   long halakim;
};

/*
   The following constants are defined for use with the Jewish calendar,
   as helps in identifying the 'day of the week' represented in the
   LUNATION structure. The lunation specifically relates certain values
   of the 'days' units to certain days of the week.
   
   The days of the week are not given names in the Jewish calendar, 
   except the seventh day, which is called 'Sabbath'. The rest are simply
   numbered, from 1 to 6. The names are therefore the names for the days
   of the week in the corresponding Western calendar usage.

   NOTE that the day of the week index represented by this correspondence
   is NOT the same as that used by the SCDTL system for Western day of the
   week. In the Western system used, day 0 is Sunday. 
   
   NOTE that the days of the week DO match in the calendars. 'Sunday' in
   the Western calendar is 'Sunday' (day 1) in the Jewish calendar.   
*/

#define JEWISH_SABBATH 0
#define JEWISH_SUNDAY 1
#define JEWISH_MONDAY 2
#define JEWISH_TUESDAY 3
#define JEWISH_WEDNESDAY 4
#define JEWISH_THURSDAY 5
#define JEWISH_FRIDAY 6

#endif
