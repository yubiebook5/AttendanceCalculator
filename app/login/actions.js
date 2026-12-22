"use server";

import { revalidatePath } from "next/cache";
import { redirect } from "next/navigation";
import { createClient } from "../../lib/supabase/server";

function getCredentials(formData) {
  const email = String(formData.get("email") ?? "").trim().toLowerCase();
  const password = String(formData.get("password") ?? "");
  if (!email || !/^\S+@\S+\.\S+$/.test(email)) {
    redirect("/login?error=Enter%20a%20valid%20email%20address");
  }
  return { email, password };
}

export async function login(formData) {
  const { email, password } = getCredentials(formData);
  if (password.length < 1) redirect("/login?error=Enter%20your%20password");

  let supabase;
  try {
    supabase = await createClient();
  } catch {
    redirect("/setup");
  }

  const { error } = await supabase.auth.signInWithPassword({ email, password });
  if (error) redirect("/login?error=" + encodeURIComponent(error.message));

  revalidatePath("/", "layout");
  redirect("/");
}

export async function signup(formData) {
  const { email, password } = getCredentials(formData);
  if (password.length < 8) redirect("/login?error=Password%20must%20be%20at%20least%208%20characters");

  let supabase;
  try {
    supabase = await createClient();
  } catch {
    redirect("/setup");
  }

  const { error } = await supabase.auth.signUp({
    email,
    password,
    options: { emailRedirectTo: process.env.NEXT_PUBLIC_SITE_URL ? process.env.NEXT_PUBLIC_SITE_URL + "/auth/confirm" : undefined },
  });
  if (error) redirect("/login?error=" + encodeURIComponent(error.message));

  redirect("/login?message=Check%20your%20email%20to%20confirm%20your%20account");
}

export async function resetPassword(formData) {
  const email = String(formData.get("email") ?? "").trim().toLowerCase();
  if (!/^\S+@\S+\.\S+$/.test(email)) {
    redirect("/login?error=Enter%20a%20valid%20email%20address%20first");
  }

  let supabase;
  try {
    supabase = await createClient();
  } catch {
    redirect("/setup");
  }

  const redirectTo = process.env.NEXT_PUBLIC_SITE_URL
    ? process.env.NEXT_PUBLIC_SITE_URL + "/auth/callback?next=/auth/reset"
    : undefined;
  const { error } = await supabase.auth.resetPasswordForEmail(email, { redirectTo });
  if (error) redirect("/login?error=" + encodeURIComponent(error.message));
  redirect("/login?message=If%20that%20account%20exists%2C%20a%20reset%20email%20is%20on%20the%20way");
}

export async function signOut() {
  const supabase = await createClient();
  await supabase.auth.signOut();
  revalidatePath("/", "layout");
  redirect("/login");
}
