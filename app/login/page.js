import Link from "next/link";
import { login, signup, resetPassword } from "./actions";

export const metadata = { title: "Sign in · Attendence" };

export default async function LoginPage({ searchParams }) {
  const params = await searchParams;
  return (
    <main className="auth-shell">
      <div className="auth-orb orb-one"/><div className="auth-orb orb-two"/>
      <section className="auth-card">
        <Link className="auth-brand" href="/"><span className="brand-mark">↗</span><span>attend<span>ence</span></span></Link>
        <div className="auth-eyebrow">YOUR ACADEMIC SPACE</div>
        <h1>Welcome<br/><span>back.</span></h1>
        <p className="auth-intro">Sign in to pick up right where you left off. Your attendance stays yours, across every device.</p>
        {params?.error && <div className="auth-alert error">{params.error}</div>}
        {params?.message && <div className="auth-alert success">{params.message}</div>}
        <form action={login} className="auth-form">
          <label htmlFor="login-email">Email address</label>
          <input id="login-email" name="email" type="email" placeholder="you@example.com" autoComplete="email" required/>
          <label htmlFor="login-password">Password</label>
          <input id="login-password" name="password" type="password" placeholder="At least 8 characters" autoComplete="current-password" required/>
          <button className="auth-primary" type="submit">Sign in <span>→</span></button>
        </form>
        <div className="auth-divider"><span>NEW HERE?</span></div>
        <form action={signup} className="auth-form signup-form">
          <label htmlFor="signup-email">Create your account</label>
          <input id="signup-email" name="email" type="email" placeholder="College or personal email" autoComplete="email" required/>
          <input name="password" type="password" placeholder="Create a password (8+ characters)" autoComplete="new-password" minLength={8} required/>
          <button className="auth-secondary" type="submit">Create account</button>
        </form>
        <form action={resetPassword} className="reset-form"><input name="email" type="email" aria-label="Email for password reset" placeholder="Email for password reset" required/><button type="submit">Forgot password?</button></form>
        <div className="auth-footer"><Link href="/">← Back to dashboard preview</Link><span>Private by design</span></div>
      </section>
      <div className="auth-side-copy"><span>ATTENDENCE / 01</span><p>Every class counts.<br/>Make every one visible.</p><small>A calmer way to stay on track.</small></div>
    </main>
  );
}
