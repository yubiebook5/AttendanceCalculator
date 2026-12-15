#include "academic_calendar.h"

static int is_leap_year(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int is_valid_date(AcademicDate date)
{
    static const int month_days[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    if (date.year < 1 || date.month < 1 || date.month > 12)
        return 0;

    int max_day = month_days[date.month - 1];
    if (date.month == 2 && is_leap_year(date.year))
        max_day = 29;

    return date.day >= 1 && date.day <= max_day;
}

int compare_dates(AcademicDate a, AcademicDate b)
{
    if (a.year != b.year) return a.year < b.year ? -1 : 1;
    if (a.month != b.month) return a.month < b.month ? -1 : 1;
    if (a.day != b.day) return a.day < b.day ? -1 : 1;
    return 0;
}

int get_weekday(AcademicDate date)
{
    static const int offsets[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int year = date.year;

    if (date.month < 3)
        --year;

    return (year + year / 4 - year / 100 + year / 400
            + offsets[date.month - 1] + date.day) % 7;
}

int is_semester_date(const AcademicCalendar *calendar, AcademicDate date)
{
    if (!calendar || !is_valid_date(date))
        return 0;

    return compare_dates(date, calendar->semester_start) >= 0
        && compare_dates(date, calendar->last_working_day) <= 0;
}

int is_scheduled_weekday(AcademicDate date)
{
    return is_valid_date(date) && get_weekday(date) != 0;
}

AcademicCalendar get_default_calendar(void)
{
    AcademicCalendar calendar = {
        {2026, 8, 31},
        {2027, 1, 6},
        {2027, 1, 7}
    };
    return calendar;
}
