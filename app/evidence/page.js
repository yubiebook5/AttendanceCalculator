"use client";

import Link from "next/link";

const modules = [
  { id: "v1", title: "Module 1 — Basic C and attendance calculation", tag: "V1", objective: "Read the number of classes held and attended, validate the values, calculate the percentage and display the result.", steps: ["Start the program.", "Read classes held and classes attended.", "Check held > 0 and 0 ≤ attended ≤ held.", "Calculate (attended / held) × 100.", "Display the percentage and stop."], code: `float percentage = (float)attended / held * 100;\nprintf("Attendance = %.2f%%\\n", percentage);`, notes: ["held and attended use int because they count classes.", "percentage uses floating-point arithmetic to retain decimal precision.", "The cast to float prevents integer division."], output: "Example: 47 attended out of 55 held → 85.45%." },
  { id: "v2", title: "Module 2 — Decisions and repetition", tag: "V2", objective: "Use conditional statements to compare attendance with the selected target and repetition to process more than one subject or entry.", steps: ["Calculate the current percentage.", "Compare it with the selected target (75% or 85%).", "Display whether the target is reached.", "Repeat the operation while more subject entries remain."], code: `if (percentage >= target) {\n    printf("Target achieved");\n} else {\n    printf("Below target");\n}\n\nfor (int i = 0; i < subject_count; i++) {\n    /* process one subject */\n}`, notes: ["if/else selects a result based on a condition.", "The loop repeats a task using an index.", "The loop condition must stop before the array limit."], output: "Example: 47/55 is above 75% and also above 85%." },
  { id: "v3", title: "Module 3 — Functions and modular programming", tag: "V3", objective: "Separate the program into smaller functions and source/header files so each part has a clear responsibility.", steps: ["Keep attendance calculation in the attendance module.", "Keep timetable operations in the timetable module.", "Keep projection logic in the projection module.", "Declare shared function interfaces in header files.", "Compile the source files together."], code: `/* projection.h */\nint calculate_subject_projection(\n    const char *subject, AcademicDate as_of,\n    int classes_attended, int classes_held,\n    int target_percentage, AttendanceProjection *result\n);\n`, notes: ["A header file contains declarations and shared types.", "A .c file contains function definitions.", "Small modules are easier to test and maintain."], output: "Project source modules include main, academic_calendar, timetable, attendance and projection." },
  { id: "v4", title: "Module 4 — Arrays and strings", tag: "V4", objective: "Represent a collection of subject names and process the entries using an index.", steps: ["Declare a fixed-size subject array.", "Store each subject name as a C string.", "Use a loop to visit each array element.", "Keep the index within the valid range."], code: `#define SUBJECT_COUNT 5\nchar subjects[SUBJECT_COUNT][20] = {\n    "Maths", "Physics", "PSC", "PSC LAB", "CAED"\n};\n\nfor (int i = 0; i < SUBJECT_COUNT; i++) {\n    printf("%s\\n", subjects[i]);\n}`, notes: ["Array indices begin at 0.", "For five entries, valid indices are 0 through 4.", "A 20-character char array can store at most 19 visible characters plus the terminating \\0.", "PSC and PSC LAB are separate subject entries."], output: "Illustrative output: Maths, Physics, PSC, PSC LAB and CAED, each on a separate line.", caveat: "The short listing on this page is a teaching illustration for the report. Use the actual repository source as the authority for the exact implementation." },
  { id: "v5", title: "Module 5 — Structures, typedef and pointers", tag: "V5", objective: "Group related data in structures and pass a pointer to a result structure so a function can update multiple projection values.", steps: ["Define AcademicDate to group year, month and day.", "Define AttendanceProjection for projection results.", "Pass the address of a valid result structure to the calculation function.", "Access structure members through the pointer using ->."], code: `typedef struct {\n    int year, month, day;\n} AcademicDate;\n\ntypedef struct {\n    int classes_held_so_far, classes_remaining;\n    int estimated_present, estimated_absent;\n    int max_future_absences, future_classes_to_attend;\n    int target_reachable;\n    double estimated_current_percentage;\n    double projected_percentage_at_limit;\n} AttendanceProjection;\n`, notes: ["The actual project declares both AcademicDate and AttendanceProjection.", "The projection function receives AttendanceProjection *result.", "The -> operator accesses a member through a structure pointer.", "Check pointers and input values before using them."], output: "The result structure carries remaining classes, future attendance estimates, target reachability and percentage values." }
];

function Pill({ children }) { return <span className="ev-pill">{children}</span>; }

export default function EvidenceHub() {
  return (
    <main className="ev-shell">
      <header className="ev-top"><Link href="/">← Back to Attendly</Link><span>PROJECT DOCUMENTATION</span></header>
      <section className="ev-hero">
        <Pill>CCA · PROGRAMMING IN C · SEMESTER I</Pill>
        <h1>Technical <em>Evidence</em></h1>
        <p>A visual guide to the five development modules, the program flow, test cases and build instructions for the Smart Student Attendance Calculator.</p>
        <div className="ev-meta"><span>Team project</span><span>AI/ML-1</span><span>GTK4 · C · GCC</span></div>
      </section>
      <nav className="ev-nav" aria-label="Evidence pages">
        <a href="#overview">Overview</a>{modules.map(m => <a key={m.id} href={'#'+m.id}>{m.tag}</a>)}<a href="#testing">Testing</a><a href="#build">Build & run</a><a href="#quality">Quality</a>
      </nav>
      <section id="overview" className="ev-section">
        <div className="ev-kicker">01 / PROJECT OVERVIEW</div><h2>One problem, developed in stages.</h2>
        <p>The application is designed to calculate attendance separately for each subject and estimate how future timetable sessions affect a selected attendance target. It keeps PSC and PSC LAB separate.</p>
        <div className="ev-grid">
          <article><small>INPUT</small><h3>Attendance details</h3><p>Subject, classes attended, classes held, date and target percentage.</p></article>
          <article><small>PROCESS</small><h3>Calculation + projection</h3><p>Validate values, calculate the current percentage and count remaining timetable sessions.</p></article>
          <article><small>OUTPUT</small><h3>Clear attendance status</h3><p>Current percentage, remaining classes, target reachability and possible future absences.</p></article>
        </div>
        <div className="ev-formula">Attendance (%) = <strong>Classes attended ÷ Classes held × 100</strong></div>
      </section>
      {modules.map((m,i) => <section id={m.id} className="ev-section ev-module" key={m.id}>
        <div className="ev-module-head"><Pill>{m.tag}</Pill><span>DEVELOPMENT STAGE 0{i+1}</span></div>
        <h2>{m.title}</h2><p>{m.objective}</p>
        <div className="ev-grid ev-two"><article><h3>Algorithm / steps</h3><ol>{m.steps.map(s=><li key={s}>{s}</li>)}</ol></article><article><h3>Key concepts</h3><ul>{m.notes.map(s=><li key={s}>{s}</li>)}</ul></article></div>
        <div className="ev-code-head">C LANGUAGE · {m.tag} <span>CODE EXAMPLE</span></div><pre><code>{m.code}</code></pre>
        <div className="ev-output"><strong>Example / result</strong><p>{m.output}</p></div>
        {m.caveat && <p className="ev-note">{m.caveat}</p>}
      </section>)}
      <section id="testing" className="ev-section">
        <div className="ev-kicker">07 / VALIDATION</div><h2>Test cases to execute and record</h2>
        <p>These are planned test inputs and expected outcomes. Enter the actual output and Pass/Fail result only after running the C application.</p>
        <div className="ev-table-wrap"><table><thead><tr><th>ID</th><th>Input</th><th>Expected result</th><th>Actual result</th></tr></thead><tbody>
          <tr><td>T1</td><td>47 attended / 55 held</td><td>85.45%</td><td>Record after run</td></tr>
          <tr><td>T2</td><td>0 attended / 10 held</td><td>0%</td><td>Record after run</td></tr>
          <tr><td>T3</td><td>10 attended / 10 held</td><td>100%</td><td>Record after run</td></tr>
          <tr><td>T4</td><td>11 attended / 10 held</td><td>Invalid input</td><td>Record after run</td></tr>
          <tr><td>T5</td><td>0 classes held</td><td>Calculation rejected</td><td>Record after run</td></tr>
          <tr><td>T6</td><td>One subject, date and target</td><td>Projection and target status shown</td><td>Record after run</td></tr>
        </tbody></table></div>
        <p className="ev-note">A screenshot of this documentation page is not proof that the C program passed a test. Capture the real application output separately for the report.</p>
      </section>
      <section id="build" className="ev-section">
        <div className="ev-kicker">08 / COMPILATION</div><h2>Compile and run the GTK4 application</h2>
        <p>The repository includes a Makefile. From the project root in the MSYS2 UCRT64 terminal, with GCC and GTK4 development packages installed:</p>
        <div className="ev-code-head">BUILD COMMAND</div><pre><code>make</code></pre>
        <div className="ev-code-head">RUN COMMAND</div><pre><code>./AttendanceCalculator.exe</code></pre>
        <p>To remove generated object files and the executable:</p><pre><code>make clean</code></pre>
        <div className="ev-output"><strong>Environment</strong><p>GCC · GTK4 · pkg-config · MSYS2 UCRT64 (Windows)</p></div>
      </section>
      <section id="quality" className="ev-section">
        <div className="ev-kicker">09 / PROGRAM QUALITY</div><h2>Review before submission</h2>
        <div className="ev-checks">{["Application compiles without errors","Meaningful variable and function names are used","Input values are validated","Array bounds are respected","Pointers refer to valid structures before use","Functions have clear responsibilities","Output is readable and consistent"].map(s=><div key={s}><span>□</span>{s}</div>)}</div>
        <h3>Known limitations and future scope</h3><p>Projection accuracy depends on the attendance values entered and the timetable/calendar configured in the application. The C program does not connect to the college's official attendance records. Possible extensions include saving records online, reminders, mobile support and official-system integration.</p>
      </section>
      <footer className="ev-footer"><span>SMART STUDENT ATTENDANCE CALCULATOR</span><span>TECHNICAL DOCUMENTATION · CCA</span></footer>
      <style jsx>{`
        .ev-shell{--ink:#edf4ff;--muted:#9eacc3;--line:rgba(155,183,220,.16);max-width:1120px;margin:auto;padding:26px 34px 70px;color:var(--ink)}
        .ev-top{display:flex;justify-content:space-between;align-items:center;color:var(--muted);font-size:11px;letter-spacing:.16em}.ev-top a{color:#a7d9ee;text-decoration:none;font-size:13px;letter-spacing:0}
        .ev-hero{padding:76px 0 48px;border-bottom:1px solid var(--line)}.ev-pill{display:inline-flex;border:1px solid rgba(119,205,229,.3);background:rgba(70,167,195,.1);color:#9fe4f3;border-radius:999px;padding:7px 12px;font-size:10px;font-weight:700;letter-spacing:.12em}
        .ev-hero h1{font-size:clamp(48px,8vw,86px);letter-spacing:-.065em;line-height:.98;margin:24px 0 18px}.ev-hero h1 em{font-style:normal;color:#80d5e7}.ev-hero p{max-width:650px;color:var(--muted);font-size:17px;line-height:1.8}.ev-meta{display:flex;gap:10px;flex-wrap:wrap;margin-top:28px}.ev-meta span{border:1px solid var(--line);padding:9px 13px;border-radius:10px;color:#bdcce0;font-size:12px}
        .ev-nav{position:sticky;top:8px;z-index:5;display:flex;gap:7px;flex-wrap:wrap;padding:12px 0;background:rgba(9,17,31,.9);backdrop-filter:blur(16px)}.ev-nav a{color:#c5d3e5;text-decoration:none;border:1px solid var(--line);border-radius:9px;padding:9px 12px;font-size:12px}.ev-nav a:hover{background:rgba(106,195,218,.13);border-color:#69bed2}
        .ev-section{padding:58px 0;border-bottom:1px solid var(--line);scroll-margin-top:90px}.ev-kicker{font-size:10px;letter-spacing:.18em;color:#7dc8dc;font-weight:800}.ev-section h2{font-size:clamp(27px,4vw,42px);letter-spacing:-.04em;margin:13px 0}.ev-section>p{color:var(--muted);line-height:1.8;max-width:820px}.ev-grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:13px;margin:25px 0}.ev-grid article{background:rgba(21,37,59,.7);border:1px solid var(--line);border-radius:16px;padding:20px}.ev-grid small{font-size:10px;color:#7fcde0;letter-spacing:.14em}.ev-grid h3{font-size:16px;margin:10px 0}.ev-grid p,.ev-grid li{color:#aebed2;font-size:13px;line-height:1.75}.ev-two{grid-template-columns:1fr 1fr}.ev-grid ol,.ev-grid ul{padding-left:20px}.ev-grid li{padding:3px 0}.ev-formula{margin-top:25px;border:1px solid rgba(119,205,229,.24);background:rgba(70,167,195,.08);border-radius:14px;padding:22px;color:#b8c9dc}.ev-formula strong{color:#9ce5f1;margin-left:10px}
        .ev-module-head{display:flex;align-items:center;gap:13px;color:#879bb5;font-size:10px;letter-spacing:.15em}.ev-code-head{display:flex;justify-content:space-between;color:#8ed8e8;font-size:10px;letter-spacing:.15em;margin:24px 0 8px}.ev-code-head span{color:#8192aa}pre{overflow:auto;background:#07101d;border:1px solid var(--line);border-radius:14px;padding:20px;color:#d2e6f4;font:13px/1.75 ui-monospace,SFMono-Regular,Consolas,monospace}.ev-output{border-left:3px solid #70c8dc;background:rgba(70,167,195,.08);padding:14px 18px;margin-top:18px;border-radius:0 12px 12px 0}.ev-output strong{font-size:12px;color:#9ee4f0}.ev-output p{margin:6px 0 0;color:#c0d0e1;font-size:13px}.ev-note{color:#e2c98f!important;font-size:12px!important;border:1px solid rgba(226,201,143,.2);border-radius:10px;padding:12px 15px;margin-top:16px}
        .ev-table-wrap{overflow:auto;margin-top:24px;border:1px solid var(--line);border-radius:14px}table{width:100%;border-collapse:collapse;min-width:620px;text-align:left}th,td{padding:15px 16px;border-bottom:1px solid var(--line);font-size:12px}th{color:#83ccdf;background:rgba(30,55,79,.55);letter-spacing:.08em}td{color:#c0cede}tr:last-child td{border-bottom:0}.ev-checks{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:25px 0}.ev-checks div{border:1px solid var(--line);border-radius:10px;padding:13px;color:#c1cede;font-size:13px}.ev-checks span{color:#7ed0e1;margin-right:10px}.ev-footer{display:flex;justify-content:space-between;gap:15px;padding-top:26px;color:#71839b;font-size:9px;letter-spacing:.14em}
        @media(max-width:700px){.ev-shell{padding:20px 18px 50px}.ev-hero{padding:55px 0 35px}.ev-grid,.ev-two,.ev-checks{grid-template-columns:1fr}.ev-nav{top:0}.ev-footer{flex-direction:column}}
      `}</style>
    </main>
  );
}
