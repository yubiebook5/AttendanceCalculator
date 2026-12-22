import Link from "next/link";
import { defaultTimetable } from "../../lib/attendance/timetable";

const weekdays = ["Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"];

export const metadata = { title: "Timetable · Attendence" };

export default function TimetablePage() {
  return (
    <main className="placeholder-page">
      <Link href="/" className="back-link">← Dashboard</Link>
      <div className="auth-eyebrow">YOUR WEEK, VISUALISED · AIML-1</div>
      <h1>Know what's<br/><span>coming up.</span></h1>
      <p>Your existing Semester 1 timetable has been carried into the web code as a starting point. It can become your editable personal timetable after database setup.</p>
      <div className="week-preview">
        {Object.entries(defaultTimetable).map(([weekday, sessions]) => (
          <section className="day-preview" key={weekday}>
            <h2>{weekdays[Number(weekday)]}</h2>
            <div className="day-sessions">
              {sessions.map((session) => (
                <div className="session-preview" key={session.subject + session.start}>
                  <div><strong>{session.subject}</strong><small>{session.type} · {session.periodsCount} {session.periodsCount === 1 ? "period" : "periods"}</small></div>
                  <time>{session.start}–{session.end}</time>
                </div>
              ))}
            </div>
          </section>
        ))}
      </div>
      <div className="placeholder-panel"><span>IMPORTANT</span><strong>Calendar exceptions are not configured yet</strong><small>Holidays, cancelled classes and special timetable changes must be added before projections can be treated as final.</small><Link className="inline-setup-link" href="/setup">Connect your database →</Link></div>
    </main>
  );
}
