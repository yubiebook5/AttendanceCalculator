import Link from "next/link";
import { defaultSubjects } from "../../lib/attendance/timetable";

export const metadata = { title: "Subjects · Attendence" };

export default function SubjectsPage() {
  return (
    <main className="placeholder-page">
      <Link href="/" className="back-link">← Dashboard</Link>
      <div className="auth-eyebrow">YOUR SEMESTER · AIML-1</div>
      <h1>Every subject,<br/><span>one place.</span></h1>
      <p>These are the starter subjects carried over from your Semester 1 timetable. Once Supabase is connected, you will be able to edit them, set individual targets and record every class.</p>
      <div className="starter-subjects">
        {defaultSubjects.map((subject) => (
          <article className="starter-subject" key={subject.code}>
            <div><strong>{subject.name}</strong><small>{subject.code}</small></div>
            <span>Not connected</span>
          </article>
        ))}
      </div>
      <div className="placeholder-panel"><span>READY FOR THE NEXT STAGE</span><strong>Individual attendance tracking</strong><small>Each subject will have its own present count, absent count, percentage, target and projection.</small><Link className="inline-setup-link" href="/setup">Connect your database →</Link></div>
    </main>
  );
}
