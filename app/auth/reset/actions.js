"use server";

import { redirect } from "next/navigation";
import { createClient } from "../../../lib/supabase/server";

export async function updatePassword(formData) {
  const password = String(formData.get("password") ?? "");
  if (password.length < 8) redirect("/auth/reset?error=Password%20must%20be%20at%20least%208%20characters");

  let supabase;
  try {
    supabase = await createClient();
  } catch {
    redirect("/setup");
  }

  const { data, error: claimsError } = await supabase.auth.getClaims();
  if (claimsError || !data?.claims) {
    redirect("/login?error=Please%20open%20the%20password%20reset%20link%20again");
  }

  const { error } = await supabase.auth.updateUser({ password });
  if (error) redirect("/auth/reset?error=" + encodeURIComponent(error.message));

  redirect("/login?message=Your%20password%20has%20been%20updated");
}
