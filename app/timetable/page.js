import Link from "next/link";

export const metadata = { title: "Timetable · Attendence" };

export default function TimetablePage() {
  return <main className="placeholder-page"><Link href="/" className="back-link">← Dashboard</Link><div className="auth-eyebrow">YOUR WEEK, VISUALISED</div><h1>Know what's<br/><span>coming up.</span></h1><p>Your weekly timetable will drive class estimates and help you record attendance without losing the per-subject detail.</p><div className="placeholder-panel"><span>COMING NEXT</span><strong>Hybrid timetable builder</strong><small>Configure weekdays, periods, merged labs, rooms and semester calendar exceptions.</small></div></main>;
}
