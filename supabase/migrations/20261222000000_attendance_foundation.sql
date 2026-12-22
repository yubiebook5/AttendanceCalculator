-- Attendence: initial user-owned attendance schema.
-- Run this in the SQL Editor of a NEW Supabase project dedicated to this app.
-- Every user-owned table has RLS enabled and policies scoped to auth.uid().

create extension if not exists pgcrypto;

create table if not exists public.profiles (
  id uuid primary key references auth.users(id) on delete cascade,
  display_name text,
  timezone text not null default 'Asia/Kolkata',
  created_at timestamptz not null default now(),
  updated_at timestamptz not null default now()
);

create table if not exists public.semesters (
  id uuid primary key default gen_random_uuid(),
  user_id uuid not null references auth.users(id) on delete cascade,
  name text not null,
  scheme text,
  branch text,
  section text,
  classroom text,
  start_date date,
  attendance_freeze_date date,
  end_date date,
  default_target numeric(5,2) not null default 85.00 check (default_target > 0 and default_target <= 100),
  is_active boolean not null default false,
  created_at timestamptz not null default now(),
  updated_at timestamptz not null default now(),
  unique (id, user_id)
);

create table if not exists public.subjects (
  id uuid primary key default gen_random_uuid(),
  user_id uuid not null references auth.users(id) on delete cascade,
  semester_id uuid not null,
  code text not null,
  name text not null,
  target_percentage numeric(5,2) not null default 85.00 check (target_percentage > 0 and target_percentage <= 100),
  color text not null default 'mint',
  weekly_periods numeric(5,2) not null default 0 check (weekly_periods >= 0),
  is_active boolean not null default true,
  created_at timestamptz not null default now(),
  updated_at timestamptz not null default now(),
  unique (id, user_id),
  unique (id, user_id, semester_id),
  foreign key (semester_id, user_id) references public.semesters(id, user_id) on delete cascade
);

create table if not exists public.timetable_slots (
  id uuid primary key default gen_random_uuid(),
  user_id uuid not null references auth.users(id) on delete cascade,
  semester_id uuid not null,
  subject_id uuid not null,
  weekday smallint not null check (weekday between 1 and 7),
  period_index smallint not null check (period_index > 0),
  start_time time,
  end_time time,
  room text,
  session_label text,
  periods_count numeric(4,2) not null default 1 check (periods_count > 0),
  created_at timestamptz not null default now(),
  foreign key (semester_id, user_id) references public.semesters(id, user_id) on delete cascade,
  foreign key (subject_id, user_id, semester_id) references public.subjects(id, user_id, semester_id) on delete cascade
);

create table if not exists public.attendance_records (
  id uuid primary key default gen_random_uuid(),
  user_id uuid not null references auth.users(id) on delete cascade,
  semester_id uuid not null,
  subject_id uuid not null,
  class_date date not null,
  period_index smallint not null default 1 check (period_index > 0),
  status text not null check (status in ('present', 'absent', 'cancelled')),
  periods_count numeric(4,2) not null default 1 check (periods_count > 0),
  note text,
  recorded_at timestamptz not null default now(),
  updated_at timestamptz not null default now(),
  unique (user_id, subject_id, class_date, period_index),
  foreign key (semester_id, user_id) references public.semesters(id, user_id) on delete cascade,
  foreign key (subject_id, user_id, semester_id) references public.subjects(id, user_id, semester_id) on delete cascade
);

create index if not exists semesters_user_active_idx on public.semesters(user_id, is_active);
create index if not exists subjects_user_semester_idx on public.subjects(user_id, semester_id);
create index if not exists timetable_user_weekday_idx on public.timetable_slots(user_id, weekday);
create index if not exists attendance_user_subject_date_idx on public.attendance_records(user_id, subject_id, class_date desc);

alter table public.profiles enable row level security;
alter table public.semesters enable row level security;
alter table public.subjects enable row level security;
alter table public.timetable_slots enable row level security;
alter table public.attendance_records enable row level security;

create policy "Users can read their own profile" on public.profiles
  for select to authenticated using ((select auth.uid()) = id);
create policy "Users can create their own profile" on public.profiles
  for insert to authenticated with check ((select auth.uid()) = id);
create policy "Users can update their own profile" on public.profiles
  for update to authenticated using ((select auth.uid()) = id) with check ((select auth.uid()) = id);

create policy "Users manage their own semesters" on public.semesters
  for all to authenticated using ((select auth.uid()) = user_id) with check ((select auth.uid()) = user_id);
create policy "Users manage their own subjects" on public.subjects
  for all to authenticated using ((select auth.uid()) = user_id) with check (
    (select auth.uid()) = user_id
    and exists (select 1 from public.semesters s where s.id = semester_id and s.user_id = (select auth.uid()))
  );
create policy "Users manage their own timetable" on public.timetable_slots
  for all to authenticated using ((select auth.uid()) = user_id) with check (
    (select auth.uid()) = user_id
    and exists (select 1 from public.semesters s where s.id = semester_id and s.user_id = (select auth.uid()))
    and exists (select 1 from public.subjects s where s.id = subject_id and s.user_id = (select auth.uid()))
  );
create policy "Users manage their own attendance" on public.attendance_records
  for all to authenticated using ((select auth.uid()) = user_id) with check (
    (select auth.uid()) = user_id
    and exists (select 1 from public.semesters s where s.id = semester_id and s.user_id = (select auth.uid()))
    and exists (select 1 from public.subjects s where s.id = subject_id and s.user_id = (select auth.uid()))
  );

grant usage on schema public to authenticated;
grant select, insert, update, delete on public.profiles, public.semesters, public.subjects, public.timetable_slots, public.attendance_records to authenticated;
