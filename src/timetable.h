#ifndef TIMETABLE_H
#define TIMETABLE_H

#define MAX_SESSIONS_PER_DAY 12

typedef struct {
    const char *subject;
    const char *session_type;
    const char *start_time;
    const char *end_time;
    int first_period;
    int period_count;
} ClassSession;

const char *weekday_name(int weekday);
int get_sessions_for_weekday(int weekday, ClassSession *sessions, int capacity);

#endif
