const subjects = [
  { code: "MAT", name: "Mathematics", attended: 47, total: 55, color: "mint" },
  { code: "PHY", name: "Physics", attended: 0, total: 0, color: "blue" },
  { code: "PSC", name: "Programming in C", attended: 0, total: 0, color: "violet" },
  { code: "PSC LAB", name: "Programming in C Lab", attended: 0, total: 0, color: "orange" },
];

function Icon({ name }) {
  const paths = {
    grid: <><rect x="3" y="3" width="7" height="7" rx="2"/><rect x="14" y="3" width="7" height="7" rx="2"/><rect x="3" y="14" width="7" height="7" rx="2"/><rect x="14" y="14" width="7" height="7" rx="2"/></>,
    book: <><path d="M4 5.5A2.5 2.5 0 0 1 6.5 3H20v16H6.5A2.5 2.5 0 0 0 4 21z"/><path d="M4 5.5v15.5M8 7h8"/></>,
    calendar: <><rect x="3" y="5" width="18" height="16" rx="2"/><path d="M16 3v4M8 3v4M3 10h18"/></>,
    chart: <><path d="M4 19V5M4 19h17"/><path d="m7 15 4-4 3 2 6-7"/></>,
    clock: <><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></>,
    arrow: <><path d="M5 12h14M13 6l6 6-6 6"/></>,
    plus: <><path d="M12 5v14M5 12h14"/></>,
    search: <><circle cx="10.8" cy="10.8" r="6.8"/><path d="m16 16 4.5 4.5"/></>,
    bell: <><path d="M18 8a6 6 0 0 0-12 0c0 7-3 7-3 9h18c0-2-3-2-3-9M10 21h4"/></>,
  };
  return <svg viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" strokeWidth="1.7" strokeLinecap="round" strokeLinejoin="round">{paths[name]}</svg>;
}

function SidebarLink({ icon, children, active = false, href = "/" }) {
  return <a className={`nav-link ${active ? "active" : ""}`} href={href}><Icon name={icon}/><span>{children}</span></a>;
}

function SubjectRow({ subject }) {
  const percent = subject.total ? (subject.attended / subject.total) * 100 : 0;
  return (
    <div className="subject-row">
      <div className={`subject-icon ${subject.color}`}>{subject.code.slice(0, 2)}</div>
      <div className="subject-info">
        <div className="subject-name-line"><strong>{subject.name}</strong><span>{subject.total ? `${percent.toFixed(1)}%` : "Not set up"}</span></div>
        <div className="progress-track"><div className={`progress-fill ${subject.color}`} style={{ width: `${percent}%` }}/></div>
        <small>{subject.total ? `${subject.attended} attended · ${subject.total} conducted` : "Add your attendance to get started"}</small>
      </div>
      <button className="icon-button" aria-label={`Open ${subject.name}`}><Icon name="arrow"/></button>
    </div>
  );
}

export default function Home() {
  return (
    <main className="app-shell">
      <aside className="sidebar">
        <a className="brand" href="#"><span className="brand-mark"><Icon name="chart"/></span><span>attend<span className="brand-light">ence</span></span></a>
        <div className="workspace-label">WORKSPACE</div>
        <nav className="main-nav">
          <SidebarLink icon="grid" active>Overview</SidebarLink>
          <SidebarLink icon="book" href="/subjects">My subjects</SidebarLink>
          <SidebarLink icon="calendar" href="/timetable">Timetable</SidebarLink>
          <SidebarLink icon="chart" href="/calculator">Calculator</SidebarLink>
          <SidebarLink icon="clock" href="/history">History</SidebarLink>
        </nav>
        <div className="sidebar-bottom">
          <div className="semester-card"><span className="semester-dot"/> <span>SEMESTER 1</span><strong>AIML · 2025 scheme</strong></div>
          <a className="profile" href="/account"><div className="avatar">Y</div><div><strong>Your account</strong><small>Profile and sign out</small></div><span className="profile-more">···</span></a>
        </div>
      </aside>

      <section className="main-panel">
        <header className="topbar">
          <div className="breadcrumb">Workspace <span>/</span> Overview</div>
          <div className="top-actions"><a className="login-top-link" href="/login">Sign in</a><button className="icon-button" aria-label="Search"><Icon name="search"/></button><button className="icon-button" aria-label="Notifications"><Icon name="bell"/></button><button className="theme-button">◐ <span>Appearance</span></button></div>
        </header>

        <div className="content">
          <section className="welcome-row">
            <div><div className="eyebrow"><span className="live-dot"/> YOUR ACADEMIC COMMAND CENTRE</div><h1>Stay on top of<br/><span>every class.</span></h1><p>One clear picture of your attendance, your timetable and what comes next.</p></div>
            <a className="primary-button" href="/subjects"><Icon name="plus"/> Add attendance</a>
          </section>

          <div className="preview-note">DESIGN PREVIEW <span>Sample figures only — your personal data will appear after you sign in.</span></div>

          <section className="stats-grid">
            <article className="stat-card featured"><div className="stat-top"><span>Overall attendance</span><span className="stat-icon"><Icon name="chart"/></span></div><div className="stat-value">85.5<span>%</span></div><div className="stat-foot"><span className="status-pill good">On track</span><span>Across tracked subjects</span></div><div className="stat-spark"><i/><i/><i/><i/><i/><i/><i/><i/><i/><i/><i/><i/></div></article>
            <article className="stat-card"><div className="stat-top"><span>Classes attended</span><span className="stat-icon blue"><Icon name="book"/></span></div><div className="stat-value">47</div><div className="stat-foot"><span>Of 55 conducted</span></div><div className="mini-bar"><span style={{width:"85.45%"}}/></div></article>
            <article className="stat-card"><div className="stat-top"><span>Attendance target</span><span className="stat-icon violet">◎</span></div><div className="stat-value">85<span>%</span></div><div className="stat-foot"><span>Your selected minimum</span></div><div className="target-line"><span/><b>Target met</b></div></article>
          </section>

          <section className="dashboard-grid">
            <article className="panel-card subjects-card">
              <div className="panel-heading"><div><h2>Subject overview</h2><p>Keep an eye on every subject, individually.</p></div><a className="text-button" href="/subjects">All subjects <Icon name="arrow"/></a></div>
              <div className="subject-list">{subjects.map((subject) => <SubjectRow key={subject.code} subject={subject}/>)}</div>
              <a className="add-subject" href="/subjects"><Icon name="plus"/> Add a subject</a>
            </article>
            <article className="panel-card schedule-card">
              <div className="panel-heading"><div><h2>Coming up</h2><p>Your next scheduled classes.</p></div><span className="date-chip">TODAY</span></div>
              <div className="empty-schedule"><div className="empty-icon"><Icon name="calendar"/></div><strong>Your timetable starts here</strong><p>Add your weekly schedule to see upcoming classes and keep your attendance in sync.</p><button className="secondary-button">Set up timetable <Icon name="arrow"/></button></div>
            </article>
          </section>
          <footer className="footer-note">Built to make every class count <span>·</span> Attendance, made clearer.</footer>
        </div>
      </section>
    </main>
  );
}
