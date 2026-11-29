// STAR LEGENDS - GBA RPG (Phase 1: Saga Edition)
// Mode 3, no libraries needed. Build with devkitARM (see Makefile).
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u16 *)0x04000000)
#define REG_VCOUNT  (*(volatile u16 *)0x04000006)
#define REG_KEYS    (*(volatile u16 *)0x04000130)
#define VRAM        ((volatile u16 *)0x06000000)
#define SRAM        ((volatile u8 *)0x0E000000)

#define KEY_A 1
#define KEY_B 2
#define KEY_SELECT 4
#define KEY_START 8
#define KEY_RIGHT 16
#define KEY_LEFT 32
#define KEY_UP 64
#define KEY_DOWN 128
#define KEY_R 256
#define KEY_L 512

#define RGB(r, g, b) ((u16)((r) | ((g) << 5) | ((b) << 10)))
#define WHITE  RGB(31, 31, 31)
#define YELLOW RGB(31, 28, 4)
#define RED    RGB(28, 4, 4)
#define GREEN  RGB(6, 26, 6)
#define BLUE   RGB(8, 14, 31)
#define GRAY   RGB(13, 13, 13)
#define ORANGE RGB(31, 15, 2)
#define DARK   RGB(2, 2, 5)
#define SKY    RGB(10, 20, 31)
#define GROUND RGB(7, 19, 5)
#define SKIN   RGB(31, 23, 17)
#define BLACK  RGB(2, 2, 2)

#define IWRAM_CODE __attribute__((section(".iwram"), long_call, noinline))
__attribute__((used)) static const char sram_id[] = "SRAM_V113"; /* tells emulators: 32K SRAM save */

/* ---------------- 8x8 font (public-domain style, LSB = left pixel) ---------------- */
/* order: space, 0-9, A-Z, / > ! . - : */
static const u8 font[43][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0x3E, 0x63, 0x73, 0x7B, 0x6F, 0x67, 0x3E, 0}, {0x0C, 0x0E, 0x0C, 0x0C, 0x0C, 0x0C, 0x3F, 0},
    {0x1E, 0x33, 0x30, 0x1C, 0x06, 0x33, 0x3F, 0}, {0x1E, 0x33, 0x30, 0x1C, 0x30, 0x33, 0x1E, 0},
    {0x38, 0x3C, 0x36, 0x33, 0x7F, 0x30, 0x78, 0}, {0x3F, 0x03, 0x1F, 0x30, 0x30, 0x33, 0x1E, 0},
    {0x1C, 0x06, 0x03, 0x1F, 0x33, 0x33, 0x1E, 0}, {0x3F, 0x33, 0x30, 0x18, 0x0C, 0x0C, 0x0C, 0},
    {0x1E, 0x33, 0x33, 0x1E, 0x33, 0x33, 0x1E, 0}, {0x1E, 0x33, 0x33, 0x3E, 0x30, 0x18, 0x0E, 0},
    {0x0C, 0x1E, 0x33, 0x33, 0x3F, 0x33, 0x33, 0}, {0x3F, 0x66, 0x66, 0x3E, 0x66, 0x66, 0x3F, 0},
    {0x3C, 0x66, 0x03, 0x03, 0x03, 0x66, 0x3C, 0}, {0x1F, 0x36, 0x66, 0x66, 0x66, 0x36, 0x1F, 0},
    {0x7F, 0x46, 0x16, 0x1E, 0x16, 0x46, 0x7F, 0}, {0x7F, 0x46, 0x16, 0x1E, 0x16, 0x06, 0x0F, 0},
    {0x3C, 0x66, 0x03, 0x03, 0x73, 0x66, 0x7C, 0}, {0x33, 0x33, 0x33, 0x3F, 0x33, 0x33, 0x33, 0},
    {0x1E, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x1E, 0}, {0x78, 0x30, 0x30, 0x30, 0x33, 0x33, 0x1E, 0},
    {0x67, 0x66, 0x36, 0x1E, 0x36, 0x66, 0x67, 0}, {0x0F, 0x06, 0x06, 0x06, 0x46, 0x66, 0x7F, 0},
    {0x63, 0x77, 0x7F, 0x7F, 0x6B, 0x63, 0x63, 0}, {0x63, 0x67, 0x6F, 0x7B, 0x73, 0x63, 0x63, 0},
    {0x1C, 0x36, 0x63, 0x63, 0x63, 0x36, 0x1C, 0}, {0x3F, 0x66, 0x66, 0x3E, 0x06, 0x06, 0x0F, 0},
    {0x1E, 0x33, 0x33, 0x33, 0x3B, 0x1E, 0x38, 0}, {0x3F, 0x66, 0x66, 0x3E, 0x36, 0x66, 0x67, 0},
    {0x1E, 0x33, 0x07, 0x0E, 0x38, 0x33, 0x1E, 0}, {0x3F, 0x2D, 0x0C, 0x0C, 0x0C, 0x0C, 0x1E, 0},
    {0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x3F, 0}, {0x33, 0x33, 0x33, 0x33, 0x33, 0x1E, 0x0C, 0},
    {0x63, 0x63, 0x63, 0x6B, 0x7F, 0x77, 0x63, 0}, {0x63, 0x63, 0x36, 0x1C, 0x1C, 0x36, 0x63, 0},
    {0x33, 0x33, 0x33, 0x1E, 0x0C, 0x0C, 0x1E, 0}, {0x7F, 0x63, 0x31, 0x18, 0x4C, 0x66, 0x7F, 0},
    {0x60, 0x30, 0x18, 0x0C, 0x06, 0x03, 0x01, 0}, {0x06, 0x0C, 0x18, 0x30, 0x18, 0x0C, 0x06, 0},
    {0x0C, 0x1E, 0x1E, 0x0C, 0x0C, 0, 0x0C, 0},    {0, 0, 0, 0, 0, 0x0C, 0x0C, 0},
    {0, 0, 0, 0x3F, 0, 0, 0, 0},                   {0, 0x0C, 0x0C, 0, 0, 0x0C, 0x0C, 0},
};

static const u8 *glyph(char c) {
    int i = 0;
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c >= '0' && c <= '9') i = c - '0' + 1;
    else if (c >= 'A' && c <= 'Z') i = c - 'A' + 11;
    else switch (c) {
        case '/': i = 37; break; case '>': i = 38; break; case '!': i = 39; break;
        case '.': i = 40; break; case '-': i = 41; break; case ':': i = 42; break;
    }
    return font[i];
}

/* ---------------- drawing ---------------- */
static void fill(int x, int y, int w, int h, u16 c) {
    for (int j = 0; j < h; j++) {
        int yy = y + j;
        if (yy < 0 || yy >= 160) continue;
        for (int i = 0; i < w; i++) {
            int xx = x + i;
            if (xx >= 0 && xx < 240) VRAM[yy * 240 + xx] = c;
        }
    }
}

static int text(int x, int y, const char *s, u16 c, int sc) {
    for (; *s; s++) {
        const u8 *g = glyph(*s);
        for (int r = 0; r < 8; r++)
            for (int b = 0; b < 8; b++)
                if ((g[r] >> b) & 1) fill(x + b * sc, y + r * sc, sc, sc, c);
        x += 8 * sc;
    }
    return x;
}

static char *cat(char *d, const char *s) { while (*s) *d++ = *s++; *d = 0; return d; }
static char *catn(char *d, int n) {
    char t[12]; int i = 0;
    if (n <= 0) { *d++ = '0'; *d = 0; return d; }
    while (n) { t[i++] = '0' + n % 10; n /= 10; }
    while (i) *d++ = t[--i];
    *d = 0; return d;
}

static void bar(int x, int y, int w, int h, int cur, int max, u16 col) {
    if (cur < 0) cur = 0;
    fill(x, y, w, h, GRAY);
    if (max > 0) fill(x, y, w * cur / max, h, col);
}

/* placeholder fighter made of rectangles - replace with real sprites later */
static void fighter(int x, int y, u16 body, u16 skin, u16 hair, int spiky) {
    fill(x + 2, y + 24, 5, 8, body);
    fill(x + 9, y + 24, 5, 8, body);
    fill(x, y + 8, 16, 16, body);
    fill(x + 4, y, 8, 8, skin);
    fill(x + 3, y - 3, 10, 4, hair);
    if (spiky) {
        fill(x + 4, y - 7, 2, 4, hair);
        fill(x + 8, y - 8, 2, 5, hair);
        fill(x + 11, y - 6, 2, 3, hair);
    }
}

/* ---------------- game data ---------------- */
typedef struct { const char *name; int hp, atk, hpg, atkg; } Hero;
static const Hero heroes[5] = {
    {"KAIRO", 120, 25, 25, 5}, {"RYUU", 110, 22, 24, 6}, {"VEXAR", 115, 27, 24, 5},
    {"ZORAN", 130, 22, 28, 4}, {"TIBO", 100, 20, 20, 4},
};
static const u16 hbody[5] = {RGB(31, 15, 2), RGB(20, 8, 26), RGB(8, 14, 31), RGB(26, 26, 28), RGB(31, 20, 3)};
static const u16 hskin[5] = {SKIN, SKIN, SKIN, RGB(8, 24, 8), SKIN};
static const u16 hhair[5] = {BLACK, BLACK, BLACK, RGB(8, 24, 8), SKIN};

typedef struct { const char *n; u8 lv, ki; u16 pw; } Skill;
static const Skill skills[5][4] = {
    {{"ATTACK", 1, 0, 100}, {"WAVE BLAST", 3, 20, 220}, {"OVERDRIVE", 6, 30, 320}, {"STAR BOMB", 12, 60, 600}},
    {{"ATTACK", 1, 0, 100}, {"SPARK SHOT", 3, 20, 220}, {"WAVE BLAST", 6, 30, 320}, {"TWIN BEAM", 12, 60, 600}},
    {{"ATTACK", 1, 0, 100}, {"COMET GUN", 3, 20, 220}, {"BIG BURST", 6, 30, 320}, {"FINAL FLARE", 12, 60, 600}},
    {{"ATTACK", 1, 0, 100}, {"DRILL BEAM", 3, 20, 220}, {"VOID ZONE", 6, 30, 320}, {"NOVA ORB", 12, 60, 600}},
    {{"ATTACK", 1, 0, 100}, {"SAW DISC", 3, 20, 220}, {"WAVE BLAST", 6, 30, 320}, {"SOLAR FLASH", 12, 60, 600}},
};

typedef struct { const char *n; u8 lv; u16 m; } Form;
static const Form forms[5][3] = {
    {{"BASE", 1, 100}, {"GOLD MODE", 12, 190}, {"GOLD MAX", 18, 280}},
    {{"BASE", 1, 100}, {"AURA", 10, 180}, {"AURA MAX", 16, 250}},
    {{"BASE", 1, 100}, {"GOLD", 12, 190}, {"ROYAL", 16, 240}},
    {{"BASE", 1, 100}, {"FUSED CORE", 10, 150}, {"FUSED PRIME", 16, 200}},
    {{"BASE", 1, 100}, {"POWER UP", 10, 130}, {"MAX POWER", 16, 160}},
};

typedef struct { const char *name, *saga; int hp, atk, xp; } Enemy;
static const Enemy story[] = {
    {"RAKKO", "RAIDER SAGA", 180, 10, 60},        {"BOLDAR", "RAIDER SAGA", 320, 16, 90},
    {"KRONOS", "RAIDER SAGA", 520, 22, 140},      {"CAPT GRIM", "PLANET SAGA", 760, 26, 200},
    {"EMPEROR ZOL", "PLANET SAGA", 1200, 34, 320}, {"UNIT 19", "ROBOT SAGA", 900, 32, 260},
    {"UNIT 17", "ROBOT SAGA", 1100, 36, 300},     {"BIOTRON", "BIO SAGA", 1500, 40, 380},
    {"BIOTRON MAX", "BIO SAGA", 2300, 46, 520},   {"DARKO", "MAGIC SAGA", 2400, 48, 500},
    {"BLOBBO", "MAGIC SAGA", 3200, 55, 700},      {"CHAOS GOO", "MAGIC SAGA", 4200, 62, 900},
};
#define NCH ((int)(sizeof(story) / sizeof(story[0])))
#define MAXLV 20

/* ---------------- state ---------------- */
enum { ST_TITLE, ST_SELECT, ST_CHAP, ST_BATTLE };
static int state, dirty = 1, frame, hasSave;
static int hero, level = 1, xp, progress;
static int hsel, csel, msel;
static u32 seed = 12345;

static int rnd(int n) { seed = seed * 1664525u + 1013904223u; return (int)((seed >> 16) % (u32)n); }
static int xpnext(int l) { return 30 + 20 * l; }
static int maxhp(void) { return heroes[hero].hp + heroes[hero].hpg * (level - 1); }
static int atkv(void) { return heroes[hero].atk + heroes[hero].atkg * (level - 1); }
static int maxki(void) { return 50 + 5 * level; }

/* ---------------- save (SRAM) ---------------- */
IWRAM_CODE static void sram_write(const u8 *s, int n) { for (int i = 0; i < n; i++) SRAM[i] = s[i]; }
IWRAM_CODE static void sram_read(u8 *d, int n) { for (int i = 0; i < n; i++) d[i] = SRAM[i]; }
static void save(void) {
    u8 b[6] = {0xDB, (u8)hero, (u8)level, (u8)(xp & 255), (u8)(xp >> 8), (u8)progress};
    sram_write(b, 6);
}
static void load(void) {
    u8 b[6];
    sram_read(b, 6);
    if (b[0] == 0xDB && b[1] < 5 && b[2] >= 1 && b[2] <= MAXLV && b[5] <= NCH) {
        hero = b[1]; level = b[2]; xp = b[3] | (b[4] << 8); progress = b[5]; hasSave = 1;
    }
}

/* ---------------- battle ---------------- */
static int php, pki, ehp, emax, eatk, expr, curidx, training, form, phase, guard;
static const char *ename;
static char log1[32], log2[32];

static void start_battle(int idx) {
    curidx = idx; training = idx < 0;
    if (training) { ename = "TRAINING BOT"; emax = 60 + level * 35; eatk = 8 + level * 2; expr = level * 10 + 10; }
    else { ename = story[idx].name; emax = story[idx].hp; eatk = story[idx].atk; expr = story[idx].xp; }
    ehp = emax; php = maxhp(); pki = maxki(); form = 0; phase = 0; msel = 0; guard = 0;
    cat(log1, "BATTLE START!"); log2[0] = 0;
    state = ST_BATTLE;
}

static void player_act(void) {
    char *p;
    if (msel == 4) {
        pki += 25; if (pki > maxki()) pki = maxki();
        guard = 1;
        cat(log1, "YOU CHARGE YOUR KI!"); cat(log2, "KI UP - GUARDING");
    } else {
        const Skill *s = &skills[hero][msel];
        if (level < s->lv) { cat(log1, "SKILL LOCKED!"); log2[0] = 0; return; }
        if (pki < s->ki) { cat(log1, "NOT ENOUGH KI!"); log2[0] = 0; return; }
        pki -= s->ki;
        int dmg = atkv() * forms[hero][form].m / 100 * s->pw / 100;
        dmg = dmg * (85 + rnd(31)) / 100;
        if (dmg < 1) dmg = 1;
        ehp -= dmg;
        p = cat(log1, "YOU USED "); cat(p, s->n);
        p = cat(log2, "DAMAGE "); catn(p, dmg);
    }
    phase = 1;
}

static void enemy_act(void) {
    char *p;
    int dmg = eatk * (85 + rnd(31)) / 100;
    const char *nm = "ATTACK";
    if (rnd(100) < 20) { dmg = dmg * 17 / 10; nm = "BIG BLAST"; }
    if (guard) { dmg /= 2; guard = 0; }
    dmg = dmg * 100 / (100 + (forms[hero][form].m - 100) / 2);
    if (dmg < 1) dmg = 1;
    php -= dmg;
    p = cat(log1, ename); p = cat(p, " USED "); cat(p, nm);
    p = cat(log2, "DAMAGE "); catn(p, dmg);
    pki += 5; if (pki > maxki()) pki = maxki();
    if (form > 0) {
        int drain = 4 * form;
        if (pki < drain) { form = 0; cat(log2, "POWER FADED..."); }
        else pki -= drain;
    }
    phase = 2;
}

static void do_win(void) {
    char *p;
    int old = level;
    xp += expr;
    while (level < MAXLV && xp >= xpnext(level)) { xp -= xpnext(level); level++; }
    if (level >= MAXLV) xp = 0;
    if (!training && curidx == progress && progress < NCH) progress++;
    save();
    p = cat(log1, "VICTORY! XP "); catn(p, expr);
    if (level > old) {
        const char *un = 0;
        for (int i = 1; i < 4; i++) if (skills[hero][i].lv > old && skills[hero][i].lv <= level) un = skills[hero][i].n;
        for (int i = 1; i < 3; i++) if (forms[hero][i].lv > old && forms[hero][i].lv <= level) un = forms[hero][i].n;
        p = cat(log2, "LV "); p = catn(p, level);
        if (un) { p = cat(p, " UNLOCKED "); cat(p, un); } else cat(p, " LEVEL UP!");
    } else log2[0] = 0;
    phase = 3;
}

static void battle_input(int pr) {
    if (phase == 0) {
        if (pr & KEY_UP) msel = (msel + 4) % 5;
        if (pr & KEY_DOWN) msel = (msel + 1) % 5;
        if (pr & KEY_L) {
            int n = form + 1;
            if (n > 2 || forms[hero][n].lv > level) n = 0;
            form = n;
            char *p = cat(log1, "FORM: "); cat(p, forms[hero][form].n); log2[0] = 0;
        }
        if (pr & KEY_A) player_act();
    } else if (pr & KEY_A) {
        if (phase == 1) { if (ehp <= 0) do_win(); else enemy_act(); }
        else if (phase == 2) {
            if (php <= 0) { phase = 4; cat(log1, "YOU WERE DEFEATED..."); cat(log2, "TRAIN AND TRY AGAIN"); }
            else { phase = 0; log1[0] = 0; log2[0] = 0; }
        } else { state = ST_CHAP; csel = progress < NCH ? progress : NCH - 1; }
    }
}

/* ---------------- screens ---------------- */
static void draw_battle(void) {
    char b[40], *p;
    fill(0, 0, 240, 72, SKY); fill(0, 72, 240, 16, GROUND); fill(0, 88, 240, 72, DARK);
    text(8, 4, ename, WHITE, 1);
    bar(8, 14, 100, 6, ehp, emax, RED);
    p = cat(b, "HP "); p = catn(p, ehp > 0 ? ehp : 0); p = cat(p, "/"); catn(p, emax);
    text(8, 23, b, WHITE, 1);
    int k = curidx < 0 ? 0 : curidx;
    fighter(180, 34, curidx < 0 ? GRAY : RGB(16 + (k & 3) * 4, 5 + ((k * 3) & 15), 8 + ((k * 5) & 15)), SKIN, BLACK, 1);
    fighter(36, 34, hbody[hero], hskin[hero], form ? YELLOW : hhair[hero], form || hero < 3);

    p = cat(b, heroes[hero].name); p = cat(p, " LV "); catn(p, level);
    text(8, 88, b, WHITE, 1);
    text(8, 98, forms[hero][form].n, form ? YELLOW : GRAY, 1);
    p = cat(b, "HP "); p = catn(p, php > 0 ? php : 0); p = cat(p, "/"); catn(p, maxhp());
    text(8, 108, b, WHITE, 1); bar(8, 117, 96, 5, php, maxhp(), GREEN);
    p = cat(b, "KI "); p = catn(p, pki); p = cat(p, "/"); catn(p, maxki());
    text(8, 125, b, WHITE, 1); bar(8, 134, 96, 5, pki, maxki(), BLUE);

    for (int i = 0; i < 5; i++) {
        int y = 88 + i * 10;
        if (i == msel && phase == 0) text(116, y, ">", YELLOW, 1);
        if (i < 4) {
            const Skill *s = &skills[hero][i];
            if (level < s->lv) { p = cat(b, "LOCKED LV"); catn(p, s->lv); text(124, y, b, GRAY, 1); }
            else { p = cat(b, s->n); if (s->ki) { p = cat(p, " "); catn(p, s->ki); } text(124, y, b, pki >= s->ki ? WHITE : GRAY, 1); }
        } else text(124, y, "CHARGE KI", WHITE, 1);
    }
    text(8, 142, log1, WHITE, 1);
    text(8, 151, log2, YELLOW, 1);
}

static void draw_chap(void) {
    char b[40], *p;
    fill(0, 0, 240, 160, DARK);
    text(8, 4, progress >= NCH ? "CLEAR!" : "STORY", YELLOW, 1);
    text(120, 4, story[csel].saga, ORANGE, 1);
    for (int i = 0; i < NCH; i++) {
        int y = 16 + i * 10;
        if (i == csel) text(4, y, ">", YELLOW, 1);
        p = catn(b, i + 1); p = cat(p, ". "); cat(p, story[i].name);
        text(14, y, b, i < progress ? GREEN : (i == progress ? WHITE : GRAY), 1);
        if (i < progress) text(180, y, "DONE", GREEN, 1);
        else if (i > progress) text(180, y, "LOCKED", GRAY, 1);
    }
    text(8, 138, "A FIGHT  SELECT TRAIN", GRAY, 1);
    p = cat(b, heroes[hero].name); p = cat(p, " LV "); p = catn(p, level);
    if (level < MAXLV) { p = cat(p, " XP "); p = catn(p, xp); p = cat(p, "/"); catn(p, xpnext(level)); }
    else cat(p, " MAX");
    text(8, 148, b, WHITE, 1);
}

static void draw_select(void) {
    char b[40], *p;
    fill(0, 0, 240, 160, DARK);
    text(8, 6, "CHOOSE YOUR WARRIOR", YELLOW, 1);
    for (int i = 0; i < 5; i++) {
        if (i == hsel) text(12, 26 + i * 14, ">", YELLOW, 1);
        text(24, 26 + i * 14, heroes[i].name, i == hsel ? WHITE : GRAY, 1);
    }
    fighter(170, 60, hbody[hsel], hskin[hsel], hhair[hsel], hsel < 3);
    p = cat(b, "HP "); p = catn(p, heroes[hsel].hp); p = cat(p, "  ATK "); catn(p, heroes[hsel].atk);
    text(8, 104, b, WHITE, 1);
    p = cat(b, "ULTIMATE: "); cat(p, skills[hsel][3].n); text(8, 118, b, ORANGE, 1);
    p = cat(b, "FINAL FORM: "); cat(p, forms[hsel][2].n); text(8, 128, b, ORANGE, 1);
    text(8, 148, "A PICK   B BACK", GRAY, 1);
}

static void draw_title(void) {
    fill(0, 0, 240, 160, DARK);
    fill(0, 100, 240, 60, RGB(4, 8, 14));
    text(24, 30, "STAR LEGENDS", ORANGE, 2);
    text(40, 56, "SAGA EDITION", YELLOW, 1);
    if (hasSave) { text(64, 96, "A  CONTINUE", WHITE, 1); text(64, 110, "START  NEW GAME", WHITE, 1); }
    else text(64, 100, "PRESS A TO START", WHITE, 1);
}

static void draw(void) {
    if (state == ST_TITLE) draw_title();
    else if (state == ST_SELECT) draw_select();
    else if (state == ST_CHAP) draw_chap();
    else draw_battle();
}

/* ---------------- main ---------------- */
int main(void) {
    u16 prev = 0;
    REG_DISPCNT = 0x0403; /* mode 3 + BG2 */
    load();
    while (1) {
        while (REG_VCOUNT >= 160) {}
        while (REG_VCOUNT < 160) {}
        frame++;
        u16 k = (~REG_KEYS) & 0x3FF;
        int pr = k & ~prev;
        prev = k;
        if (pr) { dirty = 1; seed ^= (u32)frame * 2654435761u; }

        if (state == ST_TITLE) {
            if (pr & KEY_START) { hsel = 0; state = ST_SELECT; }
            else if (pr & KEY_A) {
                if (hasSave) { state = ST_CHAP; csel = progress < NCH ? progress : NCH - 1; }
                else { hsel = 0; state = ST_SELECT; }
            }
        } else if (state == ST_SELECT) {
            if (pr & KEY_UP) hsel = (hsel + 4) % 5;
            if (pr & KEY_DOWN) hsel = (hsel + 1) % 5;
            if (pr & KEY_B) state = ST_TITLE;
            if (pr & KEY_A) { hero = hsel; level = 1; xp = 0; progress = 0; save(); hasSave = 1; state = ST_CHAP; csel = 0; }
        } else if (state == ST_CHAP) {
            if (pr & KEY_UP) csel = (csel + NCH - 1) % NCH;
            if (pr & KEY_DOWN) csel = (csel + 1) % NCH;
            if (pr & KEY_B) state = ST_TITLE;
            if (pr & KEY_SELECT) start_battle(-1);
            else if ((pr & KEY_A) && csel <= progress) start_battle(csel);
        } else {
            battle_input(pr);
        }

        if (dirty) { draw(); dirty = 0; }
    }
    return 0;
}
