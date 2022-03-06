Attribute VB_Name = "SCDTL"
' ------------------------------------------------------------------------
'
'    SCDTL.BAS -- Standard C Date Time API Declarations for Visual Basic
'
'  This file contains the Const, Type, and Declare statements for
'  the Standard C Date Time Library.
'
' ------------------------------------------------------------------------

' Type definitions

Type TIME_INFO
   hours As Long
   minutes As Long
   seconds As Long
End Type

Type DATE_INFO
   year As Long
   month As Long
   day As Long
End Type

Type TIME_12
   hours As Long
   minutes As Long
   seconds As Long
   AmPm As Byte
End Type

Public Const ZERO_ON = 1
Public Const ZERO_OFF = 0

Public Const YEAR_ALL = 1
Public Const YEAR_2 = 0

Public Const BCAD_ON = 1
Public Const BCAD_OFF = 0

' Definitions used with day-of-the-week applications.
Public Const DOW_SUNDAY = 0
Public Const DOW_MONDAY = 1
Public Const DOW_TUESDAY = 2
Public Const DOW_WEDNESDAY = 3
Public Const DOW_THURSDAY = 4
Public Const DOW_FRIDAY = 5
Public Const DOW_SATURDAY = 6

' Definitions used with calendar applications. */
Public Const MONTH_JANUARY = 1
Public Const MONTH_FEBRUARY = 2
Public Const MONTH_MARCH = 3
Public Const MONTH_APRIL = 4
Public Const MONTH_MAY = 5
Public Const MONTH_JUNE = 6
Public Const MONTH_JULY = 7
Public Const MONTH_AUGUST = 8
Public Const MONTH_SEPTEMBER = 9
Public Const MONTH_OCTOBER = 10
Public Const MONTH_NOVEMBER = 11
Public Const MONTH_DECEMBER = 12


' Function declarations

Declare Function ArabicToRoman_2 Lib "SCDTL" Alias "arabic_to_roman_2" (ByVal n As Long, ByVal s As String) As Long
Declare Function DateAndTimeToJD Lib "SCDTL" Alias "date_and_time_to_JD" (d As DATE_INFO, t As TIME_INFO) As Double
Declare Function DateNDaysAfterDate Lib "SCDTL" Alias "date_N_days_after_date" (ByVal n As Double, d As DATE_INFO) As DATE_INFO
Declare Function DateNDaysBeforeDate Lib "SCDTL" Alias "date_N_days_before_date" (ByVal n As Double, d As DATE_INFO) As DATE_INFO
Declare Function DateToJD0 Lib "SCDTL" Alias "date_to_JD0" (d As DATE_INFO) As Double
Declare Function DaysBetweenDates Lib "SCDTL" Alias "days_between_dates" (d1 As DATE_INFO, d2 As DATE_INFO) As Double
Declare Function DaysInMonth Lib "SCDTL" Alias "days_in_month" (ByVal month_index As Long) As Long
Declare Function DaysInMonthForYear Lib "SCDTL" Alias "days_in_month_for_year" (ByVal year As Long, ByVal month As Long) As Long
Declare Function DaysSinceDate Lib "SCDTL" Alias "days_since_date" (d As DATE_INFO) As Double
Declare Function DaysUntilDate Lib "SCDTL" Alias "days_until_date" (d As DATE_INFO) As Double
Declare Function DayOfWeekIndex Lib "SCDTL" Alias "day_of_week_index" (d As DATE_INFO) As Long
Declare Function DayOfWeekIndexJD0 Lib "SCDTL" Alias "day_of_week_index_JD0" (ByVal jd As Double) As Long
Declare Function DayOfWeekAbbreviation_2 Lib "SCDTL" Alias "day_of_week_abbreviation_2" (ByVal day_index As Long, ByVal dow_abbr As String) As Long
Declare Function DayOfWeekName_2 Lib "SCDTL" Alias "day_of_week_name_2" (ByVal day_index As Long, ByVal dow_name As String) As Long
Declare Function FormatDateAlphaDMY_2 Lib "SCDTL" Alias "format_date_alpha_DMY_2" (d As DATE_INFO, ByVal bcad_ind As Long, ByVal s As String) As Long
Declare Function FormatDateAlphaMDY_2 Lib "SCDTL" Alias "format_date_alpha_MDY_2" (d As DATE_INFO, ByVal bcad_ind As Long, ByVal s As String) As Long
Declare Function FormatDateAlphaYMD_2 Lib "SCDTL" Alias "format_date_alpha_YMD_2" (d As DATE_INFO, ByVal bcad_ind As Long, ByVal s As String) As Long
Declare Function FormatDateMilitary_2 Lib "SCDTL" Alias "format_date_military_2" (d As DATE_INFO, ByVal s As String) As Long
Declare Function FormatDateNumericDMY_2 Lib "SCDTL" Alias "format_date_numeric_DMY_2" (d As DATE_INFO, ByVal leading_zeroes As Long, ByVal complete_year As Long, ByVal sep As Byte, ByVal s As String) As Long
Declare Function FormatDateNumericMDY_2 Lib "SCDTL" Alias "format_date_numeric_MDY_2" (d As DATE_INFO, ByVal leading_zeroes As Long, ByVal complete_year As Long, ByVal sep As Byte, ByVal s As String) As Long
Declare Function FormatDateNumericYMD_2 Lib "SCDTL" Alias "format_date_numeric_YMD_2" (d As DATE_INFO, ByVal leading_zeroes As Long, ByVal complete_year As Long, ByVal sep As Byte, ByVal s As String) As Long
Declare Function FormatTime12_2 Lib "SCDTL" Alias "format_time_12_2" (t As TIME_INFO, ByVal sep As Byte, ByVal s As String) As Long
Declare Function FormatTime24_2 Lib "SCDTL" Alias "format_time_24_2" (t As TIME_INFO, ByVal sep As Byte, ByVal s As String) As Long
Declare Function FractionToTime Lib "SCDTL" Alias "fraction_to_time" (ByVal frac As Double) As TIME_INFO
Declare Function GregorianLeapYear Lib "SCDTL" Alias "gregorian_leap_year" (ByVal year As Long) As Long
Declare Function HoursDecimalToTime Lib "SCDTL" Alias "hours_decimal_to_time" (ByVal x As Double) As TIME_INFO
Declare Function IsDayOfWeek Lib "SCDTL" Alias "is_day_of_week" (d As DATE_INFO, ByVal dow_index As Long) As Long
Declare Function JD0ToDate Lib "SCDTL" Alias "JD0_to_date" (ByVal jd As Double) As DATE_INFO
Declare Function JD0ToGregorian Lib "SCDTL" Alias "JD0_to_gregorian" (ByVal jd As Double) As DATE_INFO
Declare Function JD0ToJulian Lib "SCDTL" Alias "JD0_to_julian" (ByVal jd As Double) As DATE_INFO
Declare Function JD0DatePart Lib "SCDTL" Alias "JD_date_part" (ByVal jd As Double) As Double
Declare Function JD0TimePart Lib "SCDTL" Alias "JD_time_part" (ByVal jd As Double) As Double
Declare Function JulianLeapYear Lib "SCDTL" Alias "julian_leap_year" (ByVal year As Long) As Long
Declare Function LongMod Lib "SCDTL" Alias "long_mod" (ByVal n As Long, ByVal modulus As Long) As Long
Declare Function MakeDate Lib "SCDTL" Alias "make_date" (ByVal year As Long, ByVal month As Long, ByVal day As Long) As DATE_INFO
Declare Function MakeTime Lib "SCDTL" Alias "make_time" (ByVal hours As Long, ByVal minutes As Long, ByVal seconds As Long) As TIME_INFO
Declare Function MonthName_2 Lib "SCDTL" Alias "month_name_2" (ByVal month_index As Long, ByVal month_name As String) As Long
Declare Function MonthNameMilitary_2 Lib "SCDTL" Alias "month_name_military_2" (ByVal month_index As Long, ByVal month_name As String) As Long
Declare Function MonthType Lib "SCDTL" Alias "month_type" (ByVal year As Long, ByVal month As Long) As Long
Declare Function Time12To24 Lib "SCDTL" Alias "time_12_to_24" (t12 As TIME_12) As TIME_INFO
Declare Function Time24To12 Lib "SCDTL" Alias "time_24_to_12" (t As TIME_INFO) As TIME_12
Declare Function TimeToFraction Lib "SCDTL" Alias "time_to_fraction" (t As TIME_INFO) As Double
Declare Function TimeToHoursDecimal Lib "SCDTL" Alias "time_to_hours_decimal" (t As TIME_INFO) As Double
Declare Function ValidDateGregorian Lib "SCDTL" Alias "valid_date_gregorian" (d As DATE_INFO) As Long
Declare Function ValidDateJulian Lib "SCDTL" Alias "valid_date_julian" (d As DATE_INFO) As Long
Declare Function ValidTime24 Lib "SCDTL" Alias "valid_time_24" (t As TIME_INFO) As Long
Declare Function YearToJan0JDO Lib "SCDTL" Alias "year_to_jan_0_JD0" (ByVal year As Long) As Double
Declare Function YearType Lib "SCDTL" Alias "year_type" (ByVal year As Long) As Long

'Windows system date and time functions
Declare Function SetSystemDate Lib "SCDTL" Alias "set_system_date" (d As DATE_INFO) As Long
Declare Function SetSystemTime Lib "SCDTL" Alias "set_system_time" (d As TIME_INFO) As Long
Declare Function GetSystemDate Lib "SCDTL" Alias "get_system_date" () As DATE_INFO
Declare Function GetSystemTime Lib "SCDTL" Alias "get_system_time" () As TIME_INFO

'prototypes of functions related to days of observance (scdtl_4.h)
'Declare Function AgeInYears Lib "SCDTL" Alias "age_in_years" (date1 As DATE_INFO, date2 As DATE_INFO) As Long
'Declare Function DominicalLetter_2 Lib "SCDTL" Alias "dominical_letter_2" (ByVal year As Long, ByVal s As String) As Long
'Declare Function DOWClosestToDate Lib "SCDTL" Alias "DOW_closest_to_date" (ByVal dow_index As Long, date_in As DATE_INFO) As DATE_INFO
'Declare Function Epact Lib "SCDTL" Alias "epact" (ByVal year As Long) As Long
'Declare Function EpactGregorian Lib "SCDTL" Alias "epact_gregorian" (ByVal year As Long) As Long
'Declare Function EpactGregorianOeirne1 Lib "SCDTL" Alias "epact_gregorian_obeirne_1" (ByVal year As Long) As Long
'Declare Function EpactGregorianOeirne2 Lib "SCDTL" Alias "epact_gregorian_obeirne_2" (ByVal year As Long) As Long
'Declare Function EpactJulian Lib "SCDTL" Alias "epact_julian" (ByVal year As Long) As Long
'Declare Function GoldenNumber Lib "SCDTL" Alias "golden_number" (ByVal year As Long) As Long
'Declare Function Easter Lib "SCDTL" Alias "easter" (ByVal year As Long) As DATE_INFO
'Declare Function EasterGauss Lib "SCDTL" Alias "easter_gauss" (ByVal year As Long) As DATE_INFO
'Declare Function EasterGregorian Lib "SCDTL" Alias "easter_gregorian" (ByVal year As Long) As DATE_INFO
'Declare Function EasterGregorianMeeus Lib "SCDTL" Alias "easter_gregorian_meeus" (ByVal year As Long) As DATE_INFO
'Declare Function EasterGregorianObeirne1 Lib "SCDTL" Alias "easter_gregorian_obeirne_1" (ByVal year As Long) As DATE_INFO
'Declare Function EasterGregorianObeirne2 Lib "SCDTL" Alias "easter_gregorian_obeirne_2" (ByVal year As Long) As DATE_INFO
'Declare Function EasterJulian Lib "SCDTL" Alias "easter_julian" (ByVal year As Long) As DATE_INFO
'Declare Function EasterJulianMeeus Lib "SCDTL" Alias "easter_julian_meeus" (ByVal year As Long) As DATE_INFO
'Declare Function EasterJulianOudin Lib "SCDTL" Alias "easter_julian_oudin" (ByVal year As Long) As DATE_INFO
'Declare Function NthDOWAfterDate Lib "SCDTL" Alias "Nth_DOW_after_date" (ByVal n As Long, ByVal dow_index As Long, date_in As DATE_INFO) As DATE_INFO
'Declare Function NthDOWBeforeDate Lib "SCDTL" Alias "Nth_DOW_before_date" (ByVal n As Long, ByVal dow_index As Long, date_in As DATE_INFO) As DATE_INFO
'Declare Function NthDOWOfMonth Lib "SCDTL" Alias "Nth_DOW_of_month" (ByVal n As Long, ByVal dow_index As Long, ByVal month As Long, ByVal year As Long) As DATE_INFO
'Declare Function NthFullWeekend Lib "SCDTL" Alias "Nth_full_weekend" (ByVal n As Long, ByVal month As Long, ByVal year As Long) As DATE_INFO
'Declare Function NumberOfDOWsInMonth Lib "SCDTL" Alias "number_of_DOWs_in_month" (ByVal dow_index As Long, ByVal month As Long, ByVal year As Long) As Long

'prototypes of functions for date and time comparisons (scdtl_5.h)
Declare Function DateEqual Lib "SCDTL" Alias "date_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DateGreater Lib "SCDTL" Alias "date_greater" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DateGreaterOrEqual Lib "SCDTL" Alias "date_greater_or_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DateLess Lib "SCDTL" Alias "date_less" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DateLessOrEqual Lib "SCDTL" Alias "date_less_or_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DateNotEqual Lib "SCDTL" Alias "date_not_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DayAndMonthEqual Lib "SCDTL" Alias "day_and_month_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function DayEqual Lib "SCDTL" Alias "day_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function MonthEqual Lib "SCDTL" Alias "month_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function YearEqual Lib "SCDTL" Alias "year_equal" (d1 As DATE_INFO, d2 As DATE_INFO) As Long
Declare Function HoursEqual Lib "SCDTL" Alias "hours_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function MinutesEqual Lib "SCDTL" Alias "minutes_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function SecondsEqual Lib "SCDTL" Alias "seconds_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function TimeEqual Lib "SCDTL" Alias "time_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function TimeGreater Lib "SCDTL" Alias "time_greater" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function TimeGreaterOrEqual Lib "SCDTL" Alias "time_greater_or_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function TimeLess Lib "SCDTL" Alias "time_less" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function TimeLessOrEqual Lib "SCDTL" Alias "time_less_or_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long
Declare Function TimeNotEqual Lib "SCDTL" Alias "time_not_equal" (t1 As TIME_INFO, t2 As TIME_INFO) As Long


'prototypes of functions for proleptic calendar applications (scdtl_6.h)
'Declare Function GregorianProlepticToJD0 Lib "SCDTL" Alias "gregorian_proleptic_to_JD0" (gdate As DATE_INFO) As Double
'Declare Function GregorianToJulian Lib "SCDTL" Alias "gregorian_to_julian" (gdate As DATE_INFO) As DATE_INFO
'Declare Function JDOToGregorianProleptic Lib "SCDTL" Alias "JD0_to_gregorian_proleptic" (ByVal jd As Double) As DATE_INFO
'Declare Function JDOToJulianProleptic Lib "SCDTL" Alias "JD0_to_julian_proleptic" (ByVal jd As Double) As DATE_INFO
'Declare Function JulianProlepticToJDO Lib "SCDTL" Alias "julian_proleptic_to_JD0" (jdate As DATE_INFO) As Double
'Declare Function JulianToGregorian Lib "SCDTL" Alias "julian_to_gregorian" (jdate As DATE_INFO) As DATE_INFO


'definitions, data structures and function prototypes
'for date/time stamping and compression applications (scdtl_7.h)

Public Const PACK_DATE_YEAR = 1990

Declare Function DateToDayNumber Lib "SCDTL" Alias "date_to_day_number" (d As DATE_INFO) As Long
Declare Function DayToInt Lib "SCDTL" Alias "date_to_int" (d As DATE_INFO) As Long
Declare Function DayNumberToDate Lib "SCDTL" Alias "day_number_to_date" (ByVal year As Long, ByVal day As Long) As DATE_INFO
Declare Function IntToDate Lib "SCDTL" Alias "int_to_date" (ByVal pack As Long) As DATE_INFO
Declare Function IntToTime Lib "SCDTL" Alias "int_to_time" (ByVal pack As Long) As TIME_INFO
Declare Function TimeToInt Lib "SCDTL" Alias "time_to_int" (t As TIME_INFO) As Long

Public Function ArabicToRoman(n As Long) As String
    Dim s As String
    s = String(17, vbNullChar)  ' max of 17 chars including null terminator
    l = ArabicToRoman_2(n, s)
    s = Left(s, l)
    ArabicToRoman = s
End Function

Public Function DayOfWeekAbbreviation(day_index As Long) As String
    Dim s As String
    s = String(4, vbNullChar)  ' max of 4 chars including null terminator
    l = DayOfWeekAbbreviation_2(day_index, s)
    s = Left(s, l)
    DayOfWeekAbbreviation = s
End Function

Public Function DayOfWeekName(day_index As Long) As String
    Dim s As String
    s = String(10, vbNullChar)  ' max of 10 chars including null terminator
    l = DayOfWeekName_2(day_index, s)
    s = Left(s, l)
    DayOfWeekName = s
End Function

Public Function FormatDateAlphaDMY(d As DATE_INFO, ByVal bcad_ind As Long) As String
    Dim s As String
    s = String(24, vbNullChar)  ' max of 24 chars including null terminator
    l = FormatDateAlphaDMY_2(d, bcad_ind, s)
    s = Left(s, l)
    FormatDateAlphaDMY = s
End Function

Public Function FormatDateAlphaMDY(d As DATE_INFO, ByVal bcad_ind As Long) As String
    Dim s As String
    s = String(25, vbNullChar)  ' max of 25 chars including null terminator
    l = FormatDateAlphaMDY_2(d, bcad_ind, s)
    s = Left(s, l)
    FormatDateAlphaMDY = s
End Function

Public Function FormatDateAlphaYMD(d As DATE_INFO, ByVal bcad_ind As Long) As String
    Dim s As String
    s = String(24, vbNullChar)  ' max of 24 chars including null terminator
    l = FormatDateAlphaYMD_2(d, bcad_ind, s)
    s = Left(s, l)
    FormatDateAlphaYMD = s
End Function

Public Function FormatDateMilitary(d As DATE_INFO) As String
    Dim s As String
    s = String(13, vbNullChar)  ' max of 13 chars including null terminator
    l = FormatDateMilitary_2(d, s)
    s = Left(s, l)
    FormatDateMilitary = s
End Function

Public Function FormatDateNumericDMY(d As DATE_INFO, ByVal leading_zeroes As Long, ByVal complete_year As Long, ByVal sep As Byte) As String
    Dim s As String
    s = String(11, vbNullChar)  ' max of 11 chars including null terminator
    l = FormatDateNumericDMY_2(d, leading_zeros, complete_year, sep, s)
    s = Left(s, l)
    FormatDateNumericDMY = s
End Function

Public Function FormatDateNumericMDY(d As DATE_INFO, ByVal leading_zeroes As Long, ByVal complete_year As Long, ByVal sep As Byte) As String
    Dim s As String
    s = String(11, vbNullChar)  ' max of 11 chars including null terminator
    l = FormatDateNumericMDY_2(d, leading_zeros, complete_year, sep, s)
    s = Left(s, l)
    FormatDateNumericMDY = s
End Function

Public Function FormatDateNumericYMD(d As DATE_INFO, ByVal leading_zeroes As Long, ByVal complete_year As Long, ByVal sep As Byte) As String
    Dim s As String
    s = String(11, vbNullChar)  ' max of 11 chars including null terminator
    l = FormatDateNumericYMD_2(d, leading_zeros, complete_year, sep, s)
    s = Left(s, l)
    FormatDateNumericYMD = s
End Function

Public Function FormatTime12(t As TIME_INFO, ByVal sep As Byte) As String
    Dim s As String
    s = String(14, vbNullChar)  ' max of 14 chars including null terminator
    l = FormatTime12_2(t, sep, s)
    s = Left(s, l)
    FormatTime12 = s
End Function

Public Function FormatTime24(t As TIME_INFO, ByVal sep As Byte) As String
    Dim s As String
    s = String(9, vbNullChar)  ' max of 9 chars including null terminator
    l = FormatTime24_2(t, sep, s)
    s = Left(s, l)
    FormatTime24 = s
End Function

Public Function MonthName(month_index As Long) As String
    Dim s As String
    s = String(10, vbNullChar)  ' max of 10 chars including null terminator
    l = MonthName_2(month_index, s)
    s = Left(s, l)
    MonthName = s
End Function

Public Function MonthNameMilitary(month_index As Long) As String
    Dim s As String
    s = String(10, vbNullChar)  ' max of 10 chars including null terminator
    l = MonthNameMilitary_2(month_index, s)
    s = Left(s, l)
    MonthNameMilitary = s
End Function
