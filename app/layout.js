import "./globals.css";

export const metadata = {
  title: "Attendence — Attendance, under control",
  description: "A personal attendance tracker for every subject, timetable and semester.",
};

export default function RootLayout({ children }) {
  return (
    <html lang="en">
      <body>{children}</body>
    </html>
  );
}
