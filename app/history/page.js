import Link from "next/link";

export const metadata = { title: "History · Attendence" };

export default function HistoryPage() {
  return <main className="placeholder-page"><Link href="/" className="back-link">← Dashboard</Link><div className="auth-eyebrow">YOUR ATTENDANCE RECORD</div><h1>Progress you<br/><span>can look back on.</span></h1><p>Once attendance recording is connected, this space will keep a dated history for every subject and semester.</p><div className="placeholder-panel"><span>COMING NEXT</span><strong>Attendance history & reports</strong><small>Browse daily records, review trends and export your semester report.</small></div></main>;
}
