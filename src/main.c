#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include "academic_calendar.h"
#include "projection.h"

#define SUBJECT_COUNT 10

static const char *subjects[SUBJECT_COUNT] = {
    "IDT", "Skill Lab (CRC)", "PHY", "MAT", "PSC",
    "PSC LAB", "CAED", "ESC-I", "KAN", "Soft Skills"
};
static GtkWidget *percentage_entries[SUBJECT_COUNT];
static GtkWidget *result_labels[SUBJECT_COUNT];
static GtkWidget *date_entry, *target_dropdown, *error_label;

static int parse_date(const char *s, AcademicDate *date)
{
    int y, m, d; char extra;
    if (sscanf(s, "%d-%d-%d%c", &y, &m, &d, &extra) != 3) return 0;
    AcademicDate v = {y, m, d};
    if (!is_valid_date(v)) return 0;
    *date = v;
    return 1;
}

static GtkWidget *label(const char *s, const char *css)
{
    GtkWidget *w = gtk_label_new(s);
    gtk_label_set_xalign(GTK_LABEL(w), 0.0f);
    if (css) gtk_widget_add_css_class(w, css);
    return w;
}

static void clear_results(void)
{
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        gtk_label_set_text(GTK_LABEL(result_labels[i]), "Enter a percentage and calculate.");
}

static void calculate(GtkButton *button, gpointer data)
{
    (void)button; (void)data;
    AcademicDate date;
    if (!parse_date(gtk_editable_get_text(GTK_EDITABLE(date_entry)), &date)) {
        gtk_label_set_text(GTK_LABEL(error_label), "Use a valid date in YYYY-MM-DD format.");
        clear_results();
        return;
    }

    int target = gtk_drop_down_get_selected(GTK_DROP_DOWN(target_dropdown)) == 0 ? 75 : 85;
    double percentages[SUBJECT_COUNT];
    for (int i = 0; i < SUBJECT_COUNT; ++i) {
        const char *s = gtk_editable_get_text(GTK_EDITABLE(percentage_entries[i]));
        char *end = NULL;
        percentages[i] = g_ascii_strtod(s, &end);
        if (s == end || *end || percentages[i] < 0 || percentages[i] > 100) {
            char message[160];
            g_snprintf(message, sizeof message,
                       "Enter a valid 0–100 percentage for %s.", subjects[i]);
            gtk_label_set_text(GTK_LABEL(error_label), message);
            clear_results();
            return;
        }
    }

    for (int i = 0; i < SUBJECT_COUNT; ++i) {
        AttendanceProjection r;
        if (!calculate_subject_projection(subjects[i], date, percentages[i],
                                          target, &r)) {
            char message[180];
            g_snprintf(message, sizeof message,
                "Could not calculate %s. Check that the date is between 2026-08-31 and 2027-01-06.",
                subjects[i]);
            gtk_label_set_text(GTK_LABEL(error_label), message);
            clear_results();
            return;
        }

        char result[640];
        if (r.target_reachable) {
            g_snprintf(result, sizeof result,
                "Current: %.2f%%  |  Held: %d entries  |  Remaining: %d\n"
                "Can miss: %d more  |  Must attend: %d\n"
                "Projected final attendance at that limit: %.2f%%",
                r.estimated_current_percentage, r.classes_held_so_far,
                r.classes_remaining, r.max_future_absences,
                r.future_classes_to_attend, r.projected_percentage_at_limit);
        } else {
            g_snprintf(result, sizeof result,
                "Current: %.2f%%  |  Held: %d entries  |  Remaining: %d\n"
                "Attend every remaining entry. The %d%% target is not reachable.",
                r.estimated_current_percentage, r.classes_held_so_far,
                r.classes_remaining, target);
        }
        gtk_label_set_text(GTK_LABEL(result_labels[i]), result);
    }
    gtk_label_set_text(GTK_LABEL(error_label),
        "Past present/absent counts are estimates inferred from each entered percentage.");
}

static void reset(GtkButton *button, gpointer data)
{
    (void)button; (void)data;
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        gtk_editable_set_text(GTK_EDITABLE(percentage_entries[i]), "");
    gtk_drop_down_set_selected(GTK_DROP_DOWN(target_dropdown), 0);
    gtk_label_set_text(GTK_LABEL(error_label), "");
    clear_results();
}

static void styles(void)
{
    const char *css =
        "window { background:#0D1220; color:#F4F1FF; }"
        ".page { padding:24px; }"
        ".title { color:#F4F1FF; font-size:28px; font-weight:700; }"
        ".muted { color:#AAB6CC; }"
        ".panel { background:#141C30; border:1px solid #2A3652; border-radius:14px; padding:16px; }"
        ".subject-card { background:#1B2540; border:1px solid #2A3652; border-radius:11px; padding:13px; }"
        ".subject-title { color:#C5A6FF; font-size:16px; font-weight:700; }"
        "entry, dropdown { background:#1B2540; color:#F4F1FF; border:1px solid #394766; border-radius:8px; padding:8px; }"
        "button { background:#927CFF; color:white; border-radius:8px; padding:9px 16px; font-weight:600; }"
        "button.secondary { background:#26334F; color:#F4F1FF; }"
        ".error { color:#FFB1A8; }"
        "headerbar { background:#141C30; color:#F4F1FF; min-height:46px; padding:0 8px; border:0; border-bottom:1px solid #2A3652; box-shadow:none; }"
        "headerbar .title { color:#F4F1FF; font-size:14px; font-weight:700; }"
        "headerbar windowcontrols button { min-width:34px; min-height:30px; margin:0 2px; padding:0; border:0; border-radius:7px; background:transparent; color:#DCE4F5; box-shadow:none; }"
        "headerbar windowcontrols button:hover { background:#293754; color:#FFFFFF; }"
        "headerbar windowcontrols button:active { background:#354565; }"
        "headerbar windowcontrols button.close:hover { background:#C94252; color:#FFFFFF; }"
        "headerbar windowcontrols button.close:active { background:#A92F40; color:#FFFFFF; }";
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css, -1);
    gtk_style_context_add_provider_for_display(gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

static GtkWidget *make_subject_card(int index, gboolean output)
{
    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(card, "subject-card");
    gtk_box_append(GTK_BOX(card), label(subjects[index], "subject-title"));
    if (!output) {
        GtkWidget *entry = gtk_entry_new();
        gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "Current % (e.g. 82.5)");
        gtk_entry_set_input_purpose(GTK_ENTRY(entry), GTK_INPUT_PURPOSE_NUMBER);
        percentage_entries[index] = entry;
        gtk_box_append(GTK_BOX(card), entry);
    } else {
        result_labels[index] = label("Enter a percentage and calculate.", "muted");
        gtk_label_set_wrap(GTK_LABEL(result_labels[index]), TRUE);
        gtk_box_append(GTK_BOX(card), result_labels[index]);
    }
    return card;
}

static void activate(GtkApplication *app, gpointer data)
{
    (void)data;
    styles();
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Attendance Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 850);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(header), TRUE);
    GtkWidget *window_title = gtk_label_new("Attendance Calculator");
    gtk_widget_add_css_class(window_title, "title");
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(header), window_title);
    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_window_set_child(GTK_WINDOW(window), scroll);

    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_widget_add_css_class(page, "page");
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), page);

    gtk_box_append(GTK_BOX(page), label("Attendance Calculator", "title"));
    gtk_box_append(GTK_BOX(page), label("Semester 1  ·  AIML-1  ·  SJB-301", "muted"));
    gtk_box_append(GTK_BOX(page), label(
        "Enter a separate current attendance percentage for every subject.", "muted"));

    GtkWidget *settings = gtk_box_new(GTK_ORIENTATION_VERTICAL, 9);
    gtk_widget_add_css_class(settings, "panel");
    gtk_box_append(GTK_BOX(settings), label("CALCULATION SETTINGS", "muted"));
    gtk_box_append(GTK_BOX(settings), label(
        "Date your attendance is current through (YYYY-MM-DD)", NULL));
    date_entry = gtk_entry_new();
    GDateTime *now = g_date_time_new_now_local();
    char *today = g_date_time_format(now, "%Y-%m-%d");
    gtk_editable_set_text(GTK_EDITABLE(date_entry), today);
    g_free(today);
    g_date_time_unref(now);
    gtk_box_append(GTK_BOX(settings), date_entry);
    gtk_box_append(GTK_BOX(settings), label("Required attendance target", NULL));
    const char *targets[] = {"75%", "85%", NULL};
    target_dropdown = gtk_drop_down_new_from_strings(targets);
    gtk_box_append(GTK_BOX(settings), target_dropdown);
    gtk_box_append(GTK_BOX(page), settings);

    GtkWidget *inputs = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(inputs, "panel");
    gtk_box_append(GTK_BOX(inputs), label("SUBJECT ATTENDANCE INPUTS", "muted"));
    GtkWidget *input_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(input_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(input_grid), 10);
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        gtk_grid_attach(GTK_GRID(input_grid), make_subject_card(i, FALSE),
                        i % 2, i / 2, 1, 1);
    gtk_box_append(GTK_BOX(inputs), input_grid);

    GtkWidget *buttons = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *calc = gtk_button_new_with_label("Calculate all subjects");
    GtkWidget *reset_button = gtk_button_new_with_label("Reset");
    gtk_widget_set_hexpand(calc, TRUE);
    gtk_widget_set_hexpand(reset_button, TRUE);
    gtk_widget_add_css_class(reset_button, "secondary");
    g_signal_connect(calc, "clicked", G_CALLBACK(calculate), NULL);
    g_signal_connect(reset_button, "clicked", G_CALLBACK(reset), NULL);
    gtk_box_append(GTK_BOX(buttons), calc);
    gtk_box_append(GTK_BOX(buttons), reset_button);
    gtk_box_append(GTK_BOX(inputs), buttons);
    error_label = label("", "error");
    gtk_label_set_wrap(GTK_LABEL(error_label), TRUE);
    gtk_box_append(GTK_BOX(inputs), error_label);
    gtk_box_append(GTK_BOX(page), inputs);

    GtkWidget *outputs = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(outputs, "panel");
    gtk_box_append(GTK_BOX(outputs), label("INDIVIDUAL SUBJECT RESULTS", "muted"));
    GtkWidget *output_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(output_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(output_grid), 10);
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        gtk_grid_attach(GTK_GRID(output_grid), make_subject_card(i, TRUE),
                        i % 2, i / 2, 1, 1);
    gtk_box_append(GTK_BOX(outputs), output_grid);
    gtk_box_append(GTK_BOX(page), outputs);

    GtkWidget *note = label(
        "Timetable range: 31 Aug 2026 to 6 Jan 2027. Each scheduled subject block "
        "counts as one attendance entry, including double-period labs. PHY includes "
        "PHYL; CAED includes theory and lab. PSC and PSC LAB are separate. Sundays "
        "are excluded. IIC activities, Department Activities, Orientation and "
        "Proctoring are not included as attendance subjects.", "muted");
    gtk_label_set_wrap(GTK_LABEL(note), TRUE);
    gtk_box_append(GTK_BOX(page), note);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new("com.attendancecalculator.desktop",
                                               G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
