import test from "node:test";
import assert from "node:assert/strict";
import { calculateSubjectProjection } from "../lib/attendance/projection.js";
import { countScheduledPeriods, getSessionsForDate } from "../lib/attendance/timetable.js";

test("two-period practical sessions retain both attendance periods", () => {
  const monday = getSessionsForDate("2026-08-31");
  const pscLab = monday.find((session) => session.subject === "PSC LAB");
  assert.equal(pscLab.periodsCount, 2);
});

test("projection does not count dates after the attendance freeze", () => {
  const result = calculateSubjectProjection({
    subjectCode: "MAT",
    asOf: "2027-01-06",
    present: 47,
    held: 55,
    target: 85,
  });
  assert.equal(result.valid, true);
  assert.equal(result.classesRemaining, 0);
  assert.equal(result.maxFutureAbsences, 0);
});

test("projection calculates the maximum safe future absences", () => {
  const result = calculateSubjectProjection({
    subjectCode: "MAT",
    asOf: "2026-12-22",
    present: 47,
    held: 55,
    target: 85,
  });
  assert.equal(result.valid, true);
  assert.equal(result.classesRemaining, 10);
  assert.equal(result.maxFutureAbsences, 1);
  assert.equal(result.targetReachable, true);\n  assert.ok(result.projectedPercentageAtLimit >= 85);
});

test("scheduled-period counter ignores Sundays and excluded dates", () => {
  const count = countScheduledPeriods("MAT", "2026-08-31", "2026-09-06", {
    excludedDates: ["2026-09-01"],
  });
  assert.equal(count, 4);
});
