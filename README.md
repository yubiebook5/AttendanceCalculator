# Attendance Calculator

A GTK4 desktop attendance tracker written in C for Semester 1, AIML-1.

## Current configuration

- Branch: AIML
- Section: AIML-1
- Classroom: SJB-301
- Working days: Monday to Saturday
- Semester start: 31 August 2026
- Attendance freeze: 6 January 2027
- Last working day: 7 January 2027

## Features

- Timetable-driven daily class list
- Manual Present / Absent / Not Marked attendance
- Subject-wise attendance calculations
- CSV persistence in the application directory
- Academic calendar date validation

## Requirements

- Windows 10/11
- MSYS2 UCRT64
- GCC
- GTK4
- pkg-config

Install GTK4 in the MSYS2 UCRT64 terminal:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gtk4 mingw-w64-ucrt-x86_64-pkgconf make
```

## Build

From the repository root in the UCRT64 terminal:

```bash
make
```

Run:

```bash
./AttendanceCalculator.exe
```

## Project layout

- `src/main.c` — GTK4 application
- `src/timetable.c/.h` — Semester 1 timetable
- `src/academic_calendar.c/.h` — calendar and date rules
- `src/attendance.c/.h` — attendance storage and calculations

Attendance is stored in `data/attendance.csv`. Keep a backup of this file when moving the application.

## Notes

The timetable is the supplied AIML-1 Semester 1 schedule. Attendance is recorded manually; the timetable only supplies the expected sessions. Institutional holidays and cancelled classes should be handled by not marking a session, with later support for explicit cancellation records.
