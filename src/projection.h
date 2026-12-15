#ifndef PROJECTION_H
#define PROJECTION_H
#include "academic_calendar.h"

typedef struct {
    int classes_held_so_far, classes_remaining;
    int estimated_present, estimated_absent;
    int max_future_absences, future_classes_to_attend;
    int target_reachable;
    double estimated_current_percentage, projected_percentage_at_limit;
} AttendanceProjection;

int calculate_subject_projection(const char *subject, AcademicDate as_of,
                                 int classes_attended, int classes_held,
                                 int target_percentage, AttendanceProjection *result);
#endif
