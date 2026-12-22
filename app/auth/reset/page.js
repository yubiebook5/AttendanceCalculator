import Link from "next/link";
import { updatePassword } from "./actions";

export const metadata = { title: "Choose a new password · Attendence" };

export default async function ResetPage({ searchParams }) {
  const params = await searchParams;
  return (
    <main className="auth-shell">
      <section className="auth-card">
        <Link className="auth-brand" href="/"><span className="brand-mark">↗</span><span>attend<span>ence</span></span></Link>
        <div className="auth-eyebrow">ACCOUNT SECURITY</div>
        <h1>Choose a new<br/><span>password.</span></h1>
        <p className="auth-intro">Use a strong password you haven't used for this account before.</p>
        {params?.error && <div className="auth-alert error">{params.error}</div>}
        <form action={updatePassword} className="auth-form">
          <label htmlFor="new-password">New password</label>
          <input id="new-password" name="password" type="password" minLength={8} autoComplete="new-password" placeholder="At least 8 characters" required/>
          <button className="auth-primary" type="submit">Update password <span>→</span></button>
        </form>
        <div className="auth-footer"><Link href="/login">← Back to sign in</Link><span>Private by design</span></div>
      </section>
    </main>
  );
}
