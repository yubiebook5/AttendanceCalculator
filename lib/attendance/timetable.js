// Default Semester 1 timetable carried over from the GTK desktop project.
// Weekday numbering follows JavaScript: Sunday = 0, Monday = 1, ... Saturday = 6.
// A two-period lab remains one timetable block but contributes two attendance periods.

export const defaultCalendar = {
  semesterStart: "2026-08-31",
  attendanceFreeze: "2027-01-06",
  lastWorkingDay: "2027-01-07",
  excludedDates: [],
};

export const defaultTimetable = {
  1: [
    { subject: "IDT", type: "Practical", start: "08:30", end: "10:20", firstPeriod: 1, periodsCount: 2 },
    { subject: "Skill Lab (CRC)", type: "Subject", start: "10:40", end: "11:35", firstPeriod: 3, periodsCount: 1 },
    { subject: "PHY", type: "Lecture", start: "11:35", end: "12:30", firstPeriod: 4, periodsCount: 1 },
    { subject: "MAT", type: "Tutorial / Practical", start: "12:30", end: "13:25", firstPeriod: 5, periodsCount: 1 },
    { subject: "PSC LAB", type: "Practical", start: "14:20", end: "16:10", firstPeriod: 6, periodsCount: 2 },
  ],
  2: [
    { subject: "CAED", type: "Practical", start: "08:30", end: "10:20", firstPeriod: 1, periodsCount: 2 },
    { subject: "MAT", type: "Lecture", start: "10:40", end: "11:35", firstPeriod: 3, periodsCount: 1 },
    { subject: "Skill Lab (CRC)", type: "Subject", start: "11:35", end: "12:30", firstPeriod: 4, periodsCount: 1 },
    { subject: "ESC-I", type: "Lecture", start: "12:30", end: "13:25", firstPeriod: 5, periodsCount: 1 },
    { subject: "PSC", type: "Lecture", start: "14:20", end: "15:15", firstPeriod: 6, periodsCount: 1 },
    { subject: "KAN", type: "Language", start: "15:15", end: "16:10", firstPeriod: 7, periodsCount: 1 },
  ],
  3: [
    { subject: "PSC", type: "Lecture", start: "08:30", end: "09:25", firstPeriod: 1, periodsCount: 1 },
    { subject: "MAT", type: "Tutorial", start: "09:25", end: "10:20", firstPeriod: 2, periodsCount: 1 },
    { subject: "PHY", type: "Practical", start: "10:40", end: "12:30", firstPeriod: 3, periodsCount: 2 },
    { subject: "Induction Orientation", type: "Activity", start: "12:30", end: "13:25", firstPeriod: 5, periodsCount: 1 },
    { subject: "ESC-I", type: "Lecture", start: "14:20", end: "16:10", firstPeriod: 6, periodsCount: 2 },
  ],
  4: [
    { subject: "PSC", type: "Lecture", start: "08:30", end: "09:25", firstPeriod: 1, periodsCount: 1 },
    { subject: "PHY", type: "Lecture", start: "09:25", end: "10:20", firstPeriod: 2, periodsCount: 1 },
    { subject: "Skill Lab (CRC)", type: "Subject", start: "10:40", end: "11:35", firstPeriod: 3, periodsCount: 1 },
    { subject: "MAT", type: "Lecture", start: "11:35", end: "12:30", firstPeriod: 4, periodsCount: 1 },
    { subject: "ESC-I", type: "Lecture", start: "12:30", end: "13:25", firstPeriod: 5, periodsCount: 1 },
    { subject: "Soft Skills", type: "Subject", start: "14:20", end: "16:10", firstPeriod: 6, periodsCount: 2 },
  ],
  5: [
    { subject: "PHY", type: "Lecture", start: "08:30", end: "09:25", firstPeriod: 1, periodsCount: 1 },
    { subject: "MAT", type: "Lecture", start: "09:25", end: "10:20", firstPeriod: 2, periodsCount: 1 },
    { subject: "CAED", type: "Lecture", start: "10:40", end: "12:30", firstPeriod: 3, periodsCount: 2 },
    { subject: "Proctoring", type: "Activity", start: "14:20", end: "15:15", firstPeriod: 6, periodsCount: 1 },
  ],
  6: [
    { subject: "IIC ACTIVITIES", type: "Activity", start: "08:30", end: "10:20", firstPeriod: 1, periodsCount: 2 },
    { subject: "Department Activities", type: "Activity", start: "10:40", end: "12:30", firstPeriod: 3, periodsCount: 2 },
  ],
};

export const defaultSubjects = [
  { code: "IDT", name: "Innovation and Design Thinking" },
  { code: "Skill Lab (CRC)", name: "Career Readiness Class" },
  { code: "PHY", name: "Physics" },
  { code: "MAT", name: "Mathematics" },
  { code: "PSC LAB", name: "Programming in C Lab" },
  { code: "CAED", name: "Computer Aided Engineering Drawing" },
  { code: "ESC-I", name: "Engineering Science Course I" },
  { code: "PSC", name: "Programming in C" },
  { code: "KAN", name: "Kannada" },
  { code: "Soft Skills", name: "Soft Skills" },
];

export function getSessionsForDate(date, timetable = defaultTimetable) {
  const day = parseDate(date);
  if (!day) return [];
  return (timetable[day.getUTCDay()] ?? []).map((session) => ({ ...session }));
}

export function parseDate(value) {
  if (value instanceof Date && !Number.isNaN(value.getTime())) {
    return new Date(Date.UTC(value.getUTCFullYear(), value.getUTCMonth(), value.getUTCDate()));
  }
  if (typeof value !== "string" || !/^\d{4}-\d{2}-\d{2}$/.test(value)) return null;
  const [year, month, day] = value.split("-").map(Number);
  const date = new Date(Date.UTC(year, month - 1, day));
  if (date.getUTCFullYear() !== year || date.getUTCMonth() !== month - 1 || date.getUTCDate() !== day) return null;
  return date;
}

export function formatDateUTC(date) {
  return [date.getUTCFullYear(), String(date.getUTCMonth() + 1).padStart(2, "0"), String(date.getUTCDate()).padStart(2, "0")].join("-");
}

export function countScheduledPeriods(subjectCode, firstDate, lastDate, options = {}) {
  const timetable = options.timetable ?? defaultTimetable;
  const excluded = new Set(options.excludedDates ?? []);
  const first = parseDate(firstDate);
  const last = parseDate(lastDate);
  if (!first || !last || first > last) return 0;

  let total = 0;
  for (let cursor = first; cursor <= last; cursor.setUTCDate(cursor.getUTCDate() + 1)) {
    const dateKey = formatDateUTC(cursor);
    if (excluded.has(dateKey)) continue;
    for (const session of timetable[cursor.getUTCDay()] ?? []) {
      if (session.subject === subjectCode) total += Number(session.periodsCount ?? 1);
    }
  }
  return total;
}
