#include "attendance.h"

#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 2000

static AttendanceRecord records[MAX_RECORDS];
static int record_count;

static int same_record(const AttendanceRecord *r, AcademicDate date,
                       const ClassSession *session)
{
    return compare_dates(r->date, date) == 0
        && strcmp(r->subject, session->subject) == 0
        && strcmp(r->start_time, session->start_time) == 0;
}

int attendance_load(const char *path)
{
    FILE *file = fopen(path, "r");
    if (!file)
        return 0;

    record_count = 0;
    char line[256];

    while (fgets(line, sizeof line, file) && record_count < MAX_RECORDS) {
        AttendanceRecord r;
        int status;

        if (sscanf(line, "%d-%d-%d,%63[^,],%15[^,],%d",
                   &r.date.year, &r.date.month, &r.date.day,
                   r.subject, r.start_time, &status) == 6
            && is_valid_date(r.date)
            && status >= ATTENDANCE_PRESENT
            && status <= ATTENDANCE_ABSENT) {
            r.status = (AttendanceStatus)status;
            records[record_count++] = r;
        }
    }

    fclose(file);
    return record_count;
}

int attendance_save(const char *path)
{
    FILE *file = fopen(path, "w");
    if (!file)
        return 0;

    for (int i = 0; i < record_count; ++i) {
        AttendanceRecord *r = &records[i];
        fprintf(file, "%04d-%02d-%02d,%s,%s,%d\n",
                r->date.year, r->date.month, r->date.day,
                r->subject, r->start_time, r->status);
    }

    fclose(file);
    return 1;
}

int attendance_set(AcademicDate date, const ClassSession *session,
                   AttendanceStatus status)
{
    if (!session || !is_valid_date(date)
        || status < ATTENDANCE_PRESENT || status > ATTENDANCE_ABSENT)
        return 0;

    for (int i = 0; i < record_count; ++i) {
        if (same_record(&records[i], date, session)) {
            records[i].status = status;
            return 1;
        }
    }

    if (record_count >= MAX_RECORDS)
        return 0;

    AttendanceRecord *r = &records[record_count++];
    r->date = date;
    snprintf(r->subject, sizeof r->subject, "%s", session->subject);
    snprintf(r->start_time, sizeof r->start_time, "%s", session->start_time);
    r->status = status;
    return 1;
}

int attendance_get_status(AcademicDate date, const ClassSession *session)
{
    for (int i = 0; i < record_count; ++i) {
        if (same_record(&records[i], date, session))
            return records[i].status;
    }
    return ATTENDANCE_NOT_MARKED;
}

void attendance_get_totals(const char *subject, int *present, int *absent)
{
    int p = 0, a = 0;

    for (int i = 0; i < record_count; ++i) {
        if (!subject || strcmp(subject, "All") == 0
            || strcmp(subject, records[i].subject) == 0) {
            if (records[i].status == ATTENDANCE_PRESENT) ++p;
            if (records[i].status == ATTENDANCE_ABSENT) ++a;
        }
    }

    if (present) *present = p;
    if (absent) *absent = a;
}
