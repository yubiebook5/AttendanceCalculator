#include "timetable.h"

const char *weekday_name(int weekday)
{
    static const char *names[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };

    if (weekday < 0 || weekday > 6)
        return "Unknown";

    return names[weekday];
}

static int add_session(ClassSession *out, int capacity, int count,
                       const char *subject, const char *type,
                       const char *start, const char *end,
                       int first_period, int period_count)
{
    if (count < capacity) {
        out[count] = (ClassSession) {
            subject, type, start, end, first_period, period_count
        };
    }
    return count + 1;
}

int get_sessions_for_weekday(int weekday, ClassSession *out, int capacity)
{
    if (!out || capacity <= 0)
        return 0;

    int n = 0;

    switch (weekday) {
    case 1: /* Monday */
        n = add_session(out, capacity, n, "IDT", "Practical", "8:30", "10:20", 1, 2);
        n = add_session(out, capacity, n, "Skill Lab (CRC)", "Activity", "10:40", "11:35", 3, 1);
        n = add_session(out, capacity, n, "PHY", "Lecture", "11:35", "12:30", 4, 1);
        n = add_session(out, capacity, n, "MAT", "Tutorial / Practical", "12:30", "1:25", 5, 1);
        n = add_session(out, capacity, n, "PSC LAB", "Practical", "2:20", "4:10", 6, 2);
        break;

    case 2: /* Tuesday */
        n = add_session(out, capacity, n, "CAED LAB", "Practical", "8:30", "10:20", 1, 2);
        n = add_session(out, capacity, n, "MAT", "Lecture", "10:40", "11:35", 3, 1);
        n = add_session(out, capacity, n, "Skill Lab (CRC)", "Activity", "11:35", "12:30", 4, 1);
        n = add_session(out, capacity, n, "ESC-I", "Lecture", "12:30", "1:25", 5, 1);
        n = add_session(out, capacity, n, "PSC", "Lecture", "2:20", "3:15", 6, 1);
        n = add_session(out, capacity, n, "KAN", "Language", "3:15", "4:10", 7, 1);
        break;

    case 3: /* Wednesday */
        n = add_session(out, capacity, n, "PSC", "Lecture", "8:30", "9:25", 1, 1);
        n = add_session(out, capacity, n, "MAT", "Tutorial", "9:25", "10:20", 2, 1);
        n = add_session(out, capacity, n, "PHYL", "Practical", "10:40", "12:30", 3, 2);
        n = add_session(out, capacity, n, "Induction Orientation", "Activity", "12:30", "1:25", 5, 1);
        n = add_session(out, capacity, n, "ESC-I", "Lecture", "2:20", "4:10", 6, 2);
        break;

    case 4: /* Thursday */
        n = add_session(out, capacity, n, "PSC", "Lecture", "8:30", "9:25", 1, 1);
        n = add_session(out, capacity, n, "PHY", "Lecture", "9:25", "10:20", 2, 1);
        n = add_session(out, capacity, n, "Skill Lab (CRC)", "Activity", "10:40", "11:35", 3, 1);
        n = add_session(out, capacity, n, "MAT", "Lecture", "11:35", "12:30", 4, 1);
        n = add_session(out, capacity, n, "ESC-I", "Lecture", "12:30", "1:25", 5, 1);
        n = add_session(out, capacity, n, "Soft Skills", "Activity", "2:20", "4:10", 6, 2);
        break;

    case 5: /* Friday */
        n = add_session(out, capacity, n, "PHY", "Lecture", "8:30", "9:25", 1, 1);
        n = add_session(out, capacity, n, "MAT", "Lecture", "9:25", "10:20", 2, 1);
        n = add_session(out, capacity, n, "CAED THEORY", "Lecture", "10:40", "12:30", 3, 2);
        n = add_session(out, capacity, n, "Proctoring", "Activity", "2:20", "3:15", 6, 1);
        break;

    case 6: /* Saturday */
        n = add_session(out, capacity, n, "IIC ACTIVITIES", "Activity", "8:30", "10:20", 1, 2);
        n = add_session(out, capacity, n, "Department Activities", "Activity", "10:40", "12:30", 3, 2);
        break;

    default:
        break;
    }

    return n < capacity ? n : capacity;
}
