import Link from "next/link";

export const metadata = { title: "Connect your account · Attendence" };

export default function SetupPage() {
  return (
    <main className="setup-shell">
      <section className="setup-card">
        <div className="setup-symbol">⌁</div>
        <div className="auth-eyebrow">ONE-TIME SETUP</div>
        <h1>Your database<br/><span>is next.</span></h1>
        <p>The web interface is in place. To activate real accounts and cloud-saved attendance, connect a dedicated Supabase project.</p>
        <div className="setup-steps">
          <div><b>01</b><span><strong>Create a Supabase project</strong><small>Use a new project for Attendence, separate from any other app.</small></span></div>
          <div><b>02</b><span><strong>Add the environment keys</strong><small>Set the project URL and publishable key in Vercel and your local .env.local.</small></span></div>
          <div><b>03</b><span><strong>Run the database migration</strong><small>Use the SQL file in supabase/migrations to create the tables and security policies.</small></span></div>
        </div>
        <div className="setup-callout"><strong>Not connected yet</strong><span>No attendance data is being sent or saved until you connect Supabase.</span></div>
        <Link className="auth-primary setup-link" href="/">Return to dashboard preview <span>→</span></Link>
      </section>
    </main>
  );
}
