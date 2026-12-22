import Link from "next/link";

export const metadata = { title: "Subjects · Attendence" };

export default function SubjectsPage() {
  return <main className="placeholder-page"><Link href="/" className="back-link">← Dashboard</Link><div className="auth-eyebrow">YOUR SEMESTER</div><h1>Every subject,<br/><span>one place.</span></h1><p>Subject setup is the next feature to connect to your account. Each subject will have its own attendance percentage, target and class history.</p><div className="placeholder-panel"><span>COMING NEXT</span><strong>Subject management</strong><small>Add subjects, set targets, and record attended or missed periods independently.</small></div></main>;
}
