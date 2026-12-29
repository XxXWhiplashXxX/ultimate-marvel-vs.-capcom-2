/*
 * input_sdl.c  The players' controls: the keyboard and up to two game controllers, kept in mvc2.cfg
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sdl_front.h"

#include "naomi_host.h"
#include "naomi_input.h"
#include "input_sdl.h"

const INPUT_ACTION input_actions[ACTIONS] = {
    { "up", JVS_UP },      { "down", JVS_DOWN }, { "left", JVS_LEFT }, { "right", JVS_RIGHT },
    { "b1", JVS_B1 },      { "mp", JVS_MP },     { "b2", JVS_B2 },     { "b3", JVS_B3 },     /* mediums mod: mp, mk */
    { "b4", JVS_B4 },      { "mk", JVS_MK },     { "b5", JVS_B5 },     { "b6", JVS_B6 },     /* after the lights */
    { "start", JVS_START }, { "coin", 0 },
};

BINDING bindings[2][ACTIONS][MAX_BINDINGS];

static SDL_Gamepad* pads[2];

#define KEY(k) { BIND_KEY, SDL_SCANCODE_##k, 0 }
#define BUTTON(b) { BIND_BUTTON, SDL_GAMEPAD_BUTTON_##b, 0 }
#define AXIS(a, dir) { BIND_AXIS, SDL_GAMEPAD_AXIS_##a, dir }

/* shoulders and triggers last, so an arcade stick's two rows match the cabinet's */
/* mediums mod: this mod's layout, a set for each player; the second has the stick as well as the d-pad */
static const BINDING pad_defaults[2][ACTIONS][4] = {{
    { BUTTON(DPAD_UP) },
    { BUTTON(DPAD_DOWN) },
    { BUTTON(DPAD_LEFT) },
    { BUTTON(DPAD_RIGHT) },
    { BUTTON(WEST) },               /* light punch */
    { BUTTON(NORTH) },              /* medium punch */
    { AXIS(RIGHT_TRIGGER, 1) },     /* heavy punch */
    { BUTTON(RIGHT_SHOULDER) },     /* assist 1 */
    { BUTTON(SOUTH) },              /* light kick */
    { BUTTON(EAST) },               /* medium kick */
    { AXIS(LEFT_TRIGGER, 1) },      /* heavy kick */
    { BUTTON(LEFT_SHOULDER) },      /* assist 2 */
    { BUTTON(START) },
    { BUTTON(BACK) },
}, {
    { BUTTON(DPAD_UP), AXIS(LEFTY, -1) },
    { BUTTON(DPAD_DOWN), AXIS(LEFTY, 1) },
    { BUTTON(DPAD_LEFT), AXIS(LEFTX, -1) },
    { BUTTON(DPAD_RIGHT), AXIS(LEFTX, 1) },
    { BUTTON(WEST) },               /* light punch */
    { BUTTON(NORTH) },              /* medium punch */
    { AXIS(RIGHT_TRIGGER, 1) },     /* heavy punch */
    { BUTTON(RIGHT_SHOULDER) },     /* assist 1 */
    { BUTTON(SOUTH) },              /* light kick */
    { BUTTON(EAST) },               /* medium kick */
    { AXIS(LEFT_TRIGGER, 1) },      /* heavy kick */
    { BUTTON(LEFT_SHOULDER) },      /* assist 2 */
    { BUTTON(START) },
    { BUTTON(BACK) },
}};

static const BINDING key_defaults[2][ACTIONS] = {
    { KEY(UP), KEY(DOWN), KEY(LEFT), KEY(RIGHT), KEY(C), KEY(X), KEY(Z), KEY(V), KEY(D), KEY(S), KEY(A), KEY(F), KEY(RETURN), KEY(APOSTROPHE) },
    { KEY(HOME), KEY(END), KEY(DELETE), KEY(PAGEDOWN), KEY(E), KEY(W), KEY(Q), KEY(R), KEY(3), KEY(2), KEY(1), KEY(4), KEY(BACKSPACE), KEY(EQUALS) },
};

void input_defaults(int pl, int action) {
    int i, n = 0;
    memset(bindings[pl][action], 0, sizeof bindings[pl][action]);
    if (key_defaults[pl][action].type != BIND_NONE) {
        bindings[pl][action][n++] = key_defaults[pl][action];
    }
    for (i = 0; i < 4 && pad_defaults[pl][action][i].type != BIND_NONE && n < MAX_BINDINGS; i++) {
        bindings[pl][action][n++] = pad_defaults[pl][action][i];
    }
}

void input_init(void) {
    int pl, a;
    for (pl = 0; pl < 2; pl++) {
        for (a = 0; a < ACTIONS; a++) {
            input_defaults(pl, a);
        }
    }
    /* layouts SDL lacks */
    SDL_AddGamepadMappingsFromFile(host_save_path("gamecontrollerdb.txt"));
    input_load();
}

/* key:NAME, pad:BUTTON, or pad:AXIS+ or - */
const char* binding_name(const BINDING* b, char* buf, size_t size) {
    switch (b->type) {
    case BIND_KEY:
        snprintf(buf, size, "key:%s", SDL_GetScancodeName(b->code));
        break;
    case BIND_BUTTON:
        snprintf(buf, size, "pad:%s", SDL_GetGamepadStringForButton(b->code));
        break;
    case BIND_AXIS:
        snprintf(buf, size, "pad:%s%c", SDL_GetGamepadStringForAxis(b->code), b->dir < 0 ? '-' : '+');
        break;
    default:
        snprintf(buf, size, "none");
    }
    return buf;
}

static int binding_parse(const char* s, size_t n, BINDING* b) {
    char name[64];
    if (n < 5 || n - 4 >= sizeof name) {
        return 0;
    }
    memcpy(name, s + 4, n - 4);
    name[n - 4] = 0;
    if (strncmp(s, "key:", 4) == 0) {
        b->type = BIND_KEY;
        b->code = SDL_GetScancodeFromName(name);
        b->dir = 0;
        return b->code != SDL_SCANCODE_UNKNOWN;
    }
    if (strncmp(s, "pad:", 4) != 0) {
        return 0;
    }
    if (name[n - 5] == '+' || name[n - 5] == '-') {
        b->type = BIND_AXIS;
        b->dir = name[n - 5] == '-' ? -1 : 1;
        name[n - 5] = 0;
        b->code = SDL_GetGamepadAxisFromString(name);
        return b->code != SDL_GAMEPAD_AXIS_INVALID;
    }
    b->type = BIND_BUTTON;
    b->code = SDL_GetGamepadButtonFromString(name);
    b->dir = 0;
    return b->code != SDL_GAMEPAD_BUTTON_INVALID;
}

static void setting_name(int pl, int action, char* buf, size_t size) {
    snprintf(buf, size, "p%d %s", pl + 1, input_actions[action].name);
}

void input_load(void) {
    int pl, a;
    for (pl = 0; pl < 2; pl++) {
        for (a = 0; a < ACTIONS; a++) {
            char key[32];
            const char* v;
            int n = 0;
            setting_name(pl, a, key, sizeof key);
            v = config_get(key);
            if (v == NULL) {
                continue;
            }
            memset(bindings[pl][a], 0, sizeof bindings[pl][a]);
            /* split at ", " before key: or pad:, since a key's name can hold either */
            while (*v != 0 && n < MAX_BINDINGS) {
                const char* end = v;
                while ((end = strstr(end + 1, ", ")) != NULL && strncmp(end + 2, "key:", 4) != 0 &&
                       strncmp(end + 2, "pad:", 4) != 0) {
                }
                if (end == NULL) {
                    end = v + strlen(v);
                }
                if (binding_parse(v, end - v, &bindings[pl][a][n])) {
                    n++;
                } else {
                    memset(&bindings[pl][a][n], 0, sizeof bindings[pl][a][n]);
                }
                v = *end != 0 ? end + 2 : end;
            }
        }
    }
}

/* those changed, and those mvc2.cfg has already */
void input_save(int pl) {
    int a, i;
    for (a = 0; a < ACTIONS; a++) {
        char key[32], value[MAX_BINDINGS * 40], one[40];
        BINDING now[MAX_BINDINGS];
        size_t len = 0;
        setting_name(pl, a, key, sizeof key);
        memcpy(now, bindings[pl][a], sizeof now);
        input_defaults(pl, a);
        i = memcmp(now, bindings[pl][a], sizeof now) == 0;
        memcpy(bindings[pl][a], now, sizeof now);
        if (i && config_get(key) == NULL) {
            continue;
        }
        value[0] = 0;
        for (i = 0; i < MAX_BINDINGS && bindings[pl][a][i].type != BIND_NONE; i++) {
            len += snprintf(value + len, sizeof value - len, "%s%s", i > 0 ? ", " : "",
                            binding_name(&bindings[pl][a][i], one, sizeof one));
        }
        {
            const char* old = config_get(key);
            if (old == NULL || strcmp(old, i > 0 ? value : "none") != 0) {
                config_set(key, i > 0 ? value : "none");
            }
        }
    }
}

/* mediums mod: added to the control's keys and buttons. Nothing is replaced, here or on another control, so one button can
   work several (a macro); when the control is full, its last goes */
void input_set(int pl, int action, const BINDING* b) {
    int i;
    for (i = 0; i < MAX_BINDINGS && bindings[pl][action][i].type != BIND_NONE; i++) {
        const BINDING* o = &bindings[pl][action][i];
        if (o->type == b->type && o->code == b->code && o->dir == b->dir) {
            return;
        }
    }
    bindings[pl][action][i < MAX_BINDINGS ? i : MAX_BINDINGS - 1] = *b;
}

void input_clear(int pl, int action) {
    memset(bindings[pl][action], 0, sizeof bindings[pl][action]);
}

/* a pad as the log's devices lines give it: its name, ids and connection (wireless: Bluetooth or a dongle) */
static void pad_log(const char* what, SDL_Gamepad* pad, int player) {
    SDL_JoystickConnectionState c = SDL_GetGamepadConnectionState(pad);
    const char* name = SDL_GetGamepadName(pad);
    host_log("devices: pad %s name=\"%s\" vid=%04x pid=%04x connection=%s player=%d", what, name != NULL ? name : "?",
             SDL_GetGamepadVendor(pad), SDL_GetGamepadProduct(pad),
             c == SDL_JOYSTICK_CONNECTION_WIRED ? "wired" : c == SDL_JOYSTICK_CONNECTION_WIRELESS ? "wireless" : "unknown",
             player);
}

void input_event(const SDL_Event* e) {
    int i;
    if (e->type == SDL_EVENT_GAMEPAD_ADDED) {
        SDL_JoystickID id = pad_added_id(e);
        for (i = 0; i < 2; i++) {
            if (pads[i] != NULL && SDL_GetGamepadID(pads[i]) == id) {
                return;
            }
        }
        for (i = 0; i < 2 && pads[i] != NULL; i++) {
        }
        if (i < 2) {
            pads[i] = pad_open_added(e);
            if (pads[i] != NULL) {
                host_log("player %d: %s", i + 1, SDL_GetGamepadName(pads[i]));
                pad_log("added", pads[i], i + 1);
            }
        }
    } else if (e->type == SDL_EVENT_GAMEPAD_REMOVED) {
        for (i = 0; i < 2; i++) {
            if (pads[i] != NULL && SDL_GetGamepadID(pads[i]) == e->gdevice.which) {
                host_log("player %d: controller gone", i + 1);
                pad_log("removed", pads[i], i + 1);
                SDL_CloseGamepad(pads[i]);
                pads[i] = NULL;
            }
        }
    }
}

SDL_Gamepad* input_pad(int pl) {
    return pads[pl];
}

int input_pad_player(SDL_JoystickID id) {
    int i;
    for (i = 0; i < 2; i++) {
        if (pads[i] != NULL && SDL_GetGamepadID(pads[i]) == id) {
            return i;
        }
    }
    return -1;
}

int input_menu_combo(int pl) {
    return pads[pl] != NULL &&
           ((SDL_GetGamepadButton(pads[pl], SDL_GAMEPAD_BUTTON_BACK) &&
             SDL_GetGamepadButton(pads[pl], SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) ||
            (SDL_GetGamepadButton(pads[pl], SDL_GAMEPAD_BUTTON_LEFT_STICK) &&
             SDL_GetGamepadButton(pads[pl], SDL_GAMEPAD_BUTTON_RIGHT_STICK)));
}

int input_held(int pl, const BINDING* b) {
    switch (b->type) {
    case BIND_KEY:
        return key_held(b->code);
    case BIND_BUTTON:
        return pads[pl] != NULL && SDL_GetGamepadButton(pads[pl], b->code);
    case BIND_AXIS:
        return pads[pl] != NULL && SDL_GetGamepadAxis(pads[pl], b->code) * b->dir > 16384;
    }
    return 0;
}

/* mediums mod: the switches of F1's ULTIMATE, kept in mvc2.cfg. Each one's words, the first of them its default */
static const struct {
    const char *key, *word[3];
} mod_set[MOD_SWITCHES] = {
    { "medium_buttons", { "on", "off" } },
    { "light_light", { "rapid", "mediums", "off" } },
    { "two_kicks_jump", { "on", "off" } },
    { "easy_inputs", { "on", "off" } },
    { "lp_lk_moves", { "on", "off" } },
    { "assist_names", { "on", "off" } },
};
static int mod_at[MOD_SWITCHES], mod_read;

static int mod_now(int which) {
    if (!mod_read) {
        int i, w;
        for (i = 0; i < MOD_SWITCHES; i++) {
            const char* v = config_get(mod_set[i].key);
            for (w = 0; v != NULL && w < 3 && mod_set[i].word[w] != NULL; w++) {
                if (strcmp(v, mod_set[i].word[w]) == 0) {
                    mod_at[i] = w;
                }
            }
            if (i == MOD_LIGHTS && v != NULL && strcmp(v, "on") == 0) {
                mod_at[i] = 1;      /* versions 1.0 and 1.1 had on for mediums */
            }
        }
        mod_read = 1;
    }
    return mod_at[which];
}

const char* input_mod_word(int which) {
    static const char* const shown[] = { "RAPID FIRE", "MEDIUMS", "OFF" };
    return which == MOD_LIGHTS ? shown[mod_now(which)] : mod_now(which) ? "OFF" : "ON";
}

void input_mod_turn(int which, int by) {
    int n = which == MOD_LIGHTS ? 3 : 2;
    mod_at[which] = (mod_now(which) + by + n) % n;
    config_set(mod_set[which].key, mod_set[which].word[mod_at[which]]);
}

/* off, the medium buttons do nothing; light, light's and two kicks' switches go to the game as bits of the player's own
   controls, so netplay's other side and its rollback see the same */
void mod_assist_names_set(int on);      /* nl_am.c */

void input_mod(HOST_INPUT* in) {
    int pl;
    mod_assist_names_set(mod_now(MOD_NAMES) == 0);
    for (pl = 0; pl < 2; pl++) {
        if (mod_now(MOD_MEDIUMS) != 0) {
            in->player[pl] &= ~(uint32_t)(JVS_MP | JVS_MK);
            in->player[pl] |= JVS_NO_MED;
        }
        if (mod_now(MOD_LIGHTS) != 1) {
            in->player[pl] |= mod_now(MOD_LIGHTS) == 0 ? JVS_NO_LL | JVS_RAPID : JVS_NO_LL;
        }
        if (mod_now(MOD_JUMP) == 0) {
            in->player[pl] |= JVS_KK_JUMP;
        }
        if (mod_now(MOD_EASY) == 0) {
            in->player[pl] |= JVS_EASY;
        }
        if (mod_now(MOD_LPLK) == 0) {
            in->player[pl] |= JVS_LPLK;
        }
    }
}

void input_read(HOST_INPUT* in) {
    static int coin_held;
    int pl, a, i, coin = 0;
    for (pl = 0; pl < 2; pl++) {
        for (a = 0; a < ACTIONS; a++) {
            for (i = 0; i < MAX_BINDINGS && bindings[pl][a][i].type != BIND_NONE; i++) {
                if (input_held(pl, &bindings[pl][a][i])) {
                    if (input_actions[a].bit != 0) {
                        in->player[pl] |= input_actions[a].bit;
                    } else {
                        coin = 1;
                        in->player[pl] |= JVS_TAUNT;    /* mediums mod */
                    }
                }
            }
        }
    }
    input_opposites(in);
    for (pl = 0; pl < 2; pl++) {
        if (input_menu_combo(pl)) {
            coin_held = 1;          /* not from the controls screen's buttons */
            in->player[pl] &= ~(uint32_t)JVS_TAUNT;
        }
    }
    in->coin = coin && !coin_held;
    coin_held = coin;
}
