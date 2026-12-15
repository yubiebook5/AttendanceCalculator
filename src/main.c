#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include "academic_calendar.h"
#include "projection.h"

static GtkWidget *percentage_entry, *date_entry, *target_dropdown;
static GtkWidget *error_label, *held_value, *remaining_value, *miss_value, *attend_value;
static GtkWidget *result_title, *result_detail, *assumption_label;

static int parse_date(const char *s, AcademicDate *date)
{
    int y, m, d; char extra;
    if (sscanf(s, "%d-%d-%d%c", &y, &m, &d, &extra) != 3) return 0;
    AcademicDate v = {y, m, d};
    if (!is_valid_date(v)) return 0;
    *date = v; return 1;
}

static GtkWidget *label(const char *s, const char *css)
{
    GtkWidget *w = gtk_label_new(s);
    gtk_label_set_xalign(GTK_LABEL(w), 0.0f);
    if (css) gtk_widget_add_css_class(w, css);
    return w;
}

static GtkWidget *metric(const char *caption, GtkWidget **value)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_widget_add_css_class(box, "metric");
    gtk_box_append(GTK_BOX(box), label(caption, "muted"));
    *value = label("—", "metric-value");
    gtk_box_append(GTK_BOX(box), *value);
    return box;
}

static void clear_results(void)
{
    gtk_label_set_text(GTK_LABEL(held_value), "—");
    gtk_label_set_text(GTK_LABEL(remaining_value), "—");
    gtk_label_set_text(GTK_LABEL(miss_value), "—");
    gtk_label_set_text(GTK_LABEL(attend_value), "—");
    gtk_label_set_text(GTK_LABEL(result_title), "Enter your details to estimate");
    gtk_label_set_text(GTK_LABEL(result_detail), "");
    gtk_label_set_text(GTK_LABEL(assumption_label), "");
}

static void put_number(GtkWidget *w, int n)
{
    char s[32]; g_snprintf(s, sizeof s, "%d", n);
    gtk_label_set_text(GTK_LABEL(w), s);
}

static void calculate(GtkButton *button, gpointer data)
{
    (void)button; (void)data;
    const char *ptext = gtk_editable_get_text(GTK_EDITABLE(percentage_entry));
    char *end = NULL;
    double percentage = g_ascii_strtod(ptext, &end);
    if (ptext == end || *end || percentage < 0 || percentage > 100) {
        gtk_label_set_text(GTK_LABEL(error_label), "Enter a valid percentage from 0 to 100.");
        clear_results(); return;
    }

    AcademicDate date;
    if (!parse_date(gtk_editable_get_text(GTK_EDITABLE(date_entry)), &date)) {
        gtk_label_set_text(GTK_LABEL(error_label), "Use a valid date in YYYY-MM-DD format.");
        clear_results(); return;
    }

    int target = gtk_drop_down_get_selected(GTK_DROP_DOWN(target_dropdown)) == 0 ? 75 : 85;
    AttendanceProjection r;
    if (!calculate_projection(date, percentage, target, &r)) {
        gtk_label_set_text(GTK_LABEL(error_label),
            "Date must be between semester start (2026-08-31) and attendance freeze (2027-01-06).");
        clear_results(); return;
    }

    gtk_label_set_text(GTK_LABEL(error_label), "");
    put_number(held_value, r.classes_held_so_far);
    put_number(remaining_value, r.classes_remaining);
    put_number(miss_value, r.max_future_absences);
    put_number(attend_value, r.future_classes_to_attend);

    char title[160], detail[360], note[300];
    if (r.target_reachable) {
        g_snprintf(title, sizeof title, "You can miss up to %d more periods", r.max_future_absences);
        g_snprintf(detail, sizeof detail,
            "Attend at least %d of the %d remaining periods. If you miss no more than %d, "
            "your final attendance will be approximately %.2f%%.",
            r.future_classes_to_attend, r.classes_remaining, r.max_future_absences,
            r.projected_percentage_at_limit);
    } else {
        g_snprintf(title, sizeof title, "Attend every remaining class");
        g_snprintf(detail, sizeof detail,
            "The %d%% target is not reachable using the estimated counts, even with "
            "perfect attendance for all %d remaining periods.", target, r.classes_remaining);
    }
    g_snprintf(note, sizeof note,
        "Approximate past count: %d present and %d absent out of %d periods. "
        "This is inferred from your entered percentage, not an exact register.",
        r.estimated_present, r.estimated_absent, r.classes_held_so_far);
    gtk_label_set_text(GTK_LABEL(result_title), title);
    gtk_label_set_text(GTK_LABEL(result_detail), detail);
    gtk_label_set_text(GTK_LABEL(assumption_label), note);
}

static void reset(GtkButton *button, gpointer data)
{
    (void)button; (void)data;
    gtk_editable_set_text(GTK_EDITABLE(percentage_entry), "");
    gtk_drop_down_set_selected(GTK_DROP_DOWN(target_dropdown), 0);
    gtk_label_set_text(GTK_LABEL(error_label), "");
    clear_results();
}

static void styles(void)
{
    const char *css =
        "window { background:#0D1220; color:#F4F1FF; }"
        ".page { padding:26px; }"
        ".title { color:#F4F1FF; font-size:28px; font-weight:700; }"
        ".muted { color:#AAB6CC; }"
        ".panel { background:#141C30; border:1px solid #2A3652; border-radius:14px; padding:18px; }"
        ".metric { background:#1B2540; border-radius:11px; padding:14px; }"
        ".metric-value { color:#C5A6FF; font-size:27px; font-weight:700; }"
        ".result-title { color:#C5A66A; font-size:19px; font-weight:700; }"
        "entry, dropdown { background:#1B2540; color:#F4F1FF; border:1px solid #394766; border-radius:8px; padding:9px; }"
        "button { background:#927CFF; color:white; border-radius:8px; padding:9px 16px; font-weight:600; }"
        "button.secondary { background:#26334F; color:#F4F1FF; }"
        ".error { color:#FF9292; }";
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css, -1);
    gtk_style_context_add_provider_for_display(gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

static void activate(GtkApplication *app, gpointer data)
{
    (void)data; styles();
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Attendance Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 760, 720);

    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_widget_add_css_class(page, "page");
    gtk_window_set_child(GTK_WINDOW(window), page);
    gtk_box_append(GTK_BOX(page), label("Attendance Calculator", "title"));
    gtk_box_append(GTK_BOX(page), label("Semester 1  ·  AIML-1  ·  SJB-301", "muted"));
    gtk_box_append(GTK_BOX(page), label("Estimate how many upcoming classes you can miss", "muted"));

    GtkWidget *input = gtk_box_new(GTK_ORIENTATION_VERTICAL, 9);
    gtk_widget_add_css_class(input, "panel");
    gtk_box_append(GTK_BOX(input), label("YOUR CURRENT DETAILS", "muted"));
    gtk_box_append(GTK_BOX(input), label("Current attendance percentage", NULL));
    percentage_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(percentage_entry), "Example: 82.35");
    gtk_box_append(GTK_BOX(input), percentage_entry);
    gtk_box_append(GTK_BOX(input), label("Date your percentage is current through (YYYY-MM-DD)", NULL));
    date_entry = gtk_entry_new();
    GDateTime *now = g_date_time_new_now_local();
    char *today = g_date_time_format(now, "%Y-%m-%d");
    gtk_editable_set_text(GTK_EDITABLE(date_entry), today);
    g_free(today); g_date_time_unref(now);
    gtk_box_append(GTK_BOX(input), date_entry);
    gtk_box_append(GTK_BOX(input), label("Required attendance target", NULL));
    const char *targets[] = {"75%", "85%", NULL};
    target_dropdown = gtk_drop_down_new_from_strings(targets);
    gtk_box_append(GTK_BOX(input), target_dropdown);

    GtkWidget *buttons = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *calc = gtk_button_new_with_label("Calculate");
    GtkWidget *reset_button = gtk_button_new_with_label("Reset");
    gtk_widget_set_hexpand(calc, TRUE); gtk_widget_set_hexpand(reset_button, TRUE);
    gtk_widget_add_css_class(reset_button, "secondary");
    g_signal_connect(calc, "clicked", G_CALLBACK(calculate), NULL);
    g_signal_connect(reset_button, "clicked", G_CALLBACK(reset), NULL);
    gtk_box_append(GTK_BOX(buttons), calc); gtk_box_append(GTK_BOX(buttons), reset_button);
    gtk_box_append(GTK_BOX(input), buttons);
    error_label = label("", "error");
    gtk_box_append(GTK_BOX(input), error_label);
    gtk_box_append(GTK_BOX(page), input);

    GtkWidget *summary = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(summary, "panel");
    gtk_box_append(GTK_BOX(summary), label("SEMESTER ESTIMATE", "muted"));
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_grid_attach(GTK_GRID(grid), metric("Periods held so far", &held_value), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), metric("Periods remaining until freeze", &remaining_value), 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), metric("Maximum periods you can miss", &miss_value), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), metric("Periods you must attend", &attend_value), 1, 1, 1, 1);
    gtk_box_append(GTK_BOX(summary), grid);
    gtk_box_append(GTK_BOX(page), summary);

    GtkWidget *result = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(result, "panel");
    result_title = label("Enter your details to estimate", "result-title");
    result_detail = label("", "muted");
    assumption_label = label("", "muted");
    gtk_label_set_wrap(GTK_LABEL(result_detail), TRUE);
    gtk_label_set_wrap(GTK_LABEL(assumption_label), TRUE);
    gtk_box_append(GTK_BOX(result), result_title);
    gtk_box_append(GTK_BOX(result), result_detail);
    gtk_box_append(GTK_BOX(result), assumption_label);
    gtk_box_append(GTK_BOX(page), result);

    GtkWidget *note = label(
        "Counts follow the AIML-1 timetable from 31 Aug 2026 through the 6 Jan 2027 "
        "attendance freeze. Each timetable period counts once (a double period counts as 2). "
        "Saturdays are included; Sundays are excluded. IA/CCA and administrative calendar "
        "events are not automatically treated as holidays.", "muted");
    gtk_label_set_wrap(GTK_LABEL(note), TRUE);
    gtk_box_append(GTK_BOX(page), note);

    clear_results();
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
