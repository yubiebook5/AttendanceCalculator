import Link from "next/link";
import { redirect } from "next/navigation";
import { createClient } from "../../lib/supabase/server";
import { signOut } from "../login/actions";
import { saveProfile } from "./actions";

export const metadata = { title: "Your account · Attendence" };

export default async function AccountPage({ searchParams }) {
  const params = await searchParams;
  let supabase;
  try {
    supabase = await createClient();
  } catch {
    redirect("/setup");
  }

  const { data: claimsData, error } = await supabase.auth.getClaims();
  const claims = claimsData?.claims;
  if (error || !claims?.sub) redirect("/login");

  const { data: profile } = await supabase
    .from("profiles")
    .select("display_name, timezone")
    .eq("id", claims.sub)
    .maybeSingle();

  return (
    <main className="placeholder-page">
      <Link href="/" className="back-link">← Dashboard</Link>
      <div className="auth-eyebrow">YOUR ACCOUNT</div>
      <h1>Your space.<br/><span>Your data.</span></h1>
      <p>Your attendance records are tied to this signed-in account. Other users cannot read or change your private records.</p>
      {params?.error && <div className="auth-alert error">{params.error}</div>}
      {params?.saved && <div className="auth-alert success">Profile updated.</div>}
      <section className="account-panel">
        <div className="account-identity"><div className="account-avatar">{(profile?.display_name || claims.email || "U").slice(0,1).toUpperCase()}</div><div><strong>{profile?.display_name || "Student account"}</strong><small>{claims.email}</small></div></div>
        <form action={saveProfile} className="auth-form account-form">
          <label htmlFor="display-name">Display name</label>
          <input id="display-name" name="display_name" type="text" maxLength={60} defaultValue={profile?.display_name ?? ""} placeholder="What should we call you?"/>
          <button className="auth-primary" type="submit">Save profile <span>→</span></button>
        </form>
        <div className="account-meta"><span>TIME ZONE</span><strong>{profile?.timezone || "Asia/Kolkata"}</strong></div>
        <form action={signOut}><button className="auth-secondary account-signout" type="submit">Sign out</button></form>
      </section>
    </main>
  );
}
