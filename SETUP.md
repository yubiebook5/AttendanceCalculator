# Local and Supabase setup

## Current status

The UI, routes, Supabase client helpers, email-auth server actions and initial database schema are scaffolded. The live Supabase project has **not** been connected, and no user data is stored yet.

## 1. Create a dedicated Supabase project

Create a new project for Attendence. Do not reuse a project belonging to another application. This keeps the attendance data, auth users and access policies isolated.

## 2. Configure local environment

Copy `.env.example` to `.env.local`, then fill in:

- `NEXT_PUBLIC_SUPABASE_URL`: Project URL from Supabase Connect.
- `NEXT_PUBLIC_SUPABASE_PUBLISHABLE_KEY`: Publishable key from Supabase Connect.
- `NEXT_PUBLIC_SITE_URL`: `http://localhost:3000` locally.

Never put a Supabase secret/service-role key in a `NEXT_PUBLIC_` variable or browser code.

## 3. Create database tables

Open the new project's SQL Editor and run the contents of:

`supabase/migrations/20261222000000_attendance_foundation.sql`

The migration creates profiles, semesters, subjects, timetable slots and individual attendance records. Row Level Security is enabled, and user-owned records are scoped to the signed-in user's auth ID.

## 4. Configure email confirmation

In Supabase Authentication settings:

- Set the Site URL to your local URL while testing.
- Add your Vercel production URL to the allowed redirect URLs.
- Keep email confirmation enabled.
- Update the Confirm signup email template to use the token-hash callback route: `{{ .SiteURL }}/auth/confirm?token_hash={{ .TokenHash }}&type=email`.

For password reset, allow the callback URL `/auth/callback` and use `/auth/callback?next=/auth/reset` as the password recovery redirect.

## 5. Run locally

Use Node.js 22 or later:

```bash
npm install
npm run dev
```

Visit http://localhost:3000. Run the pure calculation tests with `npm test`.

## 6. Deploy on Vercel

Import the GitHub repository and select the `web-rebuild` branch for the first preview deployment. Add the same three environment variables in Vercel Project Settings. Add the Vercel deployment URL to Supabase Auth's allowed redirect URLs.

Do not switch production traffic or merge into `main` until the preview build and auth/data tests pass.

## Next implementation tasks

- Finish the password reset callback/page.
- Add protected account routes and profile management.
- Connect the dashboard to the authenticated user's semesters and subjects.
- Build subject CRUD, timetable CRUD and attendance recording.
- Verify RLS policies using two separate test accounts.
- Port the existing timetable and projection rules from the C implementation and test them against known examples.
