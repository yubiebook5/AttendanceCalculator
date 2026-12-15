#include "projection.h"
#include "timetable.h"
#include <math.h>

static AcademicDate next_date(AcademicDate d)
{
    static const int md[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int days = md[d.month - 1];
    if (d.month == 2 && ((d.year % 400 == 0) ||
        (d.year % 4 == 0 && d.year % 100 != 0))) days = 29;
    if (++d.day > days) {
        d.day = 1;
        if (++d.month > 12) { d.month = 1; ++d.year; }
    }
    return d;
}

/* Counts underlying timetable periods; a double period counts as two. */
static int count_periods(AcademicDate first, AcademicDate last)
{
    if (compare_dates(first, last) > 0) return 0;
    int total = 0;
    for (AcademicDate d = first; compare_dates(d, last) <= 0; d = next_date(d)) {
        ClassSession sessions[MAX_SESSIONS_PER_DAY];
        int n = get_sessions_for_weekday(get_weekday(d), sessions, MAX_SESSIONS_PER_DAY);
        for (int i = 0; i < n; ++i) total += sessions[i].period_count;
    }
    return total;
}

int calculate_projection(AcademicDate as_of, double percentage, int target,
                         AttendanceProjection *out)
{
    if (!out || !is_valid_date(as_of) || percentage < 0 || percentage > 100 ||
        (target != 75 && target != 85)) return 0;

    AcademicCalendar cal = get_default_calendar();
    if (compare_dates(as_of, cal.semester_start) < 0 ||
        compare_dates(as_of, cal.attendance_freeze) > 0) return 0;

    int held = count_periods(cal.semester_start, as_of);
    AcademicDate tomorrow = next_date(as_of);
    int remaining = count_periods(tomorrow, cal.attendance_freeze);
    if (held <= 0) return 0;

    int present = (int)lround((percentage / 100.0) * held);
    int absent = held - present;
    int total = held + remaining;
    int required = (int)ceil((target / 100.0) * total - present - 1e-9);
    if (required < 0) required = 0;

    out->classes_held_so_far = held;
    out->classes_remaining = remaining;
    out->estimated_present = present;
    out->estimated_absent = absent;
    out->target_reachable = required <= remaining;
    out->future_classes_to_attend = required > remaining ? remaining : required;
    out->max_future_absences = required <= remaining ? remaining - required : 0;
    out->estimated_current_percentage = 100.0 * present / held;
    out->projected_percentage_at_limit = total > 0
        ? 100.0 * (present + remaining - out->max_future_absences) / total : 0.0;
    return 1;
}
