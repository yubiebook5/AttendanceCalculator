"use client";

import { useMemo, useState } from "react";
import Link from "next/link";
import { calculateSubjectProjection } from "../../lib/attendance/projection.js";
import { defaultCalendar, defaultSubjects } from "../../lib/attendance/timetable.js";

export const metadata = { title: "Attendance calculator · Attendence" };

export default function CalculatorPage() {
  const [subjectCode, setSubjectCode] = useState("MAT");
  const [asOf, setAsOf] = useState("2026-12-22");
  const [present, setPresent] = useState("47");
  const [held, setHeld] = useState("55");
  const [target, setTarget] = useState("85");

  const result = useMemo(() => calculateSubjectProjection({
    subjectCode,
    asOf,
    present: Number(present),
    held: Number(held),
    target: Number(target),
    calendar: defaultCalendar,
  }), [subjectCode, asOf, present, held, target]);

  return (
    <main className="placeholder-page calculator-page">
      <Link href="/" className="back-link">← Dashboard</Link>
      <div className="auth-eyebrow">PLAN AHEAD · STAY ON TRACK</div>
      <h1>Make every<br/><span>absence count.</span></h1>
      <p>Estimate how many upcoming periods you can miss while still meeting your attendance target. Calculations use the imported AIML-1 weekly timetable and semester freeze date.</p>

      <div className="calculator-layout">
        <section className="calculator-form-card">
          <div className="calculator-card-heading"><div><strong>Projection inputs</strong><small>Change any value to update the result.</small></div><span>LIVE</span></div>
          <label htmlFor="calc-subject">Subject</label>
          <select id="calc-subject" value={subjectCode} onChange={(event) => setSubjectCode(event.target.value)}>
            {defaultSubjects.map((subject) => <option key={subject.code} value={subject.code}>{subject.name} · {subject.code}</option>)}
          </select>
          <label htmlFor="calc-date">Attendance accurate through</label>
          <input id="calc-date" type="date" value={asOf} onChange={(event) => setAsOf(event.target.value)}/>
          <div className="calc-input-grid">
            <div><label htmlFor="calc-present">Periods attended</label><input id="calc-present" type="number" min="0" step="1" value={present} onChange={(event) => setPresent(event.target.value)}/></div>
            <div><label htmlFor="calc-held">Periods conducted</label><input id="calc-held" type="number" min="1" step="1" value={held} onChange={(event) => setHeld(event.target.value)}/></div>
          </div>
          <label htmlFor="calc-target">Target attendance</label>
          <select id="calc-target" value={target} onChange={(event) => setTarget(event.target.value)}>
            <option value="75">75%</option><option value="85">85%</option><option value="90">90%</option><option value="95">95%</option>
          </select>
          <div className="calculator-disclaimer">Example values are prefilled for demonstration only. Nothing is saved to an account yet.</div>
        </section>

        <section className="calculator-result-card">
          <div className="calculator-card-heading"><div><strong>Your projection</strong><small>Based on the current timetable setup.</small></div><span className="result-live">UPDATING</span></div>
          {!result.valid ? (
            <div className="calc-error">{result.reason}</div>
          ) : (
            <>
              <div className="result-percent">{result.currentPercentage.toFixed(2)}<span>%</span></div>
              <div className="result-caption">Current estimated attendance</div>
              <div className="result-track"><span style={{width: Math.min(100, result.currentPercentage) + "%"}}/></div>
              <div className="result-stats">
                <div><small>Remaining periods</small><strong>{result.classesRemaining}</strong></div>
                <div><small>Must attend</small><strong>{result.futureClassesToAttend}</strong></div>
                <div><small>Can safely miss</small><strong className={result.targetReachable ? "safe-value" : "unsafe-value"}>{result.targetReachable ? result.maxFutureAbsences : "—"}</strong></div>
              </div>
              <div className={`result-verdict ${result.targetReachable ? "safe" : "unsafe"}`}>
                <strong>{result.targetReachable ? "Your target is reachable." : "Your target is no longer reachable."}</strong>
                <span>{result.targetReachable ? `Attend at least ${result.futureClassesToAttend} of the remaining ${result.classesRemaining} periods to finish at or above ${result.target}%.` : `Even attending every remaining period will not reach ${result.target}%.`}</span>
              </div>
              <div className="result-footer"><span>Projected attendance at the limit</span><strong>{result.projectedPercentageAtLimit.toFixed(2)}%</strong></div>
            </>
          )}
        </section>
      </div>
      <div className="placeholder-panel calculator-note"><span>CALCULATION NOTE</span><strong>Two-period labs count as two attendance periods.</strong><small>The web calculation engine preserves the period count of merged timetable blocks. Date-specific holidays and cancelled classes still need to be added to your calendar before relying on a projection.</small></div>
    </main>
  );
}
