# Attendence Calculator

The repository is being expanded from a GTK4/C desktop attendance calculator into a responsive web application.

## Web application

- **Framework:** Next.js 16.5.3
- **UI:** React 19.3.1 with a custom responsive CSS design system
- **Hosting target:** Vercel
- **Authentication and database:** Supabase (to be connected in a later stage)

The web application currently lives in the root-level `app/` directory. The existing C/GTK desktop implementation remains intact in `src/` on this branch and on `main`; it has not been overwritten.

## Development

Requires Node.js 20.9 or later.

```bash
npm install
npm run dev
```

Open http://localhost:3000.

## Planned application areas

- Account sign-in and personal data
- Subject-by-subject attendance
- Weekly timetable
- Manual attendance recording
- Semester calendar and attendance projections
- Attendance history and exports

## Existing desktop implementation

The original GTK4/C files remain under `src/`. The existing `Makefile` is retained for the desktop build.
