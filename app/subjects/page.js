"use client";

import { useCallback, useEffect, useMemo, useState } from "react";
import Link from "next/link";
import { useRouter } from "next/navigation";
import { createClient } from "../../lib/supabase/client";
import { defaultSubjects } from "../../lib/attendance/timetable";

export default function SubjectsPage() {
  const router = useRouter();
  const supabase = useMemo(() => createClient(), []);
  const [user, setUser] = useState(null);
  const [subjects, setSubjects] = useState([]);
  const [records, setRecords] = useState([]);
  const [loading, setLoading] = useState(true);
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState("");
  const [message, setMessage] = useState("");
  const [name, setName] = useState("");
  const [code, setCode] = useState("");
  const [target, setTarget] = useState("75");
  const [date, setDate] = useState(new Date().toISOString().slice(0, 10));

  const loadData = useCallback(async (activeUser) => {
    const [{ data: subjectRows, error: subjectError }, { data: recordRows, error: recordError }] = await Promise.all([
      supabase.from("subjects").select("*").eq("user_id", activeUser.id).order("created_at"),
      supabase.from("attendance_records").select("*").eq("user_id", activeUser.id).order("class_date", { ascending: false }),
    ]);
    if (subjectError) throw subjectError;
    if (recordError) throw recordError;
    let rows = subjectRows ?? [];
    if (rows.length === 0) {
      const starterRows = defaultSubjects.map((item) => ({
        user_id: activeUser.id, code: item.code, name: item.name, target_percentage: 75,
      }));
      const { data: seeded, error: seedError } = await supabase.from("subjects").insert(starterRows).select("*");
      if (seedError) throw seedError;
      rows = seeded ?? [];
    }
    setSubjects(rows);
    setRecords(recordRows ?? []);
  }, [supabase]);

  useEffect(() => {
    let active = true;
    async function init() {
      try {
        const { data: { user: currentUser }, error: authError } = await supabase.auth.getUser();
        if (authError) throw authError;
        if (!currentUser) { router.replace("/login?next=/subjects"); return; }
        if (!active) return;
        setUser(currentUser);
        await loadData(currentUser);
      } catch (err) {
        if (active) setError(err.message || "Could not load your attendance data.");
      } finally {
        if (active) setLoading(false);
      }
    }
    init();
    return () => { active = false; };
  }, [supabase, router, loadData]);

  const statsFor = (subjectId) => {
    const own = records.filter((r) => r.subject_id === subjectId);
    const present = own.filter((r) => r.status === "present").length;
    return { present, total: own.length, absent: own.length - present, percent: own.length ? (present / own.length) * 100 : 0 };
  };

  async function addSubject(event) {
    event.preventDefault();
    if (!user || !name.trim() || !code.trim()) return;
    setBusy(true); setError(""); setMessage("");
    const { data, error: insertError } = await supabase.from("subjects").insert({
      user_id: user.id, name: name.trim(), code: code.trim().toUpperCase(), target_percentage: Number(target),
    }).select("*").single();
    if (insertError) setError(insertError.message);
    else { setSubjects((old) => [...old, data]); setName(""); setCode(""); setMessage("Subject added."); }
    setBusy(false);
  }

  async function updateTarget(subject, value) {
    const next = Number(value);
    if (!Number.isFinite(next) || next < 1 || next > 100) return;
    const { data, error: updateError } = await supabase.from("subjects").update({ target_percentage: next }).eq("id", subject.id).eq("user_id", user.id).select("*").single();
    if (updateError) setError(updateError.message);
    else setSubjects((old) => old.map((item) => item.id === subject.id ? data : item));
  }

  async function recordClass(subject, status) {
    if (!user) return;
    setBusy(true); setError(""); setMessage("");
    const { data, error: insertError } = await supabase.from("attendance_records").insert({
      user_id: user.id, subject_id: subject.id, class_date: date, status,
    }).select("*").single();
    if (insertError) setError(insertError.message);
    else { setRecords((old) => [data, ...old]); setMessage(status === "present" ? "Present recorded." : "Absence recorded."); }
    setBusy(false);
  }

  async function deleteSubject(subject) {
    if (!window.confirm(`Delete ${subject.name} and its attendance history?`)) return;
    setBusy(true); setError(""); setMessage("");
    const { error: deleteError } = await supabase.from("subjects").delete().eq("id", subject.id).eq("user_id", user.id);
    if (deleteError) setError(deleteError.message);
    else { setSubjects((old) => old.filter((item) => item.id !== subject.id)); setRecords((old) => old.filter((item) => item.subject_id !== subject.id)); setMessage("Subject deleted."); }
    setBusy(false);
  }

  return (
    <main className="placeholder-page subjects-live-page">
      <Link href="/" className="back-link">← Dashboard</Link>
      <div className="auth-eyebrow">YOUR SEMESTER · AIML-1</div>
      <h1>Every subject,<br/><span>one place.</span></h1>
      <p>Manage subjects, set individual attendance targets and record each class. Your data is saved to your account.</p>
      {loading ? <p className="subjects-feedback">Loading your account and subjects…</p> : null}
      {error ? <div className="subjects-alert error" role="alert">{error}</div> : null}
      {message ? <div className="subjects-alert success" role="status">{message}</div> : null}
      {!loading && user ? <>
        <form className="subject-add-form" onSubmit={addSubject}>
          <div className="subject-form-title">ADD A SUBJECT</div>
          <div className="subject-form-fields">
            <label>Subject name<input value={name} onChange={(e) => setName(e.target.value)} placeholder="e.g. Engineering Mathematics" required /></label>
            <label>Code<input value={code} onChange={(e) => setCode(e.target.value)} placeholder="e.g. MAT" required /></label>
            <label>Target %<input type="number" min="1" max="100" step="0.5" value={target} onChange={(e) => setTarget(e.target.value)} required /></label>
            <button className="subject-action primary" disabled={busy}>Add subject</button>
          </div>
        </form>
        <div className="subject-record-date"><label htmlFor="class-date">Class date</label><input id="class-date" type="date" value={date} onChange={(e) => setDate(e.target.value)} /></div>
        <div className="live-subject-list">
          {subjects.map((subject) => {
            const stats = statsFor(subject.id);
            return <article className="live-subject-card" key={subject.id}>
              <div className="live-subject-heading"><div><strong>{subject.name}</strong><small>{subject.code}</small></div><button className="subject-delete" type="button" disabled={busy} onClick={() => deleteSubject(subject)}>Delete</button></div>
              <div className="live-subject-stats"><div><strong>{stats.percent.toFixed(1)}%</strong><small>Attendance</small></div><div><strong>{stats.present}</strong><small>Present</small></div><div><strong>{stats.absent}</strong><small>Absent</small></div><div><strong>{stats.total}</strong><small>Recorded</small></div></div>
              <div className="live-subject-bar"><span style={{ width: stats.percent + "%" }} /></div>
              <label className="target-control">Target <select value={subject.target_percentage} onChange={(e) => updateTarget(subject, e.target.value)}>{[60,65,70,75,80,85,90,95,100].map((n) => <option key={n} value={n}>{n}%</option>)}</select></label>
              <div className="record-actions"><button type="button" disabled={busy} onClick={() => recordClass(subject, "present")}>＋ Present</button><button type="button" disabled={busy} onClick={() => recordClass(subject, "absent")}>＋ Absent</button></div>
            </article>;
          })}
        </div>
        <p className="subjects-security-note">Signed in as {user.email}. Attendance records are private to your account through Supabase Row Level Security.</p>
      </> : null}
    </main>
  );
}
