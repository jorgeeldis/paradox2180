/* Paradox 2180 - journal: text notes and voice memos */
#include "ui_internal.h"

#define MAX_ENTRIES 32

typedef struct {
    char text[244];
    char when[8];
    bool voice;
    uint16_t secs;
    uint16_t id;            /* never reused, so the phone can skip what it has */
} entry_t;

static entry_t entries[MAX_ENTRIES];
static uint8_t n_entries, sel;
static uint16_t next_id = 1;
static lv_obj_t *scr, *list, *v_title, *v_when, *v_text;



static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr) scr = list = v_title = v_when = v_text = NULL;
}

static void add_entry(const char *text, bool voice, uint16_t secs)
{
    if (n_entries == MAX_ENTRIES) {          /* drop the oldest */
        memmove(&entries[0], &entries[1], sizeof(entry_t) * (MAX_ENTRIES - 1));
        n_entries--;
    }
    entry_t *en = &entries[n_entries++];
    snprintf(en->text, sizeof en->text, "%s", text);
    snprintf(en->when, sizeof en->when, "%02u:%02u", ui_st.hour, ui_st.minute);
    en->voice = voice;
    en->secs = secs;
    en->id = next_id++;
    sel = (uint8_t)(n_entries - 1);
    ui_hal_journal_saved(en->text, voice, secs);
}

static void show(uint8_t i)
{
    if (!scr) return;
    if (!n_entries) {
        lv_label_set_text(v_title, "No entries yet");
        lv_label_set_text(v_when, "");
        lv_label_set_text(v_text, "Write what you see around the city,\nor record a quick voice memo.");
        return;
    }
    entry_t *en = &entries[i];
    lv_label_set_text(v_title, en->voice ? LV_SYMBOL_AUDIO "  VOICE MEMO" : LV_SYMBOL_EDIT "  NOTE");
    lv_obj_set_style_text_color(v_title, en->voice ? C_RED : C_GLOW, 0);
    lv_label_set_text_fmt(v_when, "Today  %s", en->when);
    if (en->voice)
        lv_label_set_text_fmt(v_text, "Length %u:%02u\nSaved on the device and synced\nto your phone when connected.", en->secs / 60, en->secs % 60);
    else
        lv_label_set_text(v_text, en->text);
}

static void item_cb(lv_event_t *e)
{
    sel = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    show(sel);
}

static void build_list(void)
{
    if (!scr) return;
    lv_obj_clean(list);
    for (int i = n_entries - 1; i >= 0; i--) {
        entry_t *en = &entries[i];
        char line[64];
        if (en->voice) snprintf(line, sizeof line, "%s   Voice memo %u:%02u", en->when, en->secs / 60, en->secs % 60);
        else snprintf(line, sizeof line, "%s   %.20s%s", en->when, en->text, strlen(en->text) > 20 ? "..." : "");
        lv_obj_t *b = lv_list_add_button(list, en->voice ? LV_SYMBOL_AUDIO : LV_SYMBOL_EDIT, line);
        lv_obj_set_style_bg_color(b, i == sel ? C_PANEL2 : C_PANEL, 0);
        lv_obj_set_style_text_color(b, C_FG, 0);
        lv_obj_set_style_border_color(b, C_LINE, 0);
        lv_obj_t *lbl = lv_obj_get_child(b, 1);
        if (lbl) lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP);
        lv_obj_add_event_cb(b, item_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    show(sel);
}

void scr_journal_add_text(const char *text)
{
    add_entry(text, false, 0);
    build_list();
    ui_toast(LV_SYMBOL_SAVE "  Note saved", C_GLOW, 1500);
}

bool scr_journal_add_voice(uint16_t secs)
{
    add_entry("Voice memo", true, secs);
    build_list();
    ui_toast(LV_SYMBOL_SAVE "  Voice memo saved", C_GLOW, 1500);
    return true;
}

uint8_t ui_journal_count(void) { return n_entries; }

bool ui_journal_get(uint8_t i, uint16_t *id, const char **text, const char **when, bool *voice, uint16_t *secs)
{
    if (i >= n_entries) return false;
    const entry_t *en = &entries[i];
    *id = en->id; *text = en->text; *when = en->when; *voice = en->voice; *secs = en->secs;
    return true;
}

static void note_cb(lv_event_t *e) { (void)e; ui_ov_editor(); }
static void memo_cb(lv_event_t *e) { (void)e; ui_ov_recorder(); }

lv_obj_t *scr_journal_create(void)
{
    lv_obj_t *body;
    scr = ui_page("CITY JOURNAL", C_GLOW, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    list = lv_list_create(body);
    lv_obj_set_pos(list, 16, 16);
    lv_obj_set_size(list, 340, 360);
    lv_obj_set_style_bg_color(list, C_PANEL, 0);
    lv_obj_set_style_border_color(list, C_LINE, 0);
    lv_obj_set_style_radius(list, 14, 0);
    lv_obj_set_style_pad_all(list, 6, 0);

    lv_obj_t *v = ui_card(body, 372, 16, 412, 280);
    v_title = ui_label(v, F_SMALL, C_GLOW, "");
    lv_obj_set_style_text_letter_space(v_title, 2, 0);
    v_when = ui_label(v, F_SMALL, C_MUTED, "");
    lv_obj_align(v_when, LV_ALIGN_TOP_RIGHT, 0, 0);
    v_text = ui_label(v, F_MED, C_FG, "");
    lv_obj_set_width(v_text, 380);
    lv_label_set_long_mode(v_text, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(v_text, 0, 34);

    lv_obj_t *bn = ui_button(body, LV_SYMBOL_EDIT "  NEW NOTE", C_GLOW, 200, 64);
    lv_obj_set_pos(bn, 372, 312);
    lv_obj_add_event_cb(bn, note_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bm = ui_button(body, LV_SYMBOL_AUDIO "  VOICE MEMO", C_RED, 200, 64);
    lv_obj_set_pos(bm, 584, 312);
    lv_obj_add_event_cb(bm, memo_cb, LV_EVENT_CLICKED, NULL);

    build_list();
    return scr;
}
