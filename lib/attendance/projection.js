import { countScheduledPeriods, defaultCalendar, parseDate } from "./timetable.js";

export function calculateTotals(records = [], subjectId = null) {
  return records.reduce((totals, record) => {
    if (subjectId && record.subject_id !== subjectId) return totals;
    const weight = Number(record.periods_count ?? 1);
    if (!Number.isFinite(weight) || weight <= 0 || record.status === "cancelled") return totals;
    if (record.status === "present") totals.present += weight;
    if (record.status === "absent") totals.absent += weight;
    return totals;
  }, { present: 0, absent: 0 });
}

export function calculateSubjectProjection({
  subjectCode,
  asOf,
  present,
  held,
  target = 85,
  calendar = defaultCalendar,
  timetable,
}) {
  const date = parseDate(asOf);
  const start = parseDate(calendar.semesterStart);
  const freeze = parseDate(calendar.attendanceFreeze);
  const presentCount = Number(present);
  const heldCount = Number(held);
  const targetValue = Number(target);

  if (!subjectCode || !date || !start || !freeze) {
    return { valid: false, reason: "Enter a subject and valid semester dates." };
  }
  if (!Number.isInteger(heldCount) || !Number.isInteger(presentCount) ||
      heldCount <= 0 || presentCount < 0 || presentCount > heldCount) {
    return { valid: false, reason: "Attendance counts must be valid, and attended periods cannot exceed conducted periods." };
  }
  if (!Number.isFinite(targetValue) || targetValue <= 0 || targetValue > 100) {
    return { valid: false, reason: "Target must be greater than 0 and no more than 100." };
  }
  if (date < start || date > freeze) {
    return { valid: false, reason: "The selected date must fall between the semester start and attendance freeze date." };
  }

  const nextDay = new Date(date);
  nextDay.setUTCDate(nextDay.getUTCDate() + 1);
  const remaining = countScheduledPeriods(
    subjectCode,
    nextDay,
    freeze,
    { timetable, excludedDates: calendar.excludedDates ?? [] },
  );
  const required = Math.max(0, Math.ceil((targetValue / 100) * (heldCount + remaining) - presentCount - 1e-9));
  const reachable = required <= remaining;
  const maxFutureAbsences = reachable ? remaining - required : 0;
  const finalTotal = heldCount + remaining;

  return {
    valid: true,
    classesHeldSoFar: heldCount,
    classesRemaining: remaining,
    estimatedPresent: presentCount,
    estimatedAbsent: heldCount - presentCount,
    target: targetValue,
    targetReachable: reachable,
    futureClassesToAttend: Math.min(required, remaining),
    maxFutureAbsences,
    currentPercentage: (100 * presentCount) / heldCount,
    projectedPercentageAtLimit: finalTotal > 0
      ? (100 * (presentCount + remaining - maxFutureAbsences)) / finalTotal
      : 0,
  };
}
