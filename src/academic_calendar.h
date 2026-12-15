#ifndef ACADEMIC_CALENDAR_H
#define ACADEMIC_CALENDAR_H

typedef struct {
    int year;
    int month;
    int day;
} AcademicDate;

typedef struct {
    AcademicDate semester_start;
    AcademicDate attendance_freeze;
    AcademicDate last_working_day;
} AcademicCalendar;

int is_valid_date(AcademicDate date);
int compare_dates(AcademicDate a, AcademicDate b);
int get_weekday(AcademicDate date); /* Sunday = 0, Monday = 1, ... */
int is_semester_date(const AcademicCalendar *calendar, AcademicDate date);
int is_scheduled_weekday(AcademicDate date);
AcademicCalendar get_default_calendar(void);

#endif
