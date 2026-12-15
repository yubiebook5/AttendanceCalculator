#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include "academic_calendar.h"
#include "timetable.h"

typedef enum {
    ATTENDANCE_NOT_MARKED = 0,
    ATTENDANCE_PRESENT = 1,
    ATTENDANCE_ABSENT = 2
} AttendanceStatus;

typedef struct {
    AcademicDate date;
    char subject[64];
    char start_time[16];
    AttendanceStatus status;
} AttendanceRecord;

int attendance_load(const char *path);
int attendance_save(const char *path);
int attendance_set(AcademicDate date, const ClassSession *session, AttendanceStatus status);
void attendance_get_totals(const char *subject, int *present, int *absent);
int attendance_get_status(AcademicDate date, const ClassSession *session);

#endif
