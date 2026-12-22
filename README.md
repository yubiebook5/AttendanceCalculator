# Attendence Calculator

A responsive attendance tracker for students. This repository is transitioning from a GTK4/C desktop application to a Next.js web application.

## Current web foundation

- **Framework:** Next.js 16.5.3
- **UI:** React 19.3.1 and a responsive dark-first CSS design system
- **Auth/database integration:** Supabase SSR clients and email-auth actions scaffolded
- **Hosting target:** Vercel
- **Node.js:** 22 or later

The current web implementation is in the root-level `app/`, `lib/` and `supabase/` directories. The original GTK4/C desktop implementation remains intact in `src/` and the original `main` branch.

## Features scaffolded

- Dashboard preview and account screen
- Email/password sign-in and account creation
- Email confirmation and password recovery callbacks
- Subject, timetable, calculator and history sections
- Supabase browser/server clients and session refresh proxy
- Initial Postgres schema with per-user Row Level Security
- Imported AIML-1 Semester 1 timetable and projection logic
- Pure attendance calculation regression tests

Supabase is not connected yet. The dashboard figures are demonstration values; they are not stored in a user account.

## Local development

Copy `.env.example` to `.env.local` and add credentials from a **dedicated Attendence Supabase project**. See [SETUP.md](./SETUP.md) for the complete steps.

```bash
npm install
npm run dev
```

Open http://localhost:3000.

## Tests

```bash
npm test
```

## Desktop implementation

The original GTK4/C source files and Makefile remain under `src/` and at the repository root. They are retained as a backup while the web version is developed on the `web-rebuild` branch.
