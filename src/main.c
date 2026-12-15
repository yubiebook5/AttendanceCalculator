#include <gtk/gtk.h>
#include <glib/gstdio.h>
#include <stdio.h>

#include "academic_calendar.h"
#include "attendance.h"
#include "timetable.h"

#define ATTENDANCE_FILE "data/attendance.csv"

typedef struct {
    AcademicDate date;
    ClassSession session;
} SessionBinding;

static GtkWidget *date_entry;
static GtkWidget *day_label;
static GtkWidget *session_list;
static GtkWidget *summary_label;
static GtkWidget *status_label;

static int parse_date(const char *text, AcademicDate *date)
{
    int y, m, d;
    char extra;

    if (sscanf(text, "%d-%d-%d%c", &y, &m, &d, &extra) != 3)
        return 0;

    AcademicDate parsed = { y, m, d };
    if (!is_valid_date(parsed))
        return 0;

    *date = parsed;
    return 1;
}

static void update_summary(void)
{
    int present = 0, absent = 0;
    attendance_get_totals("All", &present, &absent);

    int total = present + absent;
    double percentage = total ? (100.0 * present / total) : 0.0;

    char text[256];
    g_snprintf(text, sizeof text,
               "Overall attendance     %d Present   ·   %d Absent   ·   %.2f%%",
               present, absent, percentage);
    gtk_label_set_text(GTK_LABEL(summary_label), text);
}

static void on_status_changed(GObject *object, GParamSpec *pspec, gpointer user_data)
{
    (void)pspec;
    (void)user_data;

    GtkDropDown *dropdown = GTK_DROP_DOWN(object);
    SessionBinding *binding = g_object_get_data(G_OBJECT(dropdown), "session-binding");
    if (!binding)
        return;

    guint selected = gtk_drop_down_get_selected(dropdown);
    if (selected == 0)
        return;

    AttendanceStatus status = selected == 1
        ? ATTENDANCE_PRESENT : ATTENDANCE_ABSENT;

    if (attendance_set(binding->date, &binding->session, status)
        && attendance_save(ATTENDANCE_FILE)) {
        gtk_label_set_text(GTK_LABEL(status_label), "Attendance saved.");
    } else {
        gtk_label_set_text(GTK_LABEL(status_label), "Could not save attendance.");
    }

    update_summary();
}

static void clear_session_list(void)
{
    GtkWidget *child;
    while ((child = gtk_widget_get_first_child(session_list)) != NULL)
        gtk_list_box_remove(GTK_LIST_BOX(session_list), child);
}

static void add_session_row(AcademicDate date, const ClassSession *session)
{
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_add_css_class(row, "session-row");

    GtkWidget *time = gtk_label_new(NULL);
    char time_text[64];
    g_snprintf(time_text, sizeof time_text, "%s – %s",
               session->start_time, session->end_time);
    gtk_label_set_text(GTK_LABEL(time), time_text);
    gtk_widget_set_size_request(time, 125, -1);
    gtk_widget_add_css_class(time, "muted");

    GtkWidget *details = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_hexpand(details, TRUE);

    GtkWidget *subject = gtk_label_new(session->subject);
    gtk_label_set_xalign(GTK_LABEL(subject), 0.0f);
    gtk_widget_add_css_class(subject, "subject");

    GtkWidget *type = gtk_label_new(session->session_type);
    gtk_label_set_xalign(GTK_LABEL(type), 0.0f);
    gtk_widget_add_css_class(type, "muted");

    gtk_box_append(GTK_BOX(details), subject);
    gtk_box_append(GTK_BOX(details), type);

    const char *statuses[] = { "Not marked", "Present", "Absent", NULL };
    GtkWidget *dropdown = gtk_drop_down_new_from_strings(statuses);
    gtk_widget_set_size_request(dropdown, 145, -1);

    SessionBinding *binding = g_new0(SessionBinding, 1);
    binding->date = date;
    binding->session = *session;
    g_object_set_data_full(G_OBJECT(dropdown), "session-binding",
                           binding, g_free);

    int current = attendance_get_status(date, session);
    gtk_drop_down_set_selected(GTK_DROP_DOWN(dropdown),
                               current == ATTENDANCE_PRESENT ? 1 :
                               current == ATTENDANCE_ABSENT ? 2 : 0);
    g_signal_connect(dropdown, "notify::selected",
                     G_CALLBACK(on_status_changed), NULL);

    gtk_box_append(GTK_BOX(row), time);
    gtk_box_append(GTK_BOX(row), details);
    gtk_box_append(GTK_BOX(row), dropdown);
    gtk_list_box_append(GTK_LIST_BOX(session_list), row);
}

static void refresh_day(void)
{
    AcademicDate date;
    const char *input = gtk_editable_get_text(GTK_EDITABLE(date_entry));

    clear_session_list();

    if (!parse_date(input, &date)) {
        gtk_label_set_text(GTK_LABEL(day_label), "Enter a valid date (YYYY-MM-DD).");
        gtk_label_set_text(GTK_LABEL(status_label), "Date is invalid.");
        return;
    }

    AcademicCalendar calendar = get_default_calendar();
    if (!is_semester_date(&calendar, date)) {
        gtk_label_set_text(GTK_LABEL(day_label),
                           "Date is outside the configured semester dates.");
        gtk_label_set_text(GTK_LABEL(status_label), "No sessions loaded.");
        return;
    }

    int weekday = get_weekday(date);
    char heading[128];
    g_snprintf(heading, sizeof heading, "%s · %04d-%02d-%02d",
               weekday_name(weekday), date.year, date.month, date.day);
    gtk_label_set_text(GTK_LABEL(day_label), heading);

    ClassSession sessions[MAX_SESSIONS_PER_DAY];
    int count = get_sessions_for_weekday(weekday, sessions, MAX_SESSIONS_PER_DAY);

    if (count == 0) {
        GtkWidget *empty = gtk_label_new("No scheduled classes for this day.");
        gtk_widget_add_css_class(empty, "muted");
        gtk_list_box_append(GTK_LIST_BOX(session_list), empty);
    } else {
        for (int i = 0; i < count; ++i)
            add_session_row(date, &sessions[i]);
    }

    gtk_label_set_text(GTK_LABEL(status_label), "Changes are saved automatically.");
    update_summary();
}

static void on_date_changed(GtkEditable *editable, gpointer user_data)
{
    (void)editable;
    (void)user_data;
    refresh_day();
}

static void apply_styles(void)
{
    const char *css =
        "window { background: #0D1220; color: #F4F1FF; }"
        ".page { padding: 24px; }"
        ".title { color: #F4F1FF; font-size: 27px; font-weight: 700; }"
        ".muted { color: #AAB6CC; }"
        ".panel { background: #141C30; border: 1px solid #2A3652;"
        " border-radius: 14px; padding: 18px; }"
        ".session-row { background: #1B2540; border-radius: 10px;"
        " padding: 12px; margin: 4px 0; }"
        ".subject { color: #F4F1FF; font-weight: 600; }"
        ".summary { color: #C5A66A; font-weight: 700; font-size: 15px; }"
        "entry, dropdown { background: #1B2540; color: #F4F1FF;"
        " border: 1px solid #394766; border-radius: 8px; padding: 7px; }"
        "button { background: #927CFF; color: #FFFFFF; border-radius: 8px; }";

    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css, -1);
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

static void activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    g_mkdir_with_parents("data", 0755);
    attendance_load(ATTENDANCE_FILE);
    apply_styles();

    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Attendance Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 700);

    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_add_css_class(page, "page");
    gtk_window_set_child(GTK_WINDOW(window), page);

    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkWidget *title = gtk_label_new("Attendance Calculator");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    gtk_widget_add_css_class(title, "title");

    GtkWidget *subtitle = gtk_label_new("Semester 1  ·  AIML-1  ·  SJB-301");
    gtk_label_set_xalign(GTK_LABEL(subtitle), 0.0f);
    gtk_widget_add_css_class(subtitle, "muted");

    gtk_box_append(GTK_BOX(header), title);
    gtk_box_append(GTK_BOX(header), subtitle);
    gtk_box_append(GTK_BOX(page), header);

    GtkWidget *summary_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(summary_panel, "panel");
    summary_label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(summary_label), 0.0f);
    gtk_widget_add_css_class(summary_label, "summary");
    gtk_box_append(GTK_BOX(summary_panel), summary_label);
    gtk_box_append(GTK_BOX(page), summary_panel);

    GtkWidget *date_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(date_panel, "panel");

    GtkWidget *date_caption = gtk_label_new("Select date (YYYY-MM-DD)");
    gtk_label_set_xalign(GTK_LABEL(date_caption), 0.0f);
    date_entry = gtk_entry_new();

    GDateTime *now = g_date_time_new_now_local();
    char *today = g_date_time_format(now, "%Y-%m-%d");
    gtk_editable_set_text(GTK_EDITABLE(date_entry), today);
    g_free(today);
    g_date_time_unref(now);

    g_signal_connect(date_entry, "changed", G_CALLBACK(on_date_changed), NULL);

    day_label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(day_label), 0.0f);
    gtk_widget_add_css_class(day_label, "muted");

    gtk_box_append(GTK_BOX(date_panel), date_caption);
    gtk_box_append(GTK_BOX(date_panel), date_entry);
    gtk_box_append(GTK_BOX(date_panel), day_label);
    gtk_box_append(GTK_BOX(page), date_panel);

    GtkWidget *classes_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(classes_panel, "panel");

    GtkWidget *classes_title = gtk_label_new("Scheduled sessions");
    gtk_label_set_xalign(GTK_LABEL(classes_title), 0.0f);
    gtk_widget_add_css_class(classes_title, "subject");
    gtk_box_append(GTK_BOX(classes_panel), classes_title);

    session_list = gtk_list_box_new();
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(session_list), GTK_SELECTION_NONE);
    gtk_box_append(GTK_BOX(classes_panel), session_list);
    gtk_widget_set_vexpand(classes_panel, TRUE);
    gtk_box_append(GTK_BOX(page), classes_panel);

    status_label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(status_label), 0.0f);
    gtk_widget_add_css_class(status_label, "muted");
    gtk_box_append(GTK_BOX(page), status_label);

    refresh_day();
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new(
        "com.attendancecalculator.desktop", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
