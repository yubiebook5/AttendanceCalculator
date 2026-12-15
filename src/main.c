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
static GtkWidget *attended_spins[SUBJECT_COUNT];
static GtkWidget *held_spins[SUBJECT_COUNT];
static GtkWidget *live_labels[SUBJECT_COUNT];
static GtkWidget *result_labels[SUBJECT_COUNT];
static GtkWidget *result_bars[SUBJECT_COUNT];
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
    for (int i = 0; i < SUBJECT_COUNT; ++i) {
        gtk_label_set_text(GTK_LABEL(result_labels[i]), "Waiting for calculation");
        gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(result_bars[i]), 0.0);
        gtk_progress_bar_set_text(GTK_PROGRESS_BAR(result_bars[i]), "—");
    }
}

static void update_live_preview(int index)
{
    int attended = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(attended_spins[index]));
    int held = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(held_spins[index]));
    if (held <= 0) {
        gtk_label_set_text(GTK_LABEL(live_labels[index]), "Enter classes held to preview");
        return;
    }
    if (attended > held) {
        gtk_label_set_text(GTK_LABEL(live_labels[index]), "Attended cannot exceed classes held");
        return;
    }
    char preview[96];
    g_snprintf(preview, sizeof preview, "Live attendance  ·  %.2f%%", 100.0 * attended / held);
    gtk_label_set_text(GTK_LABEL(live_labels[index]), preview);
}

static void attendance_value_changed(GtkSpinButton *spin, gpointer data)
{
    (void)spin;
    update_live_preview(GPOINTER_TO_INT(data));
}

static int calculate_one_subject(int i)
{
    AcademicDate date;
    if (!parse_date(gtk_editable_get_text(GTK_EDITABLE(date_entry)), &date)) {
        gtk_label_set_text(GTK_LABEL(error_label), "Use a valid date in YYYY-MM-DD format.");
        return 0;
    }

    int attended = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(attended_spins[i]));
    int held = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(held_spins[i]));
    if (held <= 0 || attended < 0 || attended > held) {
        char message[180];
        g_snprintf(message, sizeof message,
            "%s: enter valid counts (attended must be between 0 and classes held).", subjects[i]);
        gtk_label_set_text(GTK_LABEL(error_label), message);
        return 0;
    }

    int target = gtk_drop_down_get_selected(GTK_DROP_DOWN(target_dropdown)) == 0 ? 75 : 85;
    AttendanceProjection r;
    if (!calculate_subject_projection(subjects[i], date, attended, held, target, &r)) {
        char message[180];
        g_snprintf(message, sizeof message,
            "Could not calculate %s. Check the date range: 2026-08-31 to 2027-01-06.",
            subjects[i]);
        gtk_label_set_text(GTK_LABEL(error_label), message);
        return 0;
    }

    char result[640];
    if (r.target_reachable) {
        g_snprintf(result, sizeof result,
            "Present: %d  ·  Absent: %d\n"
            "Held: %d  ·  Remaining: %d\n"
            "You can miss %d more and must attend %d.",
            r.estimated_present, r.estimated_absent, r.classes_held_so_far,
            r.classes_remaining, r.max_future_absences, r.future_classes_to_attend);
    } else {
        g_snprintf(result, sizeof result,
            "Present: %d  ·  Absent: %d\n"
            "Held: %d  ·  Remaining: %d\n"
            "The %d%% target is no longer reachable. Attend every remaining class.",
            r.estimated_present, r.estimated_absent, r.classes_held_so_far,
            r.classes_remaining, target);
    }
    gtk_label_set_text(GTK_LABEL(result_labels[i]), result);
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(result_bars[i]),
                                  r.estimated_current_percentage / 100.0);
    char percent[32];
    g_snprintf(percent, sizeof percent, "%.2f%%", r.estimated_current_percentage);
    gtk_progress_bar_set_text(GTK_PROGRESS_BAR(result_bars[i]), percent);
    gtk_label_set_text(GTK_LABEL(error_label),
        "Current attendance uses your exact counts. Future classes are projected from the timetable.");
    return 1;
}

static void calculate_one(GtkButton *button, gpointer data)
{
    (void)button;
    calculate_one_subject(GPOINTER_TO_INT(data));
}

static void calculate(GtkButton *button, gpointer data)
{
    (void)button; (void)data;
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        if (!calculate_one_subject(i)) return;
}

static void reset(GtkButton *button, gpointer data)
{
    (void)button; (void)data;
    for (int i = 0; i < SUBJECT_COUNT; ++i) {
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(attended_spins[i]), 0);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(held_spins[i]), 0);
        update_live_preview(i);
    }
    gtk_drop_down_set_selected(GTK_DROP_DOWN(target_dropdown), 0);
    gtk_label_set_text(GTK_LABEL(error_label), "");
    clear_results();
}

static void styles(void)
{
    const char *css =
        "window { background:#0A1020; color:#F4F1FF; }"
        ".page { padding:28px; }"
        ".hero { background:linear-gradient(125deg,#27204D,#172C4A 58%,#14213A); border:1px solid #514783; border-radius:22px; padding:24px; }"
        ".hero-title { color:#FFFFFF; font-size:32px; font-weight:900; }"
        ".hero-subtitle { color:#C4CBE0; font-size:14px; }"
        ".section-title { color:#BCAEFF; font-size:12px; font-weight:800; letter-spacing:1.2px; }"
        ".muted { color:#AAB6CC; }"
        ".panel { background:linear-gradient(145deg,#17233C,#111A2D); border:1px solid #30415F; border-radius:18px; padding:18px; }"
        ".subject-card { background:linear-gradient(145deg,#202F50,#17243D); border:1px solid #344968; border-radius:16px; padding:19px; }"
        ".subject-card:hover { background:linear-gradient(145deg,#293B61,#1B2B49); border-color:#8978E8; }"
        ".subject-title { color:#E1D9FF; font-size:17px; font-weight:800; }"
        ".field-label { color:#AAB8D1; font-size:11px; font-weight:700; }"
        "spinbutton, entry, dropdown { background:#101A2E; color:#F7F5FF; border:1px solid #465A7B; border-radius:9px; padding:8px; }"
        "spinbutton { min-height:42px; padding:3px; }"
        "spinbutton button { min-width:30px; min-height:30px; margin:2px 5px; padding:3px 7px; border-radius:7px; background:#263957; color:#EAE5FF; border:1px solid #52678D; box-shadow:none; }"
        "spinbutton button.down { margin-right:9px; }"
        "spinbutton button.up { margin-left:9px; }"
        "spinbutton button:hover { background:#465D85; border-color:#A99AFF; color:#FFFFFF; }"
        "spinbutton button:active { background:#6957D1; }"
        "spinbutton:focus, entry:focus, dropdown:focus { border-color:#B09FFF; box-shadow:0 0 0 3px alpha(#927CFF,0.24); }"\n        "entry selection { background-color:#927CFF; color:#FFFFFF; }"
        "button { background:linear-gradient(135deg,#A18DFF,#745DE0); color:#FFFFFF; border:1px solid #B9ABFF; border-radius:11px; padding:10px 17px; font-weight:800; }"
        "button:hover { background:linear-gradient(135deg,#B7A8FF,#8B77F2); }"
        "button:active { background:#6855D0; }"
        "button.secondary, button.subject-calculate { background:#2A3C5D; color:#EAE5FF; border:1px solid #52678D; }"
        "button.secondary:hover, button.subject-calculate:hover { background:#3B5077; border-color:#9A8BEE; }"\n        "button.subject-calculate { min-height:38px; padding:8px 10px; margin:5px 2px 2px 2px; }"
        "progressbar { min-height:11px; }"
        "progressbar trough { background:#0D1729; border:1px solid #354663; border-radius:99px; min-height:11px; }"
        "progressbar progress { background:linear-gradient(90deg,#6D5BE0,#B69BFF); border-radius:99px; min-height:11px; }"
        ".live { color:#BFAFFF; font-size:12px; font-weight:700; }"
        ".result { color:#D4DDF0; font-size:12px; }"
        ".error { color:#FFB1A8; }"
        "headerbar { background:#111B30; color:#F4F1FF; min-height:48px; padding:0 8px; border:0; border-bottom:1px solid #30415F; box-shadow:none; }"
        "headerbar .title { color:#F4F1FF; font-size:14px; font-weight:800; }"
        "headerbar windowcontrols button { min-width:36px; min-height:30px; margin:0 3px; padding:0; border:1px solid transparent; border-radius:8px; background-color:transparent; background-image:none; color:#DCE4F5; box-shadow:none; outline:none; transition:background-color 180ms ease,border-color 180ms ease; }"
        "headerbar windowcontrols button:hover { background-color:#354A70; background-image:linear-gradient(135deg,#465C85,#293D60); border-color:#7188B5; color:#FFFFFF; box-shadow:0 2px 8px alpha(#000000,0.28); }"
        "headerbar windowcontrols button:active { background-color:#6654CF; background-image:none; border-color:#A99AFF; }"
        "headerbar windowcontrols button.close:hover { background-color:#C94252; background-image:linear-gradient(135deg,#E45C6B,#B83248); border-color:#F18B96; color:#FFFFFF; }";
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css, -1);
    gtk_style_context_add_provider_for_display(gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

static GtkWidget *make_subject_card(int index, gboolean output)
{
    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(card, "subject-card");
    gtk_box_append(GTK_BOX(card), label(subjects[index], "subject-title"));
    if (!output) {
        GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
        GtkWidget *attended_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        GtkWidget *held_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_hexpand(attended_box, TRUE);
        gtk_widget_set_hexpand(held_box, TRUE);
        gtk_box_append(GTK_BOX(attended_box), label("CLASSES ATTENDED", "field-label"));
        gtk_box_append(GTK_BOX(held_box), label("CLASSES HELD", "field-label"));
        attended_spins[index] = gtk_spin_button_new_with_range(0, 1000, 1);
        held_spins[index] = gtk_spin_button_new_with_range(0, 1000, 1);
        gtk_spin_button_set_numeric(GTK_SPIN_BUTTON(attended_spins[index]), TRUE);
        gtk_spin_button_set_numeric(GTK_SPIN_BUTTON(held_spins[index]), TRUE);
        gtk_box_append(GTK_BOX(attended_box), attended_spins[index]);
        gtk_box_append(GTK_BOX(held_box), held_spins[index]);
        gtk_box_append(GTK_BOX(row), attended_box);
        gtk_box_append(GTK_BOX(row), held_box);
        gtk_box_append(GTK_BOX(card), row);
        live_labels[index] = label("Enter counts for live percentage", "live");
        gtk_box_append(GTK_BOX(card), live_labels[index]);
        g_signal_connect(attended_spins[index], "value-changed",
                         G_CALLBACK(attendance_value_changed), GINT_TO_POINTER(index));
        g_signal_connect(held_spins[index], "value-changed",
                         G_CALLBACK(attendance_value_changed), GINT_TO_POINTER(index));
        GtkWidget *single_calc = gtk_button_new_with_label("Calculate this subject  →");
        gtk_widget_add_css_class(single_calc, "subject-calculate");
        gtk_widget_set_hexpand(single_calc, TRUE);
        gtk_widget_set_halign(single_calc, GTK_ALIGN_FILL);
        gtk_widget_set_margin_top(single_calc, 3);
        g_signal_connect(single_calc, "clicked", G_CALLBACK(calculate_one), GINT_TO_POINTER(index));
        gtk_box_append(GTK_BOX(card), single_calc);
    } else {
        result_labels[index] = label("Waiting for calculation", "result");
        gtk_label_set_wrap(GTK_LABEL(result_labels[index]), TRUE);
        result_bars[index] = gtk_progress_bar_new();
        gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(result_bars[index]), TRUE);
        gtk_progress_bar_set_text(GTK_PROGRESS_BAR(result_bars[index]), "—");
        gtk_box_append(GTK_BOX(card), result_bars[index]);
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
    gtk_window_set_default_size(GTK_WINDOW(window), 980, 940);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(header), TRUE);
    GtkWidget *window_title = gtk_label_new("ATTENDANCE CALCULATOR");
    gtk_widget_add_css_class(window_title, "title");
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(header), window_title);
    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_window_set_child(GTK_WINDOW(window), scroll);

    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_add_css_class(page, "page");
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), page);

    GtkWidget *hero = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(hero, "hero");
    gtk_box_append(GTK_BOX(hero), label("Your attendance.\nYour control.", "hero-title"));
    gtk_box_append(GTK_BOX(hero), label(
        "Track every subject separately. Use exact class counts for precise percentages.",
        "hero-subtitle"));
    gtk_box_append(GTK_BOX(hero), label("SEMESTER 1     •     AIML-1     •     SJB-301", "section-title"));
    gtk_box_append(GTK_BOX(page), hero);

    GtkWidget *settings = gtk_box_new(GTK_ORIENTATION_VERTICAL, 9);
    gtk_widget_add_css_class(settings, "panel");
    gtk_box_append(GTK_BOX(settings), label("01  /  CALCULATION SETTINGS", "section-title"));
    gtk_box_append(GTK_BOX(settings), label("Attendance current through (YYYY-MM-DD)", "field-label"));
    date_entry = gtk_entry_new();
    GDateTime *now = g_date_time_new_now_local();
    char *today = g_date_time_format(now, "%Y-%m-%d");
    gtk_editable_set_text(GTK_EDITABLE(date_entry), today);
    g_free(today);
    g_date_time_unref(now);
    gtk_box_append(GTK_BOX(settings), date_entry);
    gtk_box_append(GTK_BOX(settings), label("Required attendance target", "field-label"));
    const char *targets[] = {"75%", "85%", NULL};
    target_dropdown = gtk_drop_down_new_from_strings(targets);
    gtk_box_append(GTK_BOX(settings), target_dropdown);
    gtk_box_append(GTK_BOX(page), settings);

    GtkWidget *inputs = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(inputs, "panel");
    gtk_box_append(GTK_BOX(inputs), label("02  /  ENTER YOUR ATTENDANCE", "section-title"));
    gtk_box_append(GTK_BOX(inputs), label(
        "Enter the actual number of classes attended and held for each subject. "
        "The percentage updates instantly.", "muted"));
    GtkWidget *input_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(input_grid), 18);
    gtk_grid_set_column_spacing(GTK_GRID(input_grid), 18);
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        gtk_grid_attach(GTK_GRID(input_grid), make_subject_card(i, FALSE),
                        i % 2, i / 2, 1, 1);
    gtk_box_append(GTK_BOX(inputs), input_grid);

    GtkWidget *buttons = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *calc = gtk_button_new_with_label("✦  Calculate all subjects");
    GtkWidget *reset_button = gtk_button_new_with_label("Reset inputs");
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

    GtkWidget *outputs = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(outputs, "panel");
    gtk_box_append(GTK_BOX(outputs), label("03  /  YOUR SUBJECT BREAKDOWN", "section-title"));
    GtkWidget *output_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(output_grid), 18);
    gtk_grid_set_column_spacing(GTK_GRID(output_grid), 18);
    for (int i = 0; i < SUBJECT_COUNT; ++i)
        gtk_grid_attach(GTK_GRID(output_grid), make_subject_card(i, TRUE),
                        i % 2, i / 2, 1, 1);
    gtk_box_append(GTK_BOX(outputs), output_grid);
    gtk_box_append(GTK_BOX(page), outputs);

    GtkWidget *note = label(
        "Projection window: 31 Aug 2026 – 6 Jan 2027. Future classes are counted "
        "from the timetable; each scheduled subject block is one entry, including "
        "double-period labs. PHY includes PHYL; CAED includes theory and lab. "
        "PSC and PSC LAB remain separate. Holidays and cancelled classes must be "
        "reflected in the actual classes-held number you enter.", "muted");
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
