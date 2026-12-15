# Attendance Calculator

GTK4 desktop attendance projection tool written in C for Semester 1, AIML-1.

## What it calculates

Enter your current attendance percentage, the date that percentage is current through, and a target of 75% or 85%. The app estimates timetable periods held so far, counts remaining periods until the attendance freeze, and calculates the maximum future periods you can miss while still meeting the target.

## Semester configuration

- Branch: AIML
- Section: AIML-1
- Classroom: SJB-301
- Semester start: 31 August 2026
- Attendance freeze: 6 January 2027
- Last working day: 7 January 2027
- Working days: Monday–Saturday (Sunday excluded)

The timetable is in `src/timetable.c`. Merged consecutive sessions retain their underlying period count: a two-period lab is counted as two attendance periods.

## Projection method

The entered percentage is multiplied by the estimated number of periods held so far to infer an approximate present count. Since the entered percentage may be rounded, this inferred count is an estimate, not an exact attendance register. The app calculates the minimum future periods that must be attended to reach the selected target, then subtracts that from the remaining scheduled periods to find the maximum that may be missed.

## Calendar handling and assumptions

IA1 (28–31 Oct), CCA1 (5–6 Nov), CCA2 (11–12 Dec), IA2 (21–24 Dec), lab internals (26–31 Dec), course deadlines, and other administrative events are not automatically treated as holidays. The weekly timetable is counted on its normal days; Sundays are excluded and Saturdays included. Exact date-specific holidays and cancelled classes need confirmed dates before they can be excluded from the estimate. Do not assume assessment dates are college closures.

## Build (MSYS2 UCRT64)

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gtk4 mingw-w64-ucrt-x86_64-pkgconf make git
git clone https://github.com/yubiebook5/AttendanceCalculator.git
cd AttendanceCalculator
make
./AttendanceCalculator.exe
```
