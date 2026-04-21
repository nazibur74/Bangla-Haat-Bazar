#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

const int WIN_W = 1280;
const int WIN_H = 680;

// ─── Global State ─────────────────────────────────────────────────
float gTime = 0.f;
float gSpeed = 1.f;
bool  gPaused = false;
bool  gRain = false;
bool  gAutoCycle = true;
float gDayPhase = 0.5f;
float lastBoatX = 0.f;

float rickshawX = -220.f;
float bullockX = -500.f;
float cloudX[3] = { 60.f, 460.f, 840.f };
float birdX[5] = { 80.f, 290.f, 530.f, 760.f, 1020.f };
float birdBaseY[5] = { 570.f, 590.f, 578.f, 562.f, 584.f };
float sunAngle = 0.f;
float wheelAngle = 0.f;
float rickLeg = 0.f;
float flagWave = 0.f;
float rainDrop[200][3];
float fireflyX[20], fireflyY[20], fireflyPhase[20];
float fireflyBaseX[20], fireflyBaseY[20];
float starPhase = 0.f;
float shootX = -100.f, shootY = 600.f;
bool  shootActive = false;
float stringLightPhase = 0.f;
float lampFlicker = 0.f;
float fogDensity = 0.f;
float gWindStrength = 0.f;

// ─── Vehicles ─────────────────────────────────────────────────────
float riverBoatX = -100.0f;
float riverBoatSpeed = 1.0f;
float shipX = -300.0f;
float pirateX = -300.0f;

// ─── Football Scene ───────────────────────────────────────────────
float ballX = 500.f, ballY = 420.f;
float ballVX = 2.2f, ballVY = 0.f;
float ballSpin = 0.f;
bool  ballKicked = false;
float ballKickTimer = 0.f;

struct FootballKid {
    float x, y;
    float runPhase;
    float runSpeed;
    float targetX;
    bool  kicking;
    float kickTimer;
    float r, g, b;
};
const int NUM_FKIDS = 10;
FootballKid fkids[NUM_FKIDS];

void initFootballKids() {
    float shirts[NUM_FKIDS][3] = {
        {0.90f,0.15f,0.15f}, {0.15f,0.40f,0.90f}, {0.10f,0.70f,0.20f},
        {0.90f,0.78f,0.08f}, {0.70f,0.10f,0.70f}, {0.20f,0.80f,0.80f},
        {0.95f,0.50f,0.20f}, {0.50f,0.30f,0.90f}, {0.30f,0.90f,0.40f},
        {0.85f,0.20f,0.60f}
    };
    float startX[NUM_FKIDS] = { 380.f,420.f,460.f,500.f,540.f,580.f,620.f,660.f,700.f,740.f };
    float startY[NUM_FKIDS] = { 380.f,400.f,420.f,390.f,410.f,430.f,395.f,415.f,405.f,425.f };
    for (int i = 0; i < NUM_FKIDS; i++) {
        fkids[i].x = startX[i];
        fkids[i].y = startY[i];
        fkids[i].runPhase = i * 1.2f;
        fkids[i].runSpeed = 1.2f + i * 0.15f;
        fkids[i].targetX = startX[i] + 30.f;
        fkids[i].kicking = false;
        fkids[i].kickTimer = 0.f;
        fkids[i].r = shirts[i][0];
        fkids[i].g = shirts[i][1];
        fkids[i].b = shirts[i][2];
    }
}

// ─── Game Mode ────────────────────────────────────────────────────
enum GameState { GAME_IDLE, GAME_ACTIVE, GAME_WIN, GAME_OVER };
GameState gGameState = GAME_IDLE;
float gGameTimer = 0.f;
const float GAME_TIME_LIMIT = 20.f;

// Arrow key state for manual dog control
bool dogMoveUp = false;
bool dogMoveDown = false;
bool dogMoveLeft = false;
bool dogMoveRight = false;

// Thief
float thiefX = 650.f, thiefY = 220.f;
bool  thiefAtShop = false;
float thiefPhase = 0.f;
int   thiefTargetShop = 3;

// Dog
float dogX = 400.f, dogY = 195.f;
bool  dogBarking = false;
float dogBarkTimer = 0.f;
float dogLegPhase = 0.f;

// Watchman
float watchmanX = 200.f, watchmanY = 200.f;
bool  watchmanAlerted = false;
float watchmanLeg = 0.f;

float gameResultTimer = 0.f;

// Shop positions the thief moves between (index 5 is the escape point, set at runtime)
float shopTargetX[] = { 80.f, 250.f, 470.f, 700.f, 950.f, 1330.f };
float shopTargetY[] = { 285.f, 290.f, 285.f, 285.f, 285.f, 200.f };

// Original escape position — restored each time game starts
const float ESCAPE_X = 1330.f;
const float ESCAPE_Y = 200.f;

// ══════════════════════════════════════════════════════════════════
//  Day/Night helpers
// ══════════════════════════════════════════════════════════════════
float dayLight() {
    float p = gDayPhase;
    if (p < 0.25f) return p / 0.25f * 0.15f;
    else if (p < 0.5f)  return 0.15f + (p - 0.25f) / 0.25f * 0.85f;
    else if (p < 0.75f) return 1.f - (p - 0.5f) / 0.25f * 0.85f;
    else                return 0.15f - (p - 0.75f) / 0.25f * 0.15f;
}
bool isNight() { return dayLight() < 0.35f; }
bool isDusk() { return gDayPhase > 0.68f && gDayPhase < 0.85f; }
bool isDawn() { return gDayPhase > 0.18f && gDayPhase < 0.32f; }
bool isDeepNight() { return gDayPhase > 0.85f || gDayPhase < 0.10f; }
bool isDayTime() { return gDayPhase >= 0.35f && gDayPhase <= 0.65f; }

// Sky horizon colour used by river and ground blending
void getSkyBottomColor(float& r, float& g, float& b) {
    float p = gDayPhase;
    if (p < 0.25f) {
        float t = p / 0.25f;
        r = 0.05f + t * 0.60f; g = 0.05f + t * 0.45f; b = 0.25f + t * 0.55f;
    }
    else if (p < 0.5f) {
        float t = (p - 0.25f) / 0.25f;
        r = 0.65f + t * (0.55f - 0.65f); g = 0.50f + t * (0.82f - 0.50f); b = 0.72f + t * (1.00f - 0.72f);
    }
    else if (p < 0.75f) {
        float t = (p - 0.5f) / 0.25f;
        r = 0.55f + t * (0.90f - 0.55f); g = 0.82f + t * (0.50f - 0.82f); b = 1.00f + t * (0.22f - 1.00f);
    }
    else {
        float t = (p - 0.75f) / 0.25f;
        r = 0.90f + t * (0.05f - 0.90f); g = 0.50f + t * (0.05f - 0.50f); b = 0.22f + t * (0.25f - 0.22f);
    }
}

// ══════════════════════════════════════════════════════════════════
//  ALGORITHM 1: DDA Line
// ══════════════════════════════════════════════════════════════════
void ddaLine(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1, dy = y2 - y1;
    float steps = (fabsf(dx) >= fabsf(dy)) ? fabsf(dx) : fabsf(dy);
    if (steps == 0) { glBegin(GL_POINTS); glVertex2f(x1, y1); glEnd(); return; }
    float xi = dx / steps, yi = dy / steps, x = x1, y = y1;
    glBegin(GL_POINTS);
    for (int i = 0; i <= (int)steps; i++) { glVertex2f(roundf(x), roundf(y)); x += xi; y += yi; }
    glEnd();
}

// ══════════════════════════════════════════════════════════════════
//  ALGORITHM 2: Bresenham Line
// ══════════════════════════════════════════════════════════════════
void bresenhamLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1, sy = (y1 < y2) ? 1 : -1, err = dx - dy;
    glBegin(GL_POINTS);
    while (true) {
        glVertex2f((float)x1, (float)y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
    glEnd();
}

// ══════════════════════════════════════════════════════════════════
//  ALGORITHM 3: Midpoint Circle
// ══════════════════════════════════════════════════════════════════
void midpointCircle(int cx, int cy, int r) {
    if (r <= 0) return;
    int x = 0, y = r, p = 1 - r;
    glBegin(GL_POINTS);
    while (x <= y) {
        glVertex2f(cx + x, cy + y); glVertex2f(cx - x, cy + y);
        glVertex2f(cx + x, cy - y); glVertex2f(cx - x, cy - y);
        glVertex2f(cx + y, cy + x); glVertex2f(cx - y, cy + x);
        glVertex2f(cx + y, cy - x); glVertex2f(cx - y, cy - x);
        x++;
        if (p < 0) p += 2 * x + 1; else { y--; p += 2 * (x - y) + 1; }
    }
    glEnd();
}

// ─── Transformation Helpers ───────────────────────────────────────
// Each applies a custom matrix via glMultMatrixf for manual 2D transforms
void applyTranslation(float tx, float ty) {
    float m[] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, tx,ty,0,1 };
    glMultMatrixf(m);
}
void applyRotation(float d) {
    float r = d * (float)M_PI / 180, c = cosf(r), s = sinf(r);
    float m[] = { c,s,0,0, -s,c,0,0, 0,0,1,0, 0,0,0,1 };
    glMultMatrixf(m);
}
void applyScale(float sx, float sy) {
    float m[] = { sx,0,0,0, 0,sy,0,0, 0,0,1,0, 0,0,0,1 };
    glMultMatrixf(m);
}
void applyReflectionY() {
    float m[] = { 1,0,0,0, 0,-1,0,0, 0,0,1,0, 0,0,0,1 };
    glMultMatrixf(m);
}
void applyShearX(float sh) {
    float m[] = { 1,0,0,0, sh,1,0,0, 0,0,1,0, 0,0,0,1 };
    glMultMatrixf(m);
}

// ─── GL Draw Helpers ──────────────────────────────────────────────
void setColor(float r, float g, float b) { glColor3f(r, g, b); }
void setColor4(float r, float g, float b, float a) { glColor4f(r, g, b, a); }
void fillRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}
void fillCircle(float cx, float cy, float r, int s = 48) {
    glBegin(GL_POLYGON);
    for (int i = 0;i < s;i++) { float a = 2 * M_PI * i / s; glVertex2f(cx + r * cosf(a), cy + r * sinf(a)); }
    glEnd();
}
void fillEllipse(float cx, float cy, float rx, float ry, int s = 36) {
    glBegin(GL_POLYGON);
    for (int i = 0;i < s;i++) { float a = 2 * M_PI * i / s; glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a)); }
    glEnd();
}
void fillTri(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES); glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3); glEnd();
}
void thickLine(float x1, float y1, float x2, float y2, float w) {
    glLineWidth(w); glBegin(GL_LINES); glVertex2f(x1, y1); glVertex2f(x2, y2); glEnd(); glLineWidth(1);
}
void drawText(float x, float y, const char* s, void* f = GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2f(x, y); for (const char* c = s;*c;c++) glutBitmapCharacter(f, *c);
}

// ══════════════════════════════════════════════════════════════════
//  SKY — gradient changes colour through dawn/day/dusk/night cycle
// ══════════════════════════════════════════════════════════════════
void drawSky() {
    float p = gDayPhase;
    float r1, g1, b1, r2, g2, b2;
    if (p < 0.25f) {
        float t = p / 0.25f;
        r1 = 0.02f + t * 0.55f; g1 = 0.02f + t * 0.28f; b1 = 0.18f + t * 0.50f;
        r2 = 0.05f + t * 0.60f; g2 = 0.05f + t * 0.45f; b2 = 0.25f + t * 0.55f;
    }
    else if (p < 0.5f) {
        float t = (p - 0.25f) / 0.25f;
        r1 = 0.57f + t * (0.24f - 0.57f); g1 = 0.30f + t * (0.55f - 0.30f); b1 = 0.68f + t * (0.90f - 0.68f);
        r2 = 0.65f + t * (0.55f - 0.65f); g2 = 0.50f + t * (0.82f - 0.50f); b2 = 0.72f + t * (1.00f - 0.72f);
    }
    else if (p < 0.75f) {
        float t = (p - 0.5f) / 0.25f;
        r1 = 0.24f + t * (0.70f - 0.24f); g1 = 0.55f + t * (0.32f - 0.55f); b1 = 0.90f + t * (0.18f - 0.90f);
        r2 = 0.55f + t * (0.90f - 0.55f); g2 = 0.82f + t * (0.50f - 0.82f); b2 = 1.00f + t * (0.22f - 1.00f);
    }
    else {
        float t = (p - 0.75f) / 0.25f;
        r1 = 0.70f + t * (0.02f - 0.70f); g1 = 0.32f + t * (0.02f - 0.32f); b1 = 0.18f * (1.f - t);
        r2 = 0.90f + t * (0.05f - 0.90f); g2 = 0.50f + t * (0.05f - 0.50f); b2 = 0.22f + t * (0.25f - 0.22f);
    }
    glBegin(GL_QUADS);
    glColor3f(r1, g1, b1); glVertex2f(0, WIN_H);   glVertex2f(WIN_W, WIN_H);
    glColor3f(r2, g2, b2); glVertex2f(WIN_W, 355);  glVertex2f(0, 355);
    glEnd();

    // Warm horizon glow during dawn/dusk
    if (isDawn() || isDusk()) {
        float strength = isDawn()
            ? (gDayPhase - 0.18f) / 0.14f
            : 1.f - (gDayPhase - 0.68f) / 0.17f;
        if (strength < 0) strength = 0; if (strength > 1) strength = 1;
        glBegin(GL_QUADS);
        glColor4f(1.f, 0.45f, 0.05f, 0.35f * strength);
        glVertex2f(0, 355); glVertex2f(WIN_W, 355);
        glColor4f(1.f, 0.62f, 0.10f, 0.0f);
        glVertex2f(WIN_W, 420); glVertex2f(0, 420);
        glEnd();
    }
}

// ══════════════════════════════════════════════════════════════════
//  STARS — twinkle via sine wave on each star's phase offset
// ══════════════════════════════════════════════════════════════════
void drawStars() {
    if (dayLight() > 0.5f) return;
    float alpha = 1.f - dayLight() / 0.5f;
    static float sx[60], sy[60], sphase[60];
    static bool init = false;
    if (!init) {
        for (int i = 0;i < 60;i++) {
            sx[i] = (float)((i * 157 + 73) % WIN_W);
            sy[i] = 450.f + (float)((i * 113 + 29) % 220);
            sphase[i] = (float)i * 0.37f;
        }
        init = true;
    }
    glPointSize(2.f);
    for (int i = 0;i < 60;i++) {
        float twinkle = 0.5f + 0.5f * sinf(starPhase + sphase[i]);
        glColor4f(1, 1, 0.88f, alpha * twinkle);
        midpointCircle((int)sx[i], (int)sy[i], 1);
    }
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  MOON — crescent effect by overlapping a dark circle on the disc
// ══════════════════════════════════════════════════════════════════
void drawMoon(float cx, float cy) {
    if (dayLight() > 0.45f) return;
    float alpha = 1.f - dayLight() / 0.45f;
    glColor4f(0.96f, 0.96f, 0.82f, alpha);
    fillCircle(cx, cy, 22);
    glColor4f(0.12f, 0.14f, 0.28f, alpha * 0.92f);
    fillCircle(cx + 8, cy + 2, 17);
    glColor4f(0.88f, 0.88f, 0.72f, alpha * 0.20f);
    glPointSize(2.f);
    midpointCircle((int)cx, (int)cy, 28);
    midpointCircle((int)cx, (int)cy, 30);
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  SHOOTING STAR — only visible at night
// ══════════════════════════════════════════════════════════════════
void drawShootingStar() {
    if (!shootActive || dayLight() > 0.35f) return;
    glColor4f(1, 1, 0.8f, 0.9f);
    glPointSize(3.f);
    ddaLine(shootX, shootY, shootX - 60, shootY - 30);
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  FIREFLIES — drift gently, only at night (not deep night / rain)
// ══════════════════════════════════════════════════════════════════
void drawFireflies() {
    if (!isNight() || gRain || isDeepNight()) return;
    for (int i = 0;i < 20;i++) {
        float glow = 0.5f + 0.5f * sinf(fireflyPhase[i]);
        glColor4f(0.8f, 1.f, 0.3f, glow * 0.8f);
        glPointSize(3.f);
        midpointCircle((int)fireflyX[i], (int)fireflyY[i], 2);
        glPointSize(1.f);
    }
}

// ══════════════════════════════════════════════════════════════════
//  OIL LAMP — shear-animated flame, glow halo at night
// ══════════════════════════════════════════════════════════════════
void drawOilLamp(float x, float y) {
    setColor(0.65f, 0.42f, 0.12f);
    fillEllipse(x, y, 12, 5);
    fillRect(x - 5, y, 10, 8);
    fillEllipse(x, y + 8, 8, 4);

    glPushMatrix();
    applyTranslation(x, y + 12);
    applyShearX(0.3f * sinf(lampFlicker * 2.f));  // flame flickers sideways
    setColor(0.96f, 0.60f, 0.06f); fillEllipse(0, 4, 5, 9);
    setColor(1.f, 0.92f, 0.30f);   fillEllipse(0, 5, 3, 6);
    setColor(1.f, 1.f, 0.85f);     fillEllipse(0, 6, 1.5f, 3);
    glPopMatrix();

    if (isNight() || isDusk()) {
        glColor4f(1.f, 0.7f, 0.2f, 0.12f + 0.08f * sinf(lampFlicker));
        fillCircle(x, y + 16, 28);
    }
}

void drawNightLanterns() {
    if (!isDeepNight()) return;
    drawOilLamp(200, 350);
    drawOilLamp(500, 360);
    drawOilLamp(900, 355);
    drawOilLamp(1150, 345);
}

// ══════════════════════════════════════════════════════════════════
//  STRING LIGHTS — coloured bulbs along catenary curve, night only
// ══════════════════════════════════════════════════════════════════
void drawStringLights() {
    if (dayLight() > 0.5f) return;
    float alpha = 1.f - dayLight() / 0.5f;
    float bulbColors[6][3] = {
        {1,0.2f,0.2f},{0.2f,0.5f,1},{1,0.9f,0.1f},
        {0.2f,1,0.4f},{1,0.3f,0.9f},{0.3f,0.9f,1}
    };
    glColor4f(0.3f, 0.3f, 0.3f, alpha);
    glPointSize(1.5f);
    for (int seg = 0;seg < 5;seg++) {
        float x1 = 5 + seg * 240.f, x2 = x1 + 240;
        for (int i = 0;i < 20;i++) {
            float t1 = i / 20.f, t2 = (i + 1) / 20.f;
            float ys1 = 356 - (10 * sinf((float)M_PI * t1));
            float ys2 = 356 - (10 * sinf((float)M_PI * t2));
            ddaLine(x1 + (x2 - x1) * t1, ys1, x1 + (x2 - x1) * t2, ys2);
        }
        for (int b = 0;b < 8;b++) {
            float t = (b + 1) / 9.f;
            float bx = x1 + (x2 - x1) * t;
            float by = 356 - (10 * sinf((float)M_PI * t));
            int ci = (seg * 8 + b) % 6;
            float flicker = 0.7f + 0.3f * sinf(stringLightPhase + b * 1.3f + seg * 2.1f);
            glColor4f(bulbColors[ci][0], bulbColors[ci][1], bulbColors[ci][2], alpha * flicker);
            fillCircle(bx, by - 4, 4);
            glColor4f(bulbColors[ci][0], bulbColors[ci][1], bulbColors[ci][2], alpha * 0.15f * flicker);
            fillCircle(bx, by - 4, 10);
        }
    }
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  POND — ripple rings, lily pads, reflected tree
// ══════════════════════════════════════════════════════════════════
void drawPond() {
    float px = 870, py = 382, pw = 260, ph = 38;
    float dl = dayLight();
    float wr = 0.15f + dl * 0.10f, wg = 0.28f + dl * 0.18f, wb = 0.45f + dl * 0.30f;

    setColor(wr, wg, wb);
    fillEllipse(px + pw / 2, py + ph / 2, pw / 2, ph / 2);

    setColor(wr + 0.08f, wg + 0.10f, wb + 0.12f);
    glPointSize(1.f);
    for (int i = 0;i < 4;i++) {
        float wy = py + 8 + i * 8 + sinf(gTime * 1.5f + i) * 2;
        ddaLine(px + 20, wy, px + pw - 20, wy + 2 * sinf(gTime + i));
    }

    glBegin(GL_QUADS);
    glColor4f(wr + 0.05f, wg + 0.08f, wb + 0.15f, 0.5f);
    glVertex2f(px + 10, py); glVertex2f(px + pw - 10, py);
    glColor4f(wr, wg, wb, 0.05f);
    glVertex2f(px + pw - 10, py + ph); glVertex2f(px + 10, py + ph);
    glEnd();

    // Reflected tree (flipped via applyReflectionY)
    glPushMatrix();
    applyTranslation(px + 180, py);
    applyReflectionY();
    applyScale(0.5f, 0.38f);
    setColor(0.13f * (dl + 0.15f), 0.47f * (dl + 0.1f), 0.10f * (dl + 0.15f));
    fillTri(-36, 0, 36, 0, 0, 68);
    setColor(0.17f * (dl + 0.12f), 0.53f * (dl + 0.1f), 0.13f * (dl + 0.1f));
    fillTri(-29, 33, 29, 33, 0, 98);
    setColor(0.38f * dl, 0.22f * dl, 0.07f * dl);
    fillRect(-5, 0, 10, 52);
    glPopMatrix();

    setColor(0.20f * dl, 0.55f * dl, 0.16f * dl);
    fillEllipse(px + 50, py + 22, 12, 5);
    fillEllipse(px + 180, py + 16, 10, 4);
    fillEllipse(px + 230, py + 28, 9, 4);
    setColor(0.95f * dl, 0.50f * dl, 0.60f * dl);
    fillCircle(px + 50, py + 22, 4);

    // Ripple rings using midpoint circle
    setColor(wr + 0.04f, wg + 0.06f, wb + 0.08f);
    glPointSize(1.5f);
    int rr = (int)(2 + 3 * fabsf(sinf(gTime * 0.8f)));
    midpointCircle((int)(px + 130), (int)(py + 18), rr);
    midpointCircle((int)(px + 130), (int)(py + 18), rr + 4);
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  BOAT — bobs, carries a fisherman; invisible at night
// ══════════════════════════════════════════════════════════════════
void drawBoat(float bPhase, float baseX, float y) {
    float x;
    if (isNight()) {
        x = lastBoatX;  // freeze position at night
    }
    else {
        x = baseX + 60.f * sinf(bPhase * 0.4f);
        lastBoatX = x;
    }
    glPushMatrix();
    applyTranslation(x, y);
    applyTranslation(0, sinf(gTime * 1.2f) * 2.f);  // gentle bob

    setColor(0.48f, 0.28f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(-28, 0); glVertex2f(28, 0); glVertex2f(22, -12); glVertex2f(-22, -12);
    glEnd();
    setColor(0.38f, 0.20f, 0.06f); fillRect(-20, -10, 40, 8);
    setColor(0.50f, 0.32f, 0.10f);
    glPointSize(2.5f); ddaLine(0, 0, 0, 32); glPointSize(1.f);
    setColor(0.92f, 0.88f, 0.78f); fillTri(0, 32, 22, 12, 0, 8);

    // Fisherman (only visible during day)
    if (!isNight()) {
        setColor(0.22f, 0.44f, 0.62f); fillRect(-8, -10, 10, 12);
        setColor(0.70f, 0.52f, 0.36f); fillCircle(-3, 2, 6);
        setColor(0.40f, 0.24f, 0.08f);
        glPointSize(1.5f);
        ddaLine(-3, -2, 20, -14);
        setColor(0.75f, 0.75f, 0.75f);
        ddaLine(20, -14, 22, -8);
        glPointSize(1.f);
    }
    glPopMatrix();
}

// ══════════════════════════════════════════════════════════════════
//  MOSQUE — domes, minarets, arched windows
// ══════════════════════════════════════════════════════════════════
void drawMosque(float x, float y) {
    float dl = dayLight() * 0.55f + 0.05f;
    glPushMatrix();
    applyTranslation(x, y);
    setColor(dl * 0.72f, dl * 0.68f, dl * 0.62f); fillRect(-50, 0, 100, 58);
    setColor(dl * 0.80f, dl * 0.76f, dl * 0.70f); fillCircle(0, 60, 38); fillRect(-38, 38, 76, 24);
    for (int m = -1;m <= 1;m += 2) {
        float mx = (float)m * 60.f;
        setColor(dl * 0.70f, dl * 0.66f, dl * 0.60f);
        fillRect(mx - 8, 0, 16, 72); fillCircle(mx, 72, 9);
        fillRect(mx - 2, 80, 4, 8);  fillCircle(mx, 88, 4);
        setColor(dl * 0.95f, dl * 0.82f, dl * 0.20f);
        glPointSize(2.f); ddaLine(mx, 88, mx, 96); glPointSize(1.f);
    }
    setColor(dl * 0.62f, dl * 0.58f, dl * 0.52f);
    for (int i = -2;i <= 2;i++) fillEllipse(i * 16.f, 32, 6, 10);
    glPopMatrix();
}

// ══════════════════════════════════════════════════════════════════
//  FOG — thickens at dawn/dusk
// ══════════════════════════════════════════════════════════════════
void drawFog() {
    if (fogDensity < 0.01f) return;
    float fogR = 0.78f, fogG = 0.72f, fogB = 0.68f;
    if (isDawn()) { fogR = 0.82f; fogG = 0.74f; fogB = 0.78f; }
    glColor4f(fogR, fogG, fogB, fogDensity * 0.35f); fillRect(0, 128, WIN_W, 120);
    glColor4f(fogR, fogG, fogB, fogDensity * 0.15f); fillRect(0, 248, WIN_W, 80);
}

// ══════════════════════════════════════════════════════════════════
//  RAIN
// ══════════════════════════════════════════════════════════════════
void drawRain() {
    if (!gRain) return;
    setColor(0.68f, 0.76f, 0.88f);
    glPointSize(1.5f);
    for (int i = 0;i < 200;i++) ddaLine(rainDrop[i][0], rainDrop[i][1], rainDrop[i][0] - 3, rainDrop[i][1] - 16);
    glPointSize(1.f);
    setColor(0.65f, 0.72f, 0.80f);
    for (int i = 0;i < 8;i++) {
        float px = 80 + i * 155.f;
        int sz = (int)(2 + 3 * fabsf(sinf(gTime * 4 + i)));
        midpointCircle((int)px, 130, sz);
    }
}

// ══════════════════════════════════════════════════════════════════
//  WHEEL — spoked with Bresenham lines; large variant has 10 spokes
// ══════════════════════════════════════════════════════════════════
void drawWheel(float cx, float cy, float r, float angle, bool large = false) {
    float dl = dayLight() + 0.2f; if (dl > 1) dl = 1;
    setColor(0.13f * dl, 0.13f * dl, 0.13f * dl); fillCircle(cx, cy, r);
    setColor(0.40f * dl, 0.40f * dl, 0.44f * dl); fillCircle(cx, cy, r - 4.f);
    int n = large ? 10 : 8;
    setColor(0.85f * dl, 0.85f * dl, 0.85f * dl);
    glPointSize(1.8f);
    for (int i = 0;i < n;i++) {
        float a = angle + i * (float)M_PI / n;
        bresenhamLine((int)cx, (int)cy, (int)(cx + (r - 5) * cosf(a)), (int)(cy + (r - 5) * sinf(a)));
    }
    glPointSize(1.f);
    setColor(0.56f * dl, 0.56f * dl, 0.60f * dl); fillCircle(cx, cy, 4.5f);
    setColor(0.23f * dl, 0.23f * dl, 0.26f * dl); midpointCircle((int)cx, (int)cy, 4);
    setColor(0.05f, 0.05f, 0.05f);
    glPointSize(2.f);
    midpointCircle((int)cx, (int)cy, (int)r);
    midpointCircle((int)cx, (int)cy, (int)(r - 1));
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  SUN — rotating rays via DDA, warm tint at dusk/dawn
// ══════════════════════════════════════════════════════════════════
void drawSun(float cx, float cy, float r) {
    if (isNight()) return;
    if (isDawn() || isDusk()) {
        glColor4f(1.f, 0.55f, 0.15f, 0.18f); fillCircle(cx, cy, r + 40);
        glColor4f(1.f, 0.65f, 0.20f, 0.12f); fillCircle(cx, cy, r + 25);
    }
    setColor(1.f, 0.93f, 0.26f);
    glPointSize(2.f);
    for (int i = 0;i < 12;i++) {
        float a = sunAngle + i * (float)M_PI / 6.f;
        ddaLine(cx + (r + 4) * cosf(a), cy + (r + 4) * sinf(a), cx + (r + 25) * cosf(a), cy + (r + 25) * sinf(a));
    }
    glPointSize(1.f);
    float sg = (isDusk() || isDawn()) ? 0.55f : 0.88f;
    float sb = (isDusk() || isDawn()) ? 0.10f : 0.10f;
    setColor(1.f, sg, sb); fillCircle(cx, cy, r);
    setColor(0.95f, sg * 0.75f, 0.06f);
    glPointSize(2.f);
    midpointCircle((int)cx, (int)cy, (int)r);
    midpointCircle((int)cx, (int)cy, (int)(r - 2));
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  CLOUD — colour shifts with time of day
// ══════════════════════════════════════════════════════════════════
void drawCloud(float cx, float cy) {
    float dl = dayLight();
    float cr = 0.97f, cg = 0.97f, cb = 0.97f;
    if (isDusk()) { cr = 1.f; cg = 0.72f + 0.25f * dl; cb = 0.55f + 0.42f * dl; }
    if (isDawn()) { cr = 1.f; cg = 0.82f + 0.15f * dl; cb = 0.72f + 0.25f * dl; }
    if (isNight()) { cr = 0.25f; cg = 0.28f; cb = 0.38f; }
    setColor(cr, cg, cb);
    fillCircle(cx, cy, 27);      fillCircle(cx + 32, cy + 11, 36);
    fillCircle(cx + 70, cy + 8, 27); fillCircle(cx + 94, cy + 3, 22);
    fillCircle(cx + 24, cy - 10, 20);fillCircle(cx + 60, cy - 14, 24);
    setColor(cr * 0.90f, cg * 0.90f, cb * 0.92f);
    fillEllipse(cx + 47, cy - 12, 55, 7);
}

void drawBird(float x, float baseY, float t) {
    if (isNight()) return;
    float dl = dayLight();
    setColor(0.12f * dl, 0.08f * dl, 0.06f * dl);
    float wy = sinf(t) * 8.f;
    float y = baseY + sinf(gTime * 0.5f) * 12.f;
    glLineWidth(2.f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x - 15, y + wy); glVertex2f(x, y); glVertex2f(x + 15, y + wy);
    glEnd();
    glLineWidth(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  RIVER — horizon-matched water colour with animated wave lines
// ══════════════════════════════════════════════════════════════════
void drawBottomRiver() {
    float r, g, b;
    getSkyBottomColor(r, g, b);
    setColor(r * 0.7f, g * 0.7f, b * 0.85f);
    fillRect(0, 0, WIN_W, 140);
    glLineWidth(2.0f);
    for (int i = 0;i < 6;i++) {
        float y = 25 + i * 18;
        for (int x = 0;x < WIN_W;x += 6) {
            float wave = sinf(gTime * 3.0f + x * 0.03f + i) * 5.0f;
            setColor4(0.8f, 0.8f, 0.8f, 0.35f);
            glBegin(GL_LINES); glVertex2f(x, y + wave); glVertex2f(x + 6, y + wave); glEnd();
        }
    }
    glLineWidth(1.0f);
}

// ══════════════════════════════════════════════════════════════════
//  GROUND
// ══════════════════════════════════════════════════════════════════
void drawGround() {
    float dl = dayLight() + 0.05f; if (dl > 1) dl = 1;
    setColor(0.34f * dl, 0.63f * dl, 0.18f * dl); fillRect(0, 370, WIN_W, 52);
    setColor(0.32f * dl, 0.60f * dl, 0.18f * dl); fillRect(0, 345, WIN_W, 28);
    setColor(0.72f * dl, 0.56f * dl, 0.33f * dl); fillRect(0, 128, WIN_W, 220);
    setColor(0.61f * dl, 0.47f * dl, 0.26f * dl);
    glPointSize(1.5f);
    ddaLine(0, 200, WIN_W, 206); ddaLine(0, 174, WIN_W, 178);
    glPointSize(1.f);
    setColor(0.65f * dl, 0.50f * dl, 0.28f * dl);
    for (int i = 0;i < 8;i++) fillEllipse(70 + i * 155.f, 218, 38, 7);
}

// ══════════════════════════════════════════════════════════════════
//  TREE — layered triangles with wind shear
// ══════════════════════════════════════════════════════════════════
void drawTree(float x, float y, float s) {
    float dl = dayLight() + 0.1f; if (dl > 1) dl = 1;
    float wind = gWindStrength * sinf(gTime * 1.2f + x * 0.01f) * 4.f;
    setColor(0.38f * dl, 0.22f * dl, 0.07f * dl); fillRect(x - 5 * s, y, 10 * s, 52 * s);
    glPushMatrix();
    applyTranslation(x, y + 52 * s);
    applyShearX(wind * 0.008f);
    setColor(0.13f * dl, 0.47f * dl, 0.10f * dl); fillTri(-36 * s, 0, 36 * s, 0, wind, 68 * s);
    setColor(0.17f * dl, 0.53f * dl, 0.13f * dl); fillTri(-29 * s, 33 * s, 29 * s, 33 * s, wind * 0.7f, 98 * s);
    setColor(0.21f * dl, 0.59f * dl, 0.16f * dl); fillTri(-21 * s, 63 * s, 21 * s, 63 * s, wind * 0.5f, 122 * s);
    glPopMatrix();
}

// ══════════════════════════════════════════════════════════════════
//  FOOTBALL SCENE — field markings, animated kids, bouncing ball
//  Field: x=350..710  y=366..416  (the green strip behind the bazar)
//  Visible only during day, hides at night, rain, game mode
// ══════════════════════════════════════════════════════════════════

void drawFootball(float cx, float cy, float r, float spin) {
    setColor(0.95f, 0.95f, 0.93f); fillCircle(cx, cy, r);
    setColor(0.08f, 0.08f, 0.08f);
    glPointSize(2.f); midpointCircle((int)cx, (int)cy, (int)r);
    for (int i = 0;i < 5;i++) {
        float a = spin + i * 2.f * (float)M_PI / 5.f;
        fillCircle(cx + (r * 0.52f) * cosf(a), cy + (r * 0.52f) * sinf(a), r * 0.28f);
    }
    fillCircle(cx, cy, r * 0.22f);
    glPointSize(1.f);
}

void drawFootballChild(float x, float y, float rS, float gS, float bS,
    float legPhase, bool kicking, float kickTimer) {
    float dl = dayLight() + 0.1f; if (dl > 1) dl = 1;
    glPushMatrix();
    applyTranslation(x, y);
    applyScale(0.55f, 0.55f);
    float la = kicking ? sinf(kickTimer * 8.f) * 28.f : sinf(legPhase) * 18.f;
    setColor(0.18f * dl, 0.18f * dl, 0.50f * dl);
    glBegin(GL_QUADS);
    glVertex2f(-6, 0); glVertex2f(-1, 0); glVertex2f(-1 + la * 0.25f, 28); glVertex2f(-6 + la * 0.1f, 28);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(1, 0); glVertex2f(6, 0); glVertex2f(6 - la * 0.25f, 28); glVertex2f(1 - la * 0.1f, 28);
    glEnd();
    if (kicking) {
        setColor(0.62f * dl, 0.42f * dl, 0.26f * dl);
        thickLine(6, 14, 6 + sinf(kickTimer * 8.f) * 20, 28, 3);
    }
    setColor(rS * dl, gS * dl, bS * dl); fillRect(-8, 26, 16, 22);
    setColor(0.72f * dl, 0.52f * dl, 0.36f * dl);
    thickLine(-8, 36, -16, 28, 3); thickLine(8, 36, 16, 28, 3);
    fillCircle(0, 50, 9);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(0, 54, 9, 4);
    setColor(0.10f * dl, 0.06f * dl, 0.02f * dl);
    fillEllipse(0, 59, 9, 4); fillRect(-7, 56, 14, 6);
    glPopMatrix();
}

void drawFootballField() {
    float fx = 350.f, fy = 366.f, fw = 360.f, fh = 50.f;
    float dl = dayLight() + 0.05f; if (dl > 1) dl = 1;
    setColor(0.28f * dl, 0.64f * dl, 0.16f * dl); fillRect(fx, fy, fw, fh);
    setColor(0.88f * dl, 0.88f * dl, 0.88f * dl);
    glPointSize(1.5f);
    ddaLine(fx + 5, fy + 3, fx + fw - 5, fy + 3);
    ddaLine(fx + 5, fy + fh - 4, fx + fw - 5, fy + fh - 4);
    ddaLine(fx + 5, fy + 3, fx + 5, fy + fh - 4);
    ddaLine(fx + fw - 5, fy + 3, fx + fw - 5, fy + fh - 4);
    ddaLine(fx + fw / 2, fy + 3, fx + fw / 2, fy + fh - 4);
    midpointCircle((int)(fx + fw / 2), (int)(fy + fh / 2), 14);
    ddaLine(fx + 5, fy + 14, fx + 32, fy + 14);
    ddaLine(fx + 32, fy + 14, fx + 32, fy + fh - 15);
    ddaLine(fx + 32, fy + fh - 15, fx + 5, fy + fh - 15);
    ddaLine(fx + fw - 5, fy + 14, fx + fw - 32, fy + 14);
    ddaLine(fx + fw - 32, fy + 14, fx + fw - 32, fy + fh - 15);
    ddaLine(fx + fw - 32, fy + fh - 15, fx + fw - 5, fy + fh - 15);
    glPointSize(1.f);
    // Goal posts
    setColor(0.95f * dl, 0.95f * dl, 0.90f * dl);
    glPointSize(3.f);
    bresenhamLine((int)(fx + 4), (int)(fy + 16), (int)(fx + 4), (int)(fy + fh - 17));
    bresenhamLine((int)(fx + 4), (int)(fy + 16), (int)(fx + 14), (int)(fy + 16));
    bresenhamLine((int)(fx + 4), (int)(fy + fh - 17), (int)(fx + 14), (int)(fy + fh - 17));
    bresenhamLine((int)(fx + fw - 4), (int)(fy + 16), (int)(fx + fw - 4), (int)(fy + fh - 17));
    bresenhamLine((int)(fx + fw - 4), (int)(fy + 16), (int)(fx + fw - 14), (int)(fy + 16));
    bresenhamLine((int)(fx + fw - 4), (int)(fy + fh - 17), (int)(fx + fw - 14), (int)(fy + fh - 17));
    glPointSize(1.f);
}

void drawFootballScene() {
    drawFootballField();
    if (!isDayTime() || gRain || gGameState != GAME_IDLE) return;
    drawFootball(ballX, ballY, 7.f, ballSpin);
    for (int i = 0;i < NUM_FKIDS;i++)
        drawFootballChild(fkids[i].x, fkids[i].y, fkids[i].r, fkids[i].g, fkids[i].b,
            fkids[i].runPhase, fkids[i].kicking, fkids[i].kickTimer);
    float dl = dayLight();
    setColor(0.10f * dl, 0.45f * dl, 0.10f * dl);
    drawText(700, 357, "Bachhader Maidaan", GLUT_BITMAP_HELVETICA_10);
}

void updateFootballScene(float dt) {
    if (!isDayTime() || gRain || gGameState != GAME_IDLE) return;
    ballX += ballVX * gSpeed;
    ballSpin += (ballVX > 0 ? 0.08f : -0.08f) * gSpeed;
    if (ballX < 362.f || ballX > 708.f) { ballVX = -ballVX; ballKicked = false; }

    ballVY -= 0.3f * gSpeed;
    ballY += ballVY * gSpeed;
    if (ballY < 378.f) { ballY = 378.f; ballVY = fabsf(ballVY) * 0.5f; }
    if (ballVY < 0.2f && ballY <= 378.5f) ballVY = 0.f;

    for (int i = 0;i < NUM_FKIDS;i++) {
        FootballKid& k = fkids[i];
        if (k.kicking) {
            k.kickTimer += dt * gSpeed;
            if (k.kickTimer > 0.5f) { k.kicking = false; k.kickTimer = 0.f; }
        }
        float dx = ballX - k.x, dy = (ballY - 8) - k.y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (!k.kicking && dist > 28.f) {
            float spd = k.runSpeed * dt * gSpeed * 60.f * 0.5f;
            k.x += (dx / dist) * spd;
            k.y += (dy / dist) * spd * 0.3f;
            k.runPhase += 0.15f * gSpeed;
            if (k.x < 365.f) k.x = 365.f; if (k.x > 705.f) k.x = 705.f;
            if (k.y < 370.f) k.y = 370.f; if (k.y > 410.f) k.y = 410.f;
        }
        if (!k.kicking && !ballKicked && dist < 22.f) {
            k.kicking = true; k.kickTimer = 0.f;
            ballKicked = true; ballKickTimer = 1.5f;
            float angle = atan2f(dy, dx) + ((float)(rand() % 60 - 30)) * 0.02f;
            float power = 3.5f + (float)(rand() % 20) * 0.15f;
            ballVX = cosf(angle) * power;
            ballVY = sinf(angle) * power * 0.3f + 2.0f;
        }
    }
    if (ballKicked) { ballKickTimer -= dt * gSpeed; if (ballKickTimer <= 0.f) ballKicked = false; }
}

// ══════════════════════════════════════════════════════════════════
//  STALL — canopy with zigzag fringe, wooden posts, sign board
// ══════════════════════════════════════════════════════════════════
void buildStall(float x, float y, float w, float h,
    float rR, float rG, float rB,
    float wR, float wG, float wB,
    const char* sign, float sR, float sG, float sB) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(wR * dl, wG * dl, wB * dl); fillRect(x, y, w, h);
    setColor(wR * 0.88f * dl, wG * 0.88f * dl, wB * 0.88f * dl);
    for (int i = 1;i < 4;i++) fillRect(x, y + i * (h / 4), w, 2);
    setColor(rR * dl, rG * dl, rB * dl);
    glBegin(GL_QUADS);
    glVertex2f(x - 14, y + h); glVertex2f(x + w + 14, y + h);
    glVertex2f(x + w + 24, y + h + 34); glVertex2f(x - 24, y + h + 34);
    glEnd();
    setColor(rR * dl * 0.82f, rG * dl * 0.82f, rB * dl * 0.82f);
    for (int i = 0;i < (int)(w + 48) / 14;i++)
        fillTri(x - 24 + i * 14, y + h + 34, x - 24 + i * 14 + 14, y + h + 34, x - 17 + i * 14, y + h + 26);
    setColor(rR * 0.70f * dl, rG * 0.70f * dl, rB * 0.70f * dl);
    fillRect(x - 24, y + h + 30, w + 48, 6);
    setColor(0.34f * dl, 0.18f * dl, 0.05f * dl);
    glPointSize(5.f);
    bresenhamLine((int)(x + 5), (int)y, (int)(x + 5), (int)(y + h));
    bresenhamLine((int)(x + w - 6), (int)y, (int)(x + w - 6), (int)(y + h));
    glPointSize(1.f);
    setColor(sR * dl, sG * dl, sB * dl); fillRect(x + 4, y + h - 2, w - 8, 20);
    setColor(1, 1, 1);
    bresenhamLine((int)(x + 4), (int)(y + h - 2), (int)(x + w - 4), (int)(y + h - 2));
    bresenhamLine((int)(x + 4), (int)(y + h + 18), (int)(x + w - 4), (int)(y + h + 18));
    drawText(x + 8, y + h + 5, sign, GLUT_BITMAP_HELVETICA_10);
    if ((isNight() || isDusk()) && !gRain) drawOilLamp(x + w / 2, y + h + 34);
}

// ─── Stall product drawings ───────────────────────────────────────
void drawVegetables(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.56f * dl, 0.36f * dl, 0.12f * dl);
    glBegin(GL_QUADS);
    glVertex2f(x, y - 9); glVertex2f(x + 78, y - 9); glVertex2f(x + 73, y + 2); glVertex2f(x + 5, y + 2);
    glEnd();
    setColor(0.88f * dl, 0.16f * dl, 0.08f * dl);
    for (int i = 0;i < 5;i++) fillCircle(x + 8 + i * 14, y + 9, 5);
    setColor(0.12f * dl, 0.65f * dl, 0.16f * dl);
    for (int i = 0;i < 4;i++) fillEllipse(x + 4 + i * 16, y + 22, 8, 4);
    setColor(0.90f * dl, 0.50f * dl, 0.06f * dl); fillEllipse(x + 60, y + 12, 12, 9);
    setColor(0.24f * dl, 0.52f * dl, 0.08f * dl); fillRect(x + 63, y + 20, 3, 8);
    setColor(0.50f * dl, 0.10f * dl, 0.55f * dl); fillEllipse(x + 20, y + 12, 6, 9);
    setColor(0.24f * dl, 0.52f * dl, 0.08f * dl); fillRect(x + 22, y + 20, 3, 5);
    setColor(0.95f * dl, 0.94f * dl, 0.86f * dl); fillCircle(x + 40, y + 12, 7);
    setColor(0.24f * dl, 0.52f * dl, 0.08f * dl); fillRect(x + 37, y + 5, 6, 5);
}
void drawFruits(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.58f * dl, 0.36f * dl, 0.12f * dl);
    glBegin(GL_QUADS);
    glVertex2f(x, y - 8); glVertex2f(x + 80, y - 8); glVertex2f(x + 75, y + 2); glVertex2f(x + 5, y + 2);
    glEnd();
    setColor(0.95f * dl, 0.72f * dl, 0.05f * dl);
    for (int i = 0;i < 4;i++) fillEllipse(x + 10 + i * 18, y + 10, 8, 10);
    setColor(0.95f * dl, 0.90f * dl, 0.10f * dl);
    for (int i = 0;i < 5;i++) {
        float a = i * 0.3f;
        glBegin(GL_POLYGON);
        glVertex2f(x + 62 + 8 * cosf(a), y + 8 + 12 * sinf(a));
        glVertex2f(x + 68 + 8 * cosf(a + 0.4f), y + 10 + 12 * sinf(a + 0.4f));
        glVertex2f(x + 66, y + 22);
        glEnd();
    }
    setColor(0.50f * dl, 0.82f * dl, 0.30f * dl);
    fillCircle(x + 32, y + 14, 6); fillCircle(x + 48, y + 12, 7);
}
void drawSpicesGrain(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    for (int i = 0;i < 3;i++) {
        setColor(0.70f * dl, 0.60f * dl, 0.38f * dl);
        fillEllipse(x + 20 + i * 38, y + 14, 16, 20);
        setColor(0.50f * dl, 0.37f * dl, 0.16f * dl); fillRect(x + 12 + i * 38, y + 27, 10, 5);
    }
    float sc[3][3] = { {0.88f,0.30f,0.08f},{0.95f,0.82f,0.10f},{0.68f,0.18f,0.08f} };
    for (int i = 0;i < 3;i++) {
        setColor(0.55f * dl, 0.38f * dl, 0.18f * dl); fillRect(x + i * 26, y - 4, 22, 10);
        setColor(sc[i][0] * dl, sc[i][1] * dl, sc[i][2] * dl); fillEllipse(x + 11 + i * 26, y + 4, 9, 5);
    }
}
void drawFish(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.82f * dl, 0.91f * dl, 1.f * dl); fillEllipse(x + 46, y - 2, 47, 10);
    setColor(0.54f * dl, 0.72f * dl, 0.86f * dl);
    for (int i = 0;i < 3;i++) {
        float fx = x + i * 28, fy = y + 5;
        fillEllipse(fx + 14, fy, 14, 5.5f);
        fillTri(fx, fy - 5, fx, fy + 5, fx - 10, fy);
        setColor(0.06f, 0.06f, 0.06f); fillCircle(fx + 22, fy + 1, 2);
        setColor(0.54f * dl, 0.72f * dl, 0.86f * dl);
    }
    setColor(0.76f * dl, 0.82f * dl, 0.90f * dl);
    fillEllipse(x + 55, y - 12, 22, 8);
    fillTri(x + 33, y - 16, x + 33, y - 8, x + 22, y - 12);
    setColor(0.06f, 0.06f, 0.06f); fillCircle(x + 72, y - 12, 2.5f);
    setColor(0.90f * dl, 0.96f * dl, 1.f * dl); fillEllipse(x + 46, y - 6, 44, 5);
}
void drawPots(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    for (int i = 0;i < 3;i++) {
        float px2 = x + i * 36;
        setColor(0.66f * dl, 0.32f * dl, 0.12f * dl);
        fillEllipse(px2 + 12, y + 6, 10, 5);
        fillRect(px2 + 3, y - 18, 18, 25);
        fillEllipse(px2 + 12, y - 18, 10, 5);
        setColor(0.76f * dl, 0.42f * dl, 0.18f * dl); fillEllipse(px2 + 12, y + 2, 8, 3);
        setColor(0.50f * dl, 0.24f * dl, 0.06f * dl);
        glPointSize(1.f);
        midpointCircle((int)(px2 + 12), (int)(y - 18), 9);
        midpointCircle((int)(px2 + 12), (int)(y - 10), 7);
        glPointSize(1.f);
    }
    setColor(0.60f * dl, 0.28f * dl, 0.10f * dl);
    fillEllipse(x + 114, y, 18, 24); fillEllipse(x + 114, y + 20, 14, 6);
    setColor(0.80f * dl, 0.52f * dl, 0.24f * dl); fillEllipse(x + 114, y + 10, 12, 4);
    glPointSize(1.5f); midpointCircle((int)(x + 114), (int)(y), 17); glPointSize(1.f);
}
void drawCloths(float x, float y, float h) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    float c[6][3] = { {0.90f,0.16f,0.16f},{0.16f,0.36f,0.90f},{0.90f,0.78f,0.08f},
                   {0.70f,0.16f,0.70f},{0.10f,0.70f,0.50f},{0.90f,0.50f,0.10f} };
    for (int i = 0;i < 6;i++) {
        float sway = gWindStrength * sinf(gTime * 1.5f + i * 0.4f) * 3.f;
        setColor(c[i][0] * dl, c[i][1] * dl, c[i][2] * dl);
        glBegin(GL_QUADS);
        glVertex2f(x + i * 22, y + h);        glVertex2f(x + i * 22 + 20, y + h);
        glVertex2f(x + i * 22 + 18 + sway, y);  glVertex2f(x + i * 22 + 2 + sway, y);
        glEnd();
        setColor(c[i][0] * 0.65f * dl, c[i][1] * 0.65f * dl, c[i][2] * 0.65f * dl);
        fillRect(x + i * 22 + 3 + sway * 0.5f, y + h * 0.35f, 14, 3);
        fillRect(x + i * 22 + 3 + sway * 0.5f, y + h * 0.65f, 14, 3);
    }
}
void drawSweets(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.70f * dl, 0.50f * dl, 0.20f * dl); fillRect(x, y, 90, 8);
    setColor(0.96f * dl, 0.94f * dl, 0.88f * dl);
    for (int i = 0;i < 4;i++) fillCircle(x + 10 + i * 20, y + 17, 8);
    setColor(0.95f * dl, 0.56f * dl, 0.10f * dl);
    for (int i = 0;i < 3;i++) {
        float jx = x + 5 + i * 28, jy = y + 35;
        for (int j = 0;j < 16;j++) {
            float a = j * 0.4f, r2 = 4 + j * 0.5f;
            fillCircle(jx + r2 * cosf(a), jy + r2 * sinf(a) * 0.5f, 2.5f);
        }
    }
    setColor(0.68f * dl, 0.34f * dl, 0.12f * dl); fillEllipse(x + 75, y + 20, 10, 12);
    setColor(0.82f * dl, 0.62f * dl, 0.28f * dl); fillEllipse(x + 75, y + 28, 8, 4);
}
void drawHardware(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.70f * dl, 0.60f * dl, 0.35f * dl);
    for (int i = 0;i < 3;i++) midpointCircle((int)(x + 14 + i * 30), (int)(y + 14), 12);
    fillCircle(x + 14, y + 14, 10); fillCircle(x + 44, y + 14, 10); fillCircle(x + 74, y + 14, 10);
    setColor(0.60f * dl, 0.50f * dl, 0.25f * dl);
    midpointCircle((int)(x + 14), (int)(y + 14), 8);
    midpointCircle((int)(x + 44), (int)(y + 14), 8);
    midpointCircle((int)(x + 74), (int)(y + 14), 8);
    setColor(0.60f * dl, 0.60f * dl, 0.65f * dl);
    for (int i = 0;i < 4;i++) { float tx = x + 8 + i * 22; fillRect(tx, y + 28, 6, 20); fillEllipse(tx + 3, y + 48, 8, 4); }
}

// ─── Character drawing helpers ────────────────────────────────────
void shopkeeper(float x, float y, float r, float g, float b) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(r * 0.75f * dl, g * 0.75f * dl, b * 0.75f * dl); fillEllipse(x, y + 8, 18, 8);
    setColor(r * dl, g * dl, b * dl); fillRect(x - 8, y + 14, 16, 24);
    setColor(0.70f * dl, 0.50f * dl, 0.35f * dl); fillCircle(x, y + 40, 9);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(x, y + 44, 9, 4);
    setColor(0.88f * dl, 0.84f * dl, 0.70f * dl);
    fillEllipse(x, y + 47, 9, 4); fillRect(x - 9, y + 46, 18, 4);
}

// ══════════════════════════════════════════════════════════════════
//  MARKET — all stalls with their shopkeepers and products
// ══════════════════════════════════════════════════════════════════
void drawMarket() {
    if (isDeepNight()) return;
    buildStall(5, 258, 152, 84, 0.13f, 0.56f, 0.13f, 0.82f, 0.72f, 0.52f, "Turjor Sobzi", 0.09f, 0.48f, 0.09f);
    drawVegetables(13, 274); shopkeeper(72, 260, 0.88f, 0.82f, 0.70f);
    buildStall(170, 262, 135, 80, 0.83f, 0.33f, 0.07f, 0.80f, 0.70f, 0.50f, "Allah Bharosa", 0.76f, 0.26f, 0.05f);
    drawCloths(178, 264, 72); shopkeeper(238, 265, 0.85f, 0.80f, 0.68f);
    buildStall(5, 162, 130, 90, 0.13f, 0.30f, 0.73f, 0.78f, 0.68f, 0.48f, "Mudir Dokan", 0.08f, 0.23f, 0.66f);
    drawSpicesGrain(8, 175); shopkeeper(68, 164, 0.86f, 0.80f, 0.68f);
    buildStall(320, 258, 145, 84, 0.88f, 0.55f, 0.10f, 0.82f, 0.72f, 0.52f, "Shah Alam Agro", 0.82f, 0.45f, 0.06f);
    drawSweets(328, 268); shopkeeper(388, 260, 0.84f, 0.78f, 0.66f);
    buildStall(320, 162, 145, 90, 0.90f, 0.20f, 0.20f, 0.80f, 0.70f, 0.50f, "Dip Fol Bazar", 0.84f, 0.14f, 0.14f);
    drawFruits(328, 174); shopkeeper(388, 164, 0.88f, 0.82f, 0.70f);
    buildStall(640, 258, 145, 84, 0.48f, 0.28f, 0.08f, 0.80f, 0.70f, 0.50f, "Lohar Dokan", 0.42f, 0.22f, 0.05f);
    drawHardware(648, 272); shopkeeper(708, 260, 0.85f, 0.79f, 0.67f);
    buildStall(640, 162, 145, 90, 0.70f, 0.14f, 0.60f, 0.80f, 0.70f, 0.50f, "Sharee Ghor", 0.64f, 0.08f, 0.54f);
    drawCloths(648, 164, 78); shopkeeper(708, 164, 0.86f, 0.80f, 0.68f);
    buildStall(850, 258, 152, 84, 0.09f, 0.48f, 0.70f, 0.80f, 0.70f, 0.50f, "Macher Bazar", 0.07f, 0.40f, 0.63f);
    drawFish(858, 284); shopkeeper(918, 260, 0.86f, 0.80f, 0.68f);
    buildStall(850, 162, 130, 90, 0.70f, 0.34f, 0.09f, 0.78f, 0.68f, 0.48f, "Matir Poth", 0.62f, 0.26f, 0.05f);
    drawPots(858, 192); shopkeeper(912, 164, 0.85f, 0.79f, 0.67f);
    buildStall(1060, 262, 148, 80, 0.78f, 0.13f, 0.20f, 0.80f, 0.70f, 0.50f, "Kapor Ghor", 0.70f, 0.08f, 0.14f);
    drawCloths(1068, 264, 72); shopkeeper(1128, 265, 0.84f, 0.78f, 0.66f);
    buildStall(1060, 162, 148, 90, 0.28f, 0.62f, 0.28f, 0.78f, 0.68f, 0.48f, "Ata Dal Ghor", 0.22f, 0.56f, 0.22f);
    drawSpicesGrain(1065, 175); shopkeeper(1128, 164, 0.86f, 0.80f, 0.68f);
    buildStall(1222, 258, 52, 84, 0.60f, 0.20f, 0.08f, 0.78f, 0.68f, 0.48f, "Pan", 0.54f, 0.14f, 0.05f);
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.16f * dl, 0.56f * dl, 0.16f * dl);
    for (int i = 0;i < 4;i++) fillEllipse(1228 + i * 10, 276, 6, 8);
    shopkeeper(1247, 260, 0.84f, 0.78f, 0.66f);
}

// Shuttered stall fronts shown only during deep night
void drawClosedMarket() {
    if (!isDeepNight()) return;
    float stallX[] = { 5,170,5,320,320,640,640,850,850,1060,1060,1222 };
    float stallY[] = { 258,262,162,258,162,258,162,258,162,262,162,258 };
    float stallW[] = { 152,135,130,145,145,145,145,152,130,148,148,52 };
    float stallH[] = { 84,80,90,84,90,84,90,84,90,80,90,84 };
    for (int s = 0;s < 12;s++) {
        float x = stallX[s], y = stallY[s], w = stallW[s], h = stallH[s];
        setColor(0.18f, 0.16f, 0.14f); fillRect(x, y, w, h);
        setColor(0.12f, 0.11f, 0.10f);
        for (int i = 0;i < 6;i++) bresenhamLine((int)x, (int)(y + i * h / 6), (int)(x + w), (int)(y + i * h / 6));
        setColor(0.15f, 0.12f, 0.08f);
        glBegin(GL_QUADS);
        glVertex2f(x - 14, y + h); glVertex2f(x + w + 14, y + h);
        glVertex2f(x + w + 24, y + h + 34); glVertex2f(x - 24, y + h + 34);
        glEnd();
    }
}

// ══════════════════════════════════════════════════════════════════
//  PEDESTRIANS — varied people types scattered around the market
// ══════════════════════════════════════════════════════════════════
void drawPerson(float x, float y, float r, float g, float b,
    float sR, float sG, float sB, float ls, bool load = false) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    float la = sinf(ls) * 15.f;
    setColor(0.24f * dl, 0.24f * dl, 0.50f * dl);
    glBegin(GL_QUADS);
    glVertex2f(x - 7, y);   glVertex2f(x - 1, y);
    glVertex2f(x - 1 + la * 0.2f, y + 28); glVertex2f(x - 7 + la * 0.1f, y + 28);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x + 1, y);   glVertex2f(x + 7, y);
    glVertex2f(x + 7 - la * 0.2f, y + 28); glVertex2f(x + 1 - la * 0.1f, y + 28);
    glEnd();
    setColor(r * dl, g * dl, b * dl); fillRect(x - 9, y + 26, 18, 28);
    setColor(sR * dl, sG * dl, sB * dl);
    thickLine(x - 8, y + 47, x - 18, y + 37, 3); thickLine(x + 8, y + 47, x + 18, y + 37, 3);
    if (load) {
        setColor(0.65f * dl, 0.55f * dl, 0.35f * dl);
        fillEllipse(x, y + 60, 14, 9); fillRect(x - 12, y + 52, 24, 10);
    }
    setColor(sR * dl, sG * dl, sB * dl); fillCircle(x, y + 57, 10);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(x, y + 61, 10, 4);
    setColor(r * 0.78f * dl, g * 0.78f * dl, b * 0.78f * dl);
    fillRect(x - 8, y + 4, 4, 22); fillRect(x + 4, y + 4, 4, 22);
}
void drawWoman(float x, float y, float r, float g, float b, float ls) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    float la = sinf(ls) * 11.f;
    setColor(r * 0.78f * dl, g * 0.78f * dl, b * 0.78f * dl);
    glBegin(GL_QUADS);
    glVertex2f(x - 10, y); glVertex2f(x + 10, y);
    glVertex2f(x + 9 + la * 0.1f, y + 28); glVertex2f(x - 9 + la * 0.1f, y + 28);
    glEnd();
    setColor(r * dl, g * dl, b * dl); fillRect(x - 9, y + 26, 18, 26);
    float bv = b * 1.08f; if (bv > 1.f) bv = 1.f;
    setColor(r * dl, g * dl, bv * dl);
    glBegin(GL_QUADS);
    glVertex2f(x - 13, y + 26); glVertex2f(x + 13, y + 26);
    glVertex2f(x + 20, y + 48); glVertex2f(x - 16, y + 48);
    glEnd();
    setColor(0.72f * dl, 0.52f * dl, 0.36f * dl); thickLine(x - 8, y + 46, x - 17, y + 36, 3);
    fillCircle(x, y + 54, 9);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(x, y + 58, 9, 4); fillCircle(x, y + 64, 5);
    setColor(0.85f * dl, 0.06f * dl, 0.06f * dl); fillCircle(x, y + 57, 1.5f);
    setColor(0.90f * dl, 0.70f * dl, 0.10f * dl); midpointCircle((int)(x - 17), (int)(y + 37), 4);
}
void drawOldMan(float x, float y, float ls) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    float la = sinf(ls) * 10.f;
    setColor(0.55f * dl, 0.55f * dl, 0.55f * dl);
    glBegin(GL_QUADS);
    glVertex2f(x - 8, y); glVertex2f(x + 8, y);
    glVertex2f(x + 7 + la * 0.1f, y + 28); glVertex2f(x - 7 + la * 0.1f, y + 28);
    glEnd();
    setColor(0.88f * dl, 0.84f * dl, 0.78f * dl); fillRect(x - 9, y + 26, 18, 26);
    setColor(0.74f * dl, 0.54f * dl, 0.38f * dl);
    thickLine(x - 8, y + 46, x - 18, y + 36, 3); thickLine(x + 8, y + 46, x + 18, y + 36, 3);
    setColor(0.50f * dl, 0.30f * dl, 0.10f * dl); thickLine(x + 18, y + 37, x + 22, y - 2, 2); // walking stick
    setColor(0.74f * dl, 0.54f * dl, 0.38f * dl); fillCircle(x, y + 54, 9);
    setColor(0.84f * dl, 0.78f * dl, 0.70f * dl); fillEllipse(x, y + 60, 9, 4);
    setColor(0.80f * dl, 0.74f * dl, 0.68f * dl); fillCircle(x, y + 65, 5);
    setColor(0.84f * dl, 0.80f * dl, 0.76f * dl); fillEllipse(x, y + 49, 5, 4);
}
void drawChild(float x, float y, float r, float g, float b, float ls) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    glPushMatrix();
    applyTranslation(x, y);
    applyScale(0.58f, 0.58f);
    float la = sinf(ls) * 20.f;
    setColor(0.26f * dl, 0.26f * dl, 0.54f * dl);
    glBegin(GL_QUADS);
    glVertex2f(-6, 0); glVertex2f(-1, 0); glVertex2f(-1 + la * 0.2f, 28); glVertex2f(-6 + la * 0.1f, 28);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(1, 0); glVertex2f(6, 0); glVertex2f(6 - la * 0.2f, 28); glVertex2f(1 - la * 0.1f, 28);
    glEnd();
    setColor(r * dl, g * dl, b * dl); fillRect(-8, 26, 16, 26);
    setColor(0.78f * dl, 0.58f * dl, 0.42f * dl); fillCircle(0, 55, 9);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(0, 59, 9, 4);
    glPopMatrix();
}
void drawPedestrians() {
    if (isNight()) return;
    float t = gTime;
    drawWoman(162, 160, 0.88f, 0.70f, 0.06f, t * 2.2f);
    drawPerson(198, 162, 0.84f, 0.78f, 0.68f, 0.68f, 0.48f, 0.34f, t * 2.f);
    drawChild(226, 175, 0.56f, 0.74f, 0.88f, t * 3.2f);
    drawWoman(255, 160, 0.82f, 0.16f, 0.50f, t * 1.7f);
    drawPerson(290, 162, 0.30f, 0.52f, 0.78f, 0.70f, 0.50f, 0.35f, t * 2.3f);
    drawPerson(470, 155, 0.86f, 0.80f, 0.70f, 0.70f, 0.50f, 0.36f, t * 2.5f, true);
    drawWoman(530, 160, 0.92f, 0.38f, 0.65f, t * 1.9f);
    drawPerson(565, 162, 0.28f, 0.55f, 0.25f, 0.70f, 0.50f, 0.36f, t * 2.1f);
    drawOldMan(600, 162, t * 1.4f);
    drawChild(628, 175, 0.90f, 0.50f, 0.10f, t * 2.8f);
    drawPerson(770, 162, 0.85f, 0.20f, 0.20f, 0.72f, 0.52f, 0.37f, t * 2.0f);
    drawWoman(806, 160, 0.20f, 0.60f, 0.85f, t * 1.85f);
    drawChild(836, 175, 0.95f, 0.78f, 0.20f, t * 3.0f);
    drawWoman(865, 160, 0.65f, 0.15f, 0.65f, t * 2.1f);
    drawPerson(990, 162, 0.88f, 0.55f, 0.12f, 0.72f, 0.52f, 0.37f, t * 1.95f);
    drawWoman(1025, 160, 0.12f, 0.58f, 0.38f, t * 2.0f);
    drawOldMan(1058, 162, t * 1.3f);
    drawPerson(1190, 162, 0.30f, 0.55f, 0.78f, 0.68f, 0.48f, 0.34f, t * 2.2f);
    drawWoman(1224, 160, 0.88f, 0.26f, 0.58f, t * 1.8f);
}

// ══════════════════════════════════════════════════════════════════
//  RICKSHAW — decorated canopy, passenger, rider with animated legs
// ══════════════════════════════════════════════════════════════════
void drawRickshaw(float x, float y) {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    glPushMatrix();
    applyTranslation(x, y);
    setColor(0.68f * dl, 0.08f * dl, 0.08f * dl);
    glBegin(GL_QUADS);
    glVertex2f(16, 62); glVertex2f(118, 62); glVertex2f(128, 98); glVertex2f(6, 98);
    glEnd();
    setColor(0.92f * dl, 0.82f * dl, 0.14f * dl);
    for (int i = 0;i < 10;i++) fillTri(6 + i * 12, 62, 14 + i * 12, 62, 10 + i * 12, 53);
    setColor(0.92f * dl, 0.82f * dl, 0.14f * dl); fillRect(8, 78, 110, 4);
    setColor(0.38f * dl, 0.22f * dl, 0.06f * dl); fillRect(10, 32, 112, 32);
    setColor(0.52f * dl, 0.32f * dl, 0.12f * dl); fillRect(13, 62, 106, 5);
    setColor(0.88f * dl, 0.34f * dl, 0.64f * dl); fillRect(30, 38, 26, 28);
    setColor(0.78f * dl, 0.58f * dl, 0.43f * dl); fillCircle(43, 70, 10);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(43, 74, 10, 4);
    setColor(0.64f * dl, 0.12f * dl, 0.48f * dl);
    glBegin(GL_QUADS);
    glVertex2f(26, 64); glVertex2f(58, 64); glVertex2f(56, 76); glVertex2f(24, 76);
    glEnd();
    setColor(0.92f * dl, 0.78f * dl, 0.10f * dl); fillRect(58, 44, 18, 22);
    setColor(0.78f * dl, 0.58f * dl, 0.43f * dl); fillCircle(67, 68, 7);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(67, 71, 7, 3);
    setColor(0.84f * dl, 0.78f * dl, 0.68f * dl); fillRect(106, 40, 20, 26);
    setColor(0.70f * dl, 0.50f * dl, 0.36f * dl); fillCircle(116, 72, 9);
    setColor(0.52f * dl, 0.15f * dl, 0.15f * dl); fillEllipse(116, 75, 9, 3);
    thickLine(116, 56, 145, 50, 3);
    float ls = sinf(rickLeg) * 20.f;
    setColor(0.22f * dl, 0.37f * dl, 0.60f * dl);
    glBegin(GL_QUADS);
    glVertex2f(106, 20); glVertex2f(115, 20); glVertex2f(115 + ls * 0.3f, 40); glVertex2f(106, 40);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(116, 20); glVertex2f(125, 20); glVertex2f(125, 40); glVertex2f(116 - ls * 0.3f, 40);
    glEnd();
    setColor(0.25f * dl, 0.25f * dl, 0.25f * dl);
    glPointSize(3.5f);
    ddaLine(6, 30, 160, 30); ddaLine(10, 30, 10, 64);
    ddaLine(124, 30, 124, 64); ddaLine(134, 40, 160, 40);
    ddaLine(160, 22, 160, 50);
    glPointSize(1.f);
    if (isNight() || isDusk()) {
        glColor4f(1.f, 0.95f, 0.7f, 0.4f); fillEllipse(175, 36, 45, 14);
        glColor4f(1.f, 0.95f, 0.6f, 0.15f);
        glPointSize(1.5f);
        for (int ray = -3;ray <= 3;ray++) ddaLine(160, 36, 210, (float)(36 + ray * 8));
        glPointSize(1.f);
    }
    drawWheel(26, 20, 22, wheelAngle);
    drawWheel(153, 20, 22, wheelAngle);
    glPopMatrix();
}

// ══════════════════════════════════════════════════════════════════
//  BULLOCK CART — two bullocks, animated legs, oil lamp at night
// ══════════════════════════════════════════════════════════════════
void drawBullockCart(float x, float y) {
    float dl = dayLight() + 0.15f;
    if (dl > 1) dl = 1;

    glPushMatrix();
    applyTranslation(x, y);

    // 🔹 Cart Body (LEFT SIDE)
    setColor(0.48f * dl, 0.28f * dl, 0.07f * dl);
    fillRect(50, 32, 165, 50);

    setColor(0.41f * dl, 0.24f * dl, 0.05f * dl);
    for (int i = 0; i < 5; i++)
        fillRect(52 + i * 30.f, 32, 2, 50);

    setColor(0.46f * dl, 0.26f * dl, 0.05f * dl);
    fillRect(45, 80, 175, 12);

    // Load (hay sacks)
    setColor(0.72f * dl, 0.62f * dl, 0.42f * dl);
    fillEllipse(80, 86, 26, 18);
    fillEllipse(130, 86, 26, 18);
    fillEllipse(180, 86, 26, 18);

    // Wheels
    drawWheel(90, 28, 32, wheelAngle * 0.6f, true);
    drawWheel(180, 28, 32, wheelAngle * 0.6f, true);

    // 🔻 Cow vertical adjustment
    float cowOffset = 260.f;
    float cowYOffset = -22.f;   // 👈 adjust here if needed

    // 🔹 Cow (RIGHT SIDE)
    for (int b = 0; b < 2; b++) {
        float bx = cowOffset + b * 36.f;

        float bodyBounce = sinf(gTime * 3.0f) * 2.0f;

        // Body
        setColor(0.66f * dl, 0.57f * dl, 0.40f * dl);
        fillEllipse(bx + 32, 44 + bodyBounce + cowYOffset, 40, 18);

        // Head
        setColor(0.62f * dl, 0.53f * dl, 0.38f * dl);
        fillEllipse(bx + 70, 52 + bodyBounce + cowYOffset, 18, 12);

        // Horns
        setColor(0.82f * dl, 0.76f * dl, 0.58f * dl);
        glPointSize(2.f);
        ddaLine(bx + 73, 62 + cowYOffset, bx + 65, 77 + cowYOffset);
        ddaLine(bx + 79, 62 + cowYOffset, bx + 87, 76 + cowYOffset);
        glPointSize(1.f);

        // Eye
        setColor(0.08f, 0.05f, 0.02f);
        fillCircle(bx + 75, 54 + cowYOffset, 2);

        // 🔹 Walking Legs
        float legMove = sinf(wheelAngle * 0.7f + b * 0.5f) * 10.f;

        setColor(0.58f * dl, 0.49f * dl, 0.33f * dl);
        fillRect(bx + 15, 22 + cowYOffset, 6, 22 + legMove);
        fillRect(bx + 26, 22 + cowYOffset, 6, 22 - legMove);
        fillRect(bx + 44, 22 + cowYOffset, 6, 22 - legMove);
        fillRect(bx + 55, 22 + cowYOffset, 6, 22 + legMove);
    }

    // 🔹 Rope Connection (Adjusted)
    float ropeWave = sinf(gTime * 4.0f) * 3.0f;
    setColor(0.30f * dl, 0.16f * dl, 0.04f * dl);

    glPointSize(2.f);
    ddaLine(210, 55, 260, 60 + ropeWave + cowYOffset);
    ddaLine(210, 50, 260, 55 + ropeWave + cowYOffset);
    glPointSize(1.f);

    // 🔹 Driver
    setColor(0.22f * dl, 0.42f * dl, 0.62f * dl);
    fillRect(60, 84, 20, 28);

    setColor(0.70f * dl, 0.50f * dl, 0.35f * dl);
    fillCircle(70, 114, 9);

    // Stick
    glPointSize(2.f);
    ddaLine(80, 108, 250, 130 + cowYOffset);
    glPointSize(1.f);

    // 🔹 Lamp (night effect)
    if (isNight() || isDusk())
        drawOilLamp(215, 95);

    glPopMatrix();
}

void drawDust(float x, float y) {
    if (gRain) return;
    float dl = dayLight() + 0.1f;
    setColor(0.78f * dl, 0.68f * dl, 0.48f * dl);
    for (int i = 0;i < 5;i++) {
        float ox = sinf(gTime * 3 + i) * 10, oy = cosf(gTime * 2 + i) * 4;
        fillEllipse(x + i * 13 + ox, y + oy, 6, 3);
    }
}

// ══════════════════════════════════════════════════════════════════
//  FLAGS — triangular flags sway with wind
// ══════════════════════════════════════════════════════════════════
void drawFlags() {
    float positions[] = { 60,220,370,500,700,900,1080,1200 };
    float colors[8][3] = {
        {0.90f,0.10f,0.10f},{0.10f,0.30f,0.88f},{0.10f,0.70f,0.20f},{0.88f,0.80f,0.08f},
        {0.80f,0.10f,0.70f},{0.10f,0.70f,0.70f},{0.90f,0.50f,0.10f},{0.50f,0.10f,0.80f}
    };
    float fw = sinf(flagWave) * 6.f;
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    for (int i = 0;i < 8;i++) {
        float fx = positions[i], fy = 132;
        setColor(0.40f * dl, 0.28f * dl, 0.10f * dl);
        glPointSize(2.f); bresenhamLine((int)fx, (int)fy, (int)fx, (int)(fy + 38)); glPointSize(1.f);
        setColor(colors[i][0] * dl, colors[i][1] * dl, colors[i][2] * dl);
        glBegin(GL_TRIANGLES);
        glVertex2f(fx, fy + 38); glVertex2f(fx + 18 + fw, fy + 30); glVertex2f(fx, fy + 22);
        glEnd();
    }
}

void drawProps() {
    float dl = dayLight() + 0.15f; if (dl > 1) dl = 1;
    setColor(0.64f * dl, 0.30f * dl, 0.10f * dl);
    fillEllipse(158, 162, 14, 18); fillEllipse(158, 176, 12, 5);
    setColor(0.75f * dl, 0.42f * dl, 0.18f * dl); fillEllipse(158, 168, 9, 4);
    midpointCircle(158, 162, 13);
    setColor(0.50f * dl, 0.32f * dl, 0.10f * dl);
    fillRect(1004, 162, 30, 8); fillRect(1006, 152, 5, 14); fillRect(1025, 152, 5, 14);
    setColor(0.68f * dl, 0.52f * dl, 0.22f * dl);
    fillEllipse(310, 262, 18, 10); fillEllipse(310, 252, 16, 9); fillEllipse(310, 242, 14, 8);
    setColor(0.55f * dl, 0.40f * dl, 0.15f * dl);
    midpointCircle(310, 262, 18); midpointCircle(310, 252, 16); midpointCircle(310, 242, 14);
}

// ══════════════════════════════════════════════════════════════════
//  GAME MODE CHARACTERS
//  Watchman patrols at night; dog is player-controlled; thief sneaks
// ══════════════════════════════════════════════════════════════════
void drawWatchman(float x, float y, float legPhase) {
    float la = sinf(legPhase) * 14.f;
    setColor(0.75f, 0.72f, 0.68f);
    glBegin(GL_QUADS);
    glVertex2f(x - 9, y); glVertex2f(x + 9, y);
    glVertex2f(x + 8 + la * 0.1f, y + 28); glVertex2f(x - 8 + la * 0.1f, y + 28);
    glEnd();
    setColor(0.85f, 0.82f, 0.76f); fillRect(x - 8, y + 26, 16, 22);
    setColor(0.72f, 0.54f, 0.38f);
    thickLine(x - 8, y + 36, x - 18, y + 26, 3);
    thickLine(x + 8, y + 36, x + 20, y + 28, 3);
    fillCircle(x, y + 50, 9);
    setColor(0.06f, 0.02f, 0.01f); fillEllipse(x, y + 54, 9, 4);
    setColor(0.20f, 0.20f, 0.18f);
    fillEllipse(x, y + 59, 10, 4); fillRect(x - 7, y + 56, 14, 6);
    float lampX = x + 22, lampY = y + 28;
    drawOilLamp(lampX, lampY);
    glColor4f(1.f, 0.8f, 0.3f, 0.08f + 0.04f * sinf(lampFlicker * 1.5f));
    fillCircle(lampX, lampY, 55);
    setColor(0.45f, 0.28f, 0.10f);
    glPointSize(2.5f); ddaLine(x - 18, y + 26, x - 22, y - 4); glPointSize(1.f);
}

void drawDog(float x, float y, float legPhase, bool barking) {
    float la = sinf(legPhase) * 8.f;
    setColor(0.55f, 0.40f, 0.25f);
    fillEllipse(x, y + 10, 18, 9);
    fillCircle(x + 18, y + 13, 8);
    setColor(0.48f, 0.34f, 0.20f); fillEllipse(x + 26, y + 13, 6, 4);
    setColor(0.06f, 0.02f, 0.0f);  fillCircle(x + 20, y + 15, 2);
    setColor(0.45f, 0.30f, 0.16f); fillTri(x + 14, y + 18, x + 18, y + 18, x + 13, y + 24);
    setColor(0.55f, 0.40f, 0.25f);
    glPointSize(3.f);
    ddaLine(x - 18, y + 10, x - 26, y + 10 + sinf(gTime * 6.f) * 6.f);  // wagging tail
    glPointSize(1.f);
    setColor(0.50f, 0.36f, 0.22f);
    glPointSize(2.5f);
    ddaLine(x - 8, y + 10, x - 8 + la, y - 2); ddaLine(x - 2, y + 10, x - 2 - la, y - 2);
    ddaLine(x + 8, y + 10, x + 8 + la, y - 2); ddaLine(x + 14, y + 10, x + 14 - la, y - 2);
    glPointSize(1.f);
    glColor4f(0, 0, 0, 0.2f); fillEllipse(x + 4, y - 4, 20, 4);
    // Green arrow above dog indicates player control
    glColor4f(0.2f, 1.f, 0.3f, 0.8f + 0.2f * sinf(gTime * 4.f));
    fillTri(x + 4, y + 26, x - 4, y + 26, x, y + 33);
    if (barking) {
        float bk = sinf(gTime * 10.f);
        if (bk > 0) {
            glColor4f(1.f, 0.9f, 0.5f, bk * 0.6f);
            for (int i = 1;i <= 3;i++) midpointCircle((int)(x + 30), (int)(y + 13), i * 6);
            setColor(1, 1, 1);
            drawText(x + 28, y + 22, "BOW!", GLUT_BITMAP_HELVETICA_10);
        }
    }
}

void drawThief(float x, float y, float legPhase) {
    float la = sinf(legPhase) * 16.f;
    setColor(0.10f, 0.10f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x - 6, y);   glVertex2f(x - 1, y);
    glVertex2f(x - 1 + la * 0.2f, y + 26); glVertex2f(x - 6 + la * 0.1f, y + 26);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x + 1, y);   glVertex2f(x + 6, y);
    glVertex2f(x + 6 - la * 0.2f, y + 26); glVertex2f(x + 1 - la * 0.1f, y + 26);
    glEnd();
    setColor(0.12f, 0.12f, 0.12f); fillRect(x - 8, y + 24, 16, 22);
    setColor(0.10f, 0.10f, 0.10f);
    thickLine(x - 8, y + 38, x - 18, y + 28, 3);
    thickLine(x + 8, y + 38, x + 18, y + 30, 3);
    setColor(0.15f, 0.12f, 0.10f); fillCircle(x, y + 46, 8);
    setColor(0.08f, 0.08f, 0.08f); fillEllipse(x, y + 48, 8, 5);
    // Glowing eyes
    glColor4f(0.9f, 0.7f, 0.1f, 0.8f + 0.2f * sinf(gTime * 3));
    fillCircle(x - 3, y + 46, 2); fillCircle(x + 3, y + 46, 2);
    setColor(0.40f, 0.30f, 0.15f); fillEllipse(x - 10, y + 30, 8, 10);
    setColor(0.35f, 0.25f, 0.10f);
    glPointSize(1.5f); midpointCircle((int)(x - 10), (int)(y + 30), 8); glPointSize(1.f);
    if (thiefAtShop) {
        glColor4f(1.f, 0.2f, 0.2f, fabsf(sinf(gTime * 4.f)));
        fillCircle(x, y + 58, 4);
        setColor(0, 0, 0); drawText(x - 2, y + 55, "!", GLUT_BITMAP_HELVETICA_10);
    }
}

void drawAlertBanner(float x, float y) {
    glColor4f(1.f, 0.15f, 0.10f, 0.85f + 0.15f * sinf(gTime * 8.f));
    fillRect(x - 36, y + 60, 72, 18);
    setColor(1, 1, 1); drawText(x - 32, y + 65, "ALERT!", GLUT_BITMAP_HELVETICA_12);
}

void drawDogCatchRadius() {
    if (gGameState != GAME_ACTIVE) return;
    float dist = sqrtf((dogX - thiefX) * (dogX - thiefX) + (dogY - thiefY) * (dogY - thiefY));
    float alpha = (dist < 120) ? 0.25f : 0.08f;
    glColor4f(0.8f, 1.f, 0.3f, alpha); fillCircle(dogX + 5, dogY + 15, 60);
    glColor4f(0.6f, 1.f, 0.2f, 0.3f);
    glPointSize(1.f); midpointCircle((int)(dogX + 5), (int)(dogY + 15), 60); glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  GAME HUD
// ══════════════════════════════════════════════════════════════════
void drawGameHUD() {
    if (gGameState == GAME_IDLE) return;
    glColor4f(0.0f, 0.0f, 0.0f, 0.75f);
    fillRect(WIN_W / 2 - 160, 640, 320, 28);
    if (gGameState == GAME_ACTIVE) {
        float timeLeft = GAME_TIME_LIMIT - gGameTimer;
        float ratio = timeLeft / GAME_TIME_LIMIT;
        float br = ratio < 0.4f ? 1.0f : 0.2f, bg = ratio>0.4f ? 0.85f : 0.2f;
        glColor4f(br, bg, 0.1f, 0.95f);
        fillRect(WIN_W / 2 - 156, 643, 312 * ratio, 22);
        char buf[64];
        snprintf(buf, sizeof(buf), "Guide the Dog!  %.1f sec left", timeLeft);
        setColor(1, 1, 1); drawText(WIN_W / 2 - 80, 649, buf, GLUT_BITMAP_HELVETICA_12);
        glColor4f(0.2f, 0.7f, 1.f, 0.9f); fillRect(4, 640, 360, 28);
        setColor(0, 0, 0);
        drawText(8, 649, "ARROW KEYS = Move Dog  |  Get close to THIEF!", GLUT_BITMAP_HELVETICA_12);
        if (dogBarking) {
            glColor4f(1.f, 0.3f, 0.05f, 0.85f + 0.15f * sinf(gTime * 10));
            fillRect(WIN_W - 240, 640, 236, 28);
            setColor(1, 1, 1);
            drawText(WIN_W - 236, 649, "DOG BARKING! Watchman coming!", GLUT_BITMAP_HELVETICA_10);
        }
    }
    else if (gGameState == GAME_WIN) {
        glColor4f(0.0f, 0.5f, 0.0f, 0.88f); fillRect(WIN_W / 2 - 250, WIN_H / 2 - 50, 500, 100);
        setColor(1, 1, 0.2f); drawText(WIN_W / 2 - 180, WIN_H / 2 + 10, "THIEF CAUGHT!  WELL DONE!", GLUT_BITMAP_TIMES_ROMAN_24);
        setColor(0.9f, 0.9f, 0.9f); drawText(WIN_W / 2 - 140, WIN_H / 2 - 20, "The watchman arrested the thief!", GLUT_BITMAP_HELVETICA_12);
        setColor(0.8f, 0.8f, 0.8f); drawText(WIN_W / 2 - 100, WIN_H / 2 - 36, "Press G to play again", GLUT_BITMAP_HELVETICA_10);
    }
    else if (gGameState == GAME_OVER) {
        glColor4f(0.55f, 0.0f, 0.0f, 0.88f); fillRect(WIN_W / 2 - 250, WIN_H / 2 - 50, 500, 100);
        setColor(1, 0.3f, 0.1f); drawText(WIN_W / 2 - 175, WIN_H / 2 + 10, "THIEF ESCAPED!  GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);
        setColor(0.9f, 0.9f, 0.9f); drawText(WIN_W / 2 - 155, WIN_H / 2 - 20, "Guide the dog faster next time!", GLUT_BITMAP_HELVETICA_12);
        setColor(0.8f, 0.8f, 0.8f); drawText(WIN_W / 2 - 100, WIN_H / 2 - 36, "Press G to try again", GLUT_BITMAP_HELVETICA_10);
    }
}

void drawGameCharacters() {
    if (gGameState == GAME_IDLE) return;
    drawDogCatchRadius();
    drawWatchman(watchmanX, watchmanY, watchmanLeg);
    if (watchmanAlerted) drawAlertBanner(watchmanX, watchmanY);
    drawDog(dogX, dogY, dogLegPhase, dogBarking);
    if (gGameState == GAME_ACTIVE || (gGameState == GAME_WIN && gameResultTimer < 2.f))
        drawThief(thiefX, thiefY, thiefPhase);
}

// ══════════════════════════════════════════════════════════════════
//  HUD — algorithm badges + status bar
// ══════════════════════════════════════════════════════════════════
void drawHUD() {
    glColor4f(0.04f, 0.04f, 0.04f, 0.92f); fillRect(0, 0, WIN_W, 42);
    setColor(0.60f, 0.60f, 0.60f);
    drawText(8, 26, "SPACE:Pause  UP/DOWN:Speed  R:Rain  N:Night  D:Day  T:AutoCycle  G:GameMode(ARROWS=Dog)  ESC:Quit",
        GLUT_BITMAP_HELVETICA_10);
    const char* algos[] = { "DDA Line","Bresenham","Midpoint O","Translation","Rotation","Scale","Reflect-Y","Shear-X" };
    float ac[8][3] = { {0.8f,0.4f,0.1f},{0.1f,0.7f,0.4f},{0.4f,0.5f,0.9f},
                    {0.9f,0.8f,0.1f},{0.9f,0.3f,0.3f},{0.3f,0.9f,0.6f},
                    {0.8f,0.2f,0.8f},{0.2f,0.8f,0.8f} };
    for (int i = 0;i < 8;i++) {
        setColor(ac[i][0], ac[i][1], ac[i][2]);
        fillRect(8 + i * 148.f, 4, 138, 18);
        setColor(0, 0, 0);
        drawText(12 + i * 148.f, 9, algos[i], GLUT_BITMAP_HELVETICA_10);
    }
    const char* timeStr;
    if (gGameState != GAME_IDLE)          timeStr = "GAME MODE";
    else if (gDayPhase > 0.45f && gDayPhase < 0.55f) timeStr = "NOON";
    else if (isNight())                 timeStr = "NIGHT";
    else if (isDawn())                  timeStr = "DAWN";
    else if (isDusk())                  timeStr = "DUSK";
    else                                timeStr = "DAY";
    char sb[80];
    snprintf(sb, sizeof(sb), "Speed:%.1fx  %s  %s  %s",
        gSpeed, timeStr, gRain ? "[RAIN]" : "", gPaused ? "[PAUSED]" : "");
    setColor(0.90f, 0.78f, 0.18f);
    drawText(WIN_W / 2 - 100.f, 26, sb, GLUT_BITMAP_HELVETICA_12);
}

// ══════════════════════════════════════════════════════════════════
//  RIVER VESSELS
// ══════════════════════════════════════════════════════════════════
void drawRiverBoat(float x, float y) {
    float dl = dayLight();
    glPushMatrix();
    applyTranslation(x, y);
    applyTranslation(0, sinf(gTime * 1.5f) * 2.0f);
    setColor(0.45f * dl, 0.25f * dl, 0.10f * dl);
    glBegin(GL_POLYGON);
    glVertex2f(-30, 0); glVertex2f(30, 0); glVertex2f(20, -12); glVertex2f(-20, -12);
    glEnd();
    setColor(0.35f * dl, 0.20f * dl, 0.08f * dl); fillRect(-25, -2, 50, 6);
    setColor(0.3f * dl, 0.2f * dl, 0.1f * dl);   fillRect(-2, 0, 4, 30);
    float wave = sinf(gTime * 2.0f) * 5.0f;
    setColor(0.9f * dl, 0.9f * dl, 0.85f * dl);
    glBegin(GL_POLYGON);
    glVertex2f(0, 30); glVertex2f(-20 + wave, 18); glVertex2f(-15 + wave, 8); glVertex2f(0, 8);
    glEnd();
    glPopMatrix();
}

void drawSailorShip(float x, float y) {
    float dl = dayLight();
    glPushMatrix();
    applyTranslation(x, y);
    applyTranslation(0, sinf(gTime * 1.5f) * 3.0f);
    setColor(0.40f * dl, 0.22f * dl, 0.08f * dl);
    glBegin(GL_POLYGON);
    glVertex2f(-120, 0); glVertex2f(120, 0); glVertex2f(90, -40); glVertex2f(-90, -40);
    glEnd();
    setColor(0.30f * dl, 0.18f * dl, 0.06f * dl); fillRect(-100, -5, 200, 15);
    setColor(0.35f * dl, 0.22f * dl, 0.10f * dl);
    fillRect(-40, 0, 6, 90); fillRect(40, 0, 6, 70);
    float wave1 = sinf(gTime * 2.0f) * 10.0f, wave2 = sinf(gTime * 2.3f + 1.0f) * 8.0f;
    setColor(0.95f * dl, 0.95f * dl, 0.85f * dl);
    glBegin(GL_POLYGON);
    glVertex2f(-37, 85); glVertex2f(-90 + wave1, 50); glVertex2f(-70 + wave1, 20); glVertex2f(-37, 10);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(43, 65); glVertex2f(-10 + wave2, 40); glVertex2f(10 + wave2, 15); glVertex2f(43, 10);
    glEnd();
    setColor(0.8f * dl, 0.9f * dl, 1.0f * dl);
    for (int i = 0;i < 5;i++) fillCircle(-70 + i * 35, -15, 6);
    glPopMatrix();
}

void drawPirateShip(float x, float y) {
    float dl = dayLight();
    glPushMatrix();
    applyTranslation(x, y);
    applyTranslation(0, sinf(gTime * 1.5f) * 3.0f);
    setColor(0.35f * dl, 0.20f * dl, 0.08f * dl);
    glBegin(GL_POLYGON);
    glVertex2f(-140, 0); glVertex2f(140, 0); glVertex2f(100, -50); glVertex2f(-100, -50);
    glEnd();
    setColor(0.25f * dl, 0.15f * dl, 0.05f * dl); fillRect(-120, -5, 240, 18);
    setColor(0.8f * dl, 0.9f * dl, 1.0f * dl);
    for (int i = 0;i < 6;i++) fillCircle(-90 + i * 35, -20, 6);
    setColor(0.4f * dl, 0.25f * dl, 0.1f * dl);
    fillRect(-20, 0, 6, 110); fillRect(50, 0, 6, 90);
    float wave1 = sinf(gTime * 2.0f) * 10.0f, wave2 = sinf(gTime * 2.5f + 1.0f) * 8.0f;
    setColor(0.95f * dl, 0.95f * dl, 0.85f * dl);
    glBegin(GL_POLYGON);
    glVertex2f(-17, 100); glVertex2f(80 + wave1, 60); glVertex2f(60 + wave1, 30); glVertex2f(-17, 10);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(53, 80); glVertex2f(120 + wave2, 50); glVertex2f(95 + wave2, 20); glVertex2f(53, 10);
    glEnd();
    setColor(0.05f, 0.05f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(-17, 110); glVertex2f(30, 100); glVertex2f(30, 80); glVertex2f(-17, 90);
    glEnd();
    setColor(1, 1, 1);
    fillCircle(5, 95, 4); fillCircle(2, 95, 1); fillCircle(8, 95, 1);
    glPopMatrix();
}

// ══════════════════════════════════════════════════════════════════
//  MAIN DISPLAY
// ══════════════════════════════════════════════════════════════════
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawSky();
    drawMoon(1100, 600);
    drawStars();
    drawShootingStar();

    float sx = 110 + 150 * cosf(sunAngle), sy = WIN_H - 90 + 70 * sinf(sunAngle) * 0.3f;
    drawSun(sx, sy, 30);

    for (int i = 0;i < 3;i++) drawCloud(cloudX[i], 500 + i * 22.f);
    for (int i = 0;i < 5;i++) drawBird(birdX[i], birdBaseY[i], gTime * 2 + i);

    glPushMatrix();
    applyScale(0.75f, 0.75f);
    drawMosque(590, 490);
    glPopMatrix();

    float txs[] = { 24,50,103,155,233,340,450,595,670,744,820,900,990,1060,1170,1270,1280 };
    float tsc[] = { 1.8f,1.2f,1.7f,1.32f,1.67f,1.72f,1.5f,1.55f,1.54f,1.48f,1.16f,1.06f,1.28f,1.18f,1.66f,1.7f,1.67f };
    for (int i = 0;i < 17;i++) drawTree(txs[i], 370, tsc[i]);

    drawBottomRiver();
    drawGround();
    drawPond();
    drawBoat(gTime, 980, 405);
    drawProps();
    drawFootballScene();
    drawMarket();
    drawClosedMarket();
    drawPedestrians();
    drawBullockCart(bullockX, 158); drawDust(bullockX + 285, 147);
    drawRickshaw(rickshawX, 158);   drawDust(rickshawX + 15, 150);
    drawStringLights();
    drawFog();
    drawRain();
    drawFireflies();
    drawNightLanterns();
    drawGameCharacters();

    if (!gRain) {
        float dl = dayLight() + 0.05f;
        setColor(0.66f * dl, 0.52f * dl, 0.30f * dl);
        fillEllipse(WIN_W / 2.f, 137, 330, 7);  // dirt road centre line
    }

    drawHUD();
    drawGameHUD();
    drawFlags();
    drawPirateShip(pirateX, 120);
    drawSailorShip(shipX, 100);
    drawRiverBoat(riverBoatX, 60);

    glutSwapBuffers();
}

// ══════════════════════════════════════════════════════════════════
//  GAME LOGIC
// ══════════════════════════════════════════════════════════════════
void startGameMode() {
    gGameState = GAME_ACTIVE;
    gGameTimer = 0.f;
    gAutoCycle = false;
    gDayPhase = 0.05f;

    // Restore escape target in case it was overwritten in a previous session
    shopTargetX[5] = ESCAPE_X;
    shopTargetY[5] = ESCAPE_Y;

    thiefX = 680.f; thiefY = 210.f;
    thiefAtShop = false; thiefPhase = 0.f; thiefTargetShop = 3;

    dogX = 120.f; dogY = 195.f;
    dogBarking = false; dogBarkTimer = 0.f; dogLegPhase = 0.f;

    watchmanX = 1100.f; watchmanY = 200.f;
    watchmanAlerted = false; watchmanLeg = 0.f;

    gameResultTimer = 0.f;
    dogMoveUp = dogMoveDown = dogMoveLeft = dogMoveRight = false;
}

void updateGameLogic(float dt) {
    if (gGameState != GAME_ACTIVE) {
        if (gGameState == GAME_WIN || gGameState == GAME_OVER)
            gameResultTimer += dt;
        return;
    }

    gGameTimer += dt;
    if (gGameTimer >= GAME_TIME_LIMIT) { gGameState = GAME_OVER; gameResultTimer = 0.f; return; }

    // ── Thief AI: moves between shop targets, speeds up over time ──
    float targetX = shopTargetX[thiefTargetShop];
    float targetY = shopTargetY[thiefTargetShop];
    float tdx = targetX - thiefX, tdy = targetY - thiefY;
    float tdist = sqrtf(tdx * tdx + tdy * tdy);
    float thiefSpeed = 0.6f + (gGameTimer / GAME_TIME_LIMIT) * 0.9f;

    if (!thiefAtShop) {
        if (tdist > 12.f) {
            thiefX += (tdx / tdist) * thiefSpeed * dt * 60.f;
            thiefY += (tdy / tdist) * thiefSpeed * dt * 60.f;
            thiefPhase += 0.15f;
        }
        else {
            thiefAtShop = true;
        }
    }
    else {
        // Linger at shop then move to the next target
        static float lingerTimer = 0.f;
        lingerTimer += dt;
        if (lingerTimer > 2.5f) {
            lingerTimer = 0.f;
            thiefAtShop = false;
            thiefTargetShop = (thiefTargetShop + 1) % 6;
            // After 60% of time, thief makes a run for the exit
            if (gGameTimer > GAME_TIME_LIMIT * 0.6f) {
                shopTargetX[5] = (float)(WIN_W + 100);
                shopTargetY[5] = 180.f;
                thiefTargetShop = 5;
            }
        }
    }

    // ── [A2] Manual dog control via arrow keys ──
    float dogSpeed = 3.2f;
    bool moving = false;
    if (dogMoveLeft) { dogX -= dogSpeed; moving = true; }
    if (dogMoveRight) { dogX += dogSpeed; moving = true; }
    if (dogMoveUp) { dogY += dogSpeed; moving = true; }
    if (dogMoveDown) { dogY -= dogSpeed; moving = true; }
    if (moving) dogLegPhase += 0.18f;

    // Clamp dog to visible play area
    if (dogX < 10)          dogX = 10;
    if (dogX > WIN_W - 20)    dogX = (float)(WIN_W - 20);
    if (dogY < 130)         dogY = 130;
    if (dogY > 350)         dogY = 350;

    // ── Catch check: bark → alert watchman → arrest thief ──
    float ddx = thiefX - dogX, ddy = thiefY - dogY;
    float dogDist = sqrtf(ddx * ddx + ddy * ddy);

    if (dogDist < 55.f) {
        dogBarking = true;
        dogBarkTimer += dt;
        if (dogBarkTimer > 1.0f) {
            watchmanAlerted = true;
            float wdx = thiefX - watchmanX, wdy = thiefY - watchmanY;
            float wdist = sqrtf(wdx * wdx + wdy * wdy);
            if (wdist > 18.f) {
                watchmanX += (wdx / wdist) * 1.8f * dt * 60.f;
                watchmanY += (wdy / wdist) * 1.8f * dt * 60.f;
                watchmanLeg += 0.20f;
            }
            else {
                gGameState = GAME_WIN; gameResultTimer = 0.f;
            }
        }
    }
    else {
        dogBarking = false; dogBarkTimer = 0.f;
        if (!watchmanAlerted) { watchmanX += sinf(gTime * 0.4f) * 0.5f; watchmanLeg += 0.05f; }
    }
}

// ══════════════════════════════════════════════════════════════════
//  INIT
// ══════════════════════════════════════════════════════════════════
void initParticles() {
    for (int i = 0;i < 200;i++) {
        rainDrop[i][0] = (float)(rand() % WIN_W);
        rainDrop[i][1] = (float)(rand() % WIN_H);
        rainDrop[i][2] = 4.f + ((float)rand() / RAND_MAX) * 6.f;
    }
    for (int i = 0;i < 20;i++) {
        fireflyBaseX[i] = 50.f + (float)(rand() % (WIN_W - 100));
        fireflyBaseY[i] = 150.f + (float)(rand() % 200);
        fireflyX[i] = fireflyBaseX[i]; fireflyY[i] = fireflyBaseY[i];
        fireflyPhase[i] = (float)rand() / (float)RAND_MAX * 6.28f;
    }
}

// ══════════════════════════════════════════════════════════════════
//  TIMER — called every 16 ms (~60 fps)
// ══════════════════════════════════════════════════════════════════
void update(int) {
    // River vessels scroll independently of game state/pause
    riverBoatX += riverBoatSpeed * gSpeed;
    if (riverBoatX > WIN_W + 50) riverBoatX = -100;
    shipX += 0.5f * gSpeed;
    if (shipX > WIN_W + 200) shipX = -300;
    pirateX -= 0.6f * gSpeed;
    if (pirateX < -300) pirateX = (float)(WIN_W + 200);

    if (!gPaused) {
        float dt = 0.016f;
        float s = gSpeed;
        gTime += dt * s;

        if (gAutoCycle) { gDayPhase += 0.0001f * s; if (gDayPhase > 1.f) gDayPhase = 0.f; }

        gWindStrength = 1.5f + 1.5f * sinf(gTime * 0.3f);
        if (gRain) gWindStrength *= 2.5f;

        if (isDawn() || isDusk()) fogDensity = fminf(fogDensity + 0.005f, 0.6f);
        else                    fogDensity = fmaxf(fogDensity - 0.01f, 0.f);

        if (gGameState == GAME_IDLE) {
            rickshawX += 1.8f * s; if (rickshawX > WIN_W + 230) rickshawX = -260.f;
            bullockX += 0.85f * s; if (bullockX > WIN_W + 490) bullockX = -530.f;
        }

        for (int i = 0;i < 3;i++) { cloudX[i] += (0.20f + i * 0.06f) * s; if (cloudX[i] > WIN_W + 70) cloudX[i] = -320.f; }
        for (int i = 0;i < 5;i++) { birdX[i] += (0.75f + i * 0.18f) * s; if (birdX[i] > WIN_W + 30) birdX[i] = -70.f; }

        if (gRain) {
            for (int i = 0;i < 200;i++) {
                rainDrop[i][1] -= rainDrop[i][2] * s;
                rainDrop[i][0] -= 1.5f * s;
                if (rainDrop[i][1] < 128) {
                    rainDrop[i][1] = (float)WIN_H;
                    rainDrop[i][0] = (float)(rand() % WIN_W);
                }
            }
        }

        for (int i = 0;i < 20;i++) {
            fireflyX[i] += sinf(gTime * 0.7f + i) * 0.4f * s;
            fireflyY[i] += cosf(gTime * 0.5f + i * 1.3f) * 0.3f * s;
            fireflyPhase[i] += 0.08f * s;
            if (fireflyX[i] < 10)        fireflyX[i] = 10;
            if (fireflyX[i] > WIN_W - 10)  fireflyX[i] = (float)(WIN_W - 10);
            if (fireflyY[i] < 140)       fireflyY[i] = 140;
            if (fireflyY[i] > 360)       fireflyY[i] = 360;
        }

        if (!shootActive && isNight() && (rand() % 500 == 0)) {
            shootActive = true; shootX = (float)WIN_W; shootY = 480.f + (float)(rand() % 150);
        }
        if (shootActive) {
            shootX -= 8 * s; shootY -= 3 * s;
            if (shootX < 0 || shootY < 100) { shootActive = false; shootX = -100.f; }
        }

        wheelAngle += 0.08f * s;
        rickLeg += 0.09f * s;
        sunAngle += 0.0008f * s;
        flagWave += 0.05f * s;
        starPhase += 0.02f * s;
        stringLightPhase += 0.04f * s;
        lampFlicker += 0.12f * s;

        updateFootballScene(dt);
        updateGameLogic(dt * s);
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ══════════════════════════════════════════════════════════════════
//  INPUT
// ══════════════════════════════════════════════════════════════════
void keyboard(unsigned char k, int, int) {
    if (k == 27) {
        if (gGameState != GAME_IDLE) {
            gGameState = GAME_IDLE; gAutoCycle = true;
            dogMoveUp = dogMoveDown = dogMoveLeft = dogMoveRight = false;
        }
        else exit(0);
    }
    if (k == ' ') gPaused = !gPaused;
    if (k == 'r' || k == 'R') gRain = !gRain;
    if (k == 'n' || k == 'N') { gDayPhase = 0.05f; gAutoCycle = false; }
    if (k == 'd' || k == 'D') { gDayPhase = 0.5f;  gAutoCycle = false; }
    if (k == 't' || k == 'T') gAutoCycle = !gAutoCycle;
    if (k == 'g' || k == 'G') startGameMode();
}

void specialKeys(int k, int, int) {
    if (gGameState == GAME_ACTIVE) {
        // Arrow keys steer the dog in game mode
        if (k == GLUT_KEY_LEFT)  dogMoveLeft = true;
        if (k == GLUT_KEY_RIGHT) dogMoveRight = true;
        if (k == GLUT_KEY_UP)    dogMoveUp = true;
        if (k == GLUT_KEY_DOWN)  dogMoveDown = true;
    }
    else {
        if (k == GLUT_KEY_UP && gSpeed < 5.f)    gSpeed += 0.25f;
        if (k == GLUT_KEY_DOWN && gSpeed > 0.25f)  gSpeed -= 0.25f;
    }
}

void specialKeysUp(int k, int, int) {
    if (k == GLUT_KEY_LEFT)  dogMoveLeft = false;
    if (k == GLUT_KEY_RIGHT) dogMoveRight = false;
    if (k == GLUT_KEY_UP)    dogMoveUp = false;
    if (k == GLUT_KEY_DOWN)  dogMoveDown = false;
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    srand(42);
    initParticles();
    initFootballKids();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(50, 30);
    glutCreateWindow("Bangla Haat Bazar");

    glClearColor(0.34f, 0.66f, 0.92f, 1.f);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glPointSize(2.f);
    PlaySound("bazar.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutSpecialUpFunc(specialKeysUp);
    glutTimerFunc(16, update, 0);

    printf("\n=== Bangla Haat Bazar ===\n");
    printf("SPACE=Pause  R=Rain  N=Night  D=Day  T=AutoCycle  G=GameMode  ESC=Quit/Reset\n\n");
    printf("GAME MODE (Press G):\n");
    printf("  ARROW KEYS = Move the dog\n");
    printf("  Get close to the thief -> dog barks -> watchman arrests!\n");
    printf("  20 second time limit. ESC = exit, G = restart.\n\n");
    printf("Arrow keys OUTSIDE game mode = Speed up/down\n");

    glutMainLoop();
    return 0;
}