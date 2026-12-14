#include <stdio.h>
#include <string.h>
#include <switch.h>

static const struct {
    char tag[8];
    const char *name;
} languages[] = {
    {"ja", "Japanese"},           {"fr", "French"},
    {"zh-Hans", "Chinese (Simplified)"}, {"fr-CA", "French (Canada)"},
    {"zh-Hant", "Chinese (Traditional)"}, {"de", "German"},
    {"ko", "Korean"},             {"it", "Italian"},
    {"en-US", "English (US)"},    {"nl", "Dutch"},
    {"en-GB", "English (UK)"},    {"pl", "Polish"},
    {"es", "Spanish (Spain)"},    {"pt", "Portuguese"},
    {"es-419", "Spanish (Latin America)"}, {"pt-BR", "Portuguese (Brazil)"},
    {"th", "Thai"},               {"ru", "Russian"},
};

enum { Count = sizeof(languages) / sizeof(languages[0]), Top = 8, Footer = 39 };

static u64 codeFor(int index) {
    // Switch 2 stores the ASCII tag in a zero-padded little-endian word.
    u64 code;
    memcpy(&code, languages[index].tag, sizeof(code));
    return code;
}

static char error[72];
static int current = -1;

static bool readCurrent(void) {
    current = -1;
    u64 code = 0;
    Result rc = setInitialize();
    if (R_SUCCEEDED(rc)) {
        rc = setGetLanguageCode(&code);
        setExit();
    }
    if (R_FAILED(rc)) {
        snprintf(error, sizeof(error), "Language read failed: 0x%08x", rc);
        return false;
    }
    for (int i = 0; i < Count; ++i) {
        if (codeFor(i) == code) current = i;
    }
    return true;
}

static bool apply(int selected) {
    Result rc = setsysInitialize();
    if (R_SUCCEEDED(rc)) {
        rc = setsysSetLanguageCode(codeFor(selected));
        setsysExit();
    }
    if (R_FAILED(rc)) {
        snprintf(error, sizeof(error), "set:sys write failed: 0x%08x", rc);
        return false;
    }
    if (!readCurrent()) return false;
    if (current == selected) return true;
    snprintf(error, sizeof(error), "Readback did not match %s.", languages[selected].tag);
    return false;
}

static void at(int x, int y) {
    printf("\x1b[%d;%dH", y + 1, x + 1);
}

static void draw(int selected) {
    consoleClear();
    at(4, 3);
    printf("\x1b[36;1mSYSTEM LANGUAGE\x1b[0m     Current: %s",
           current < 0 ? "Unknown" : languages[current].name);
    for (int i = 0; i < Count; ++i) {
        at(4 + 37 * (i % 2), Top + 3 * (i / 2));
        printf("%s %c %-22s %7s  \x1b[0m",
               selected == i ? "\x1b[30;46m" : "",
               selected == i ? '>' : ' ', languages[i].name, languages[i].tag);
    }
    at(4, 36);
    printf("\x1b[33m%s\x1b[0m", error);
    at(4, Footer);
    printf("  [+] Exit  ");
    at(55, Footer);
    printf("\x1b[32;1m  [A] Apply %-7s \x1b[0m", languages[selected].tag);
}

static void drawResult(bool changed) {
    consoleClear();
    at(4, 17);
    printf("\x1b[32;1m%s\x1b[0m", changed ? "Language saved and verified." : "Already set. No changes made.");
    at(4, 20);
    printf("Current language: %s (%s)", languages[current].name, languages[current].tag);
    at(4, Footer);
    printf("  [+] Exit  ");
}

static u64 touchInput(int *selected) {
    static bool held = true;
    HidTouchScreenState state;
    if (!hidGetTouchScreenStates(&state, 1)) return 0;
    bool tap = !held && state.count == 1;
    held = state.count != 0;
    if (!tap) return 0;

    // Default touch range is 1280x720; console cells are 16x16.
    int x = state.touches[0].x / 16;
    int y = state.touches[0].y / 16;
    if (y >= Footer - 1 && y <= Footer + 1) {
        if (x >= 4 && x < 16) return HidNpadButton_Plus;
        if (x >= 55 && x < 75) return HidNpadButton_A;
    }
    if (y >= Top - 1 && y < Top - 1 + 3 * (Count / 2)) {
        int row = (y - Top + 1) / 3;
        if (x >= 4 && x < 39) *selected = row * 2;
        if (x >= 41 && x < 76) *selected = row * 2 + 1;
    }
    return 0;
}

int main(void) {
    consoleInit(NULL);
    padConfigureInput(8, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeAny(&pad);
    hidInitializeTouchScreen();

    readCurrent();
    int selected = current < 0 ? 0 : current;
    bool ready = false;
    bool done = false;
    draw(selected);
    while (appletMainLoop()) {
        consoleUpdate(NULL);
        padUpdate(&pad);
        // Ignore the launch button until the controller has been released.
        if (padIsConnected(&pad) && !padGetButtons(&pad)) ready = true;
        int previous = selected;
        u64 keys = ready ? padGetButtonsDown(&pad) : 0;
        keys |= touchInput(&selected);
        if (keys & HidNpadButton_Plus) break;
        if (done) continue;
        if (keys & HidNpadButton_AnyUp) selected = (selected + Count - 2) % Count;
        if (keys & HidNpadButton_AnyDown) selected = (selected + 2) % Count;
        if (keys & (HidNpadButton_AnyLeft | HidNpadButton_AnyRight)) selected ^= 1;
        if (previous != selected) {
            error[0] = '\0';
            draw(selected);
        } else if (keys & HidNpadButton_A) {
            bool changed = selected != current;
            done = !changed || apply(selected);
            if (done) drawResult(changed);
            else draw(selected);
        }
    }
    consoleExit(NULL);
    return 0;
}
