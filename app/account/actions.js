"use server";

import { revalidatePath } from "next/cache";
import { redirect } from "next/navigation";
import { createClient } from "../../lib/supabase/server";

export async function saveProfile(formData) {
  const displayName = String(formData.get("display_name") ?? "").trim().slice(0, 60);
  const supabase = await createClient();
  const { data, error: claimsError } = await supabase.auth.getClaims();
  const userId = data?.claims?.sub;

  if (claimsError || !userId) redirect("/login");
  const { error } = await supabase.from("profiles").upsert({
    id: userId,
    display_name: displayName || null,
  }, { onConflict: "id" });

  if (error) redirect("/account?error=" + encodeURIComponent(error.message));
  revalidatePath("/account");
  redirect("/account?saved=1");
}
