/* h1 - GABBA: hardcore. Half of it is the kick, played as notes: a sine that falls from high up onto
 * the key's own pitch, driven until it is nearly square, so every key is a kick tuned to it and a run of
 * them is a bassline. The other half is the rave's leads: the hoover, the screech, the stab and the
 * alarm, driven the same way. The picture is a festival at night: a small DJ on a stage and the crowd
 * in front, every note a light and the people under it jumping (more at the picture, below).
 *
 *   K1 PUNCH   how far the kick falls (the leads: their swoop)       the crowd jumps higher
 *   K2 DRIVE   how hard it is clipped                                flames from the front of the stage
 *   K3 TAIL    how long the kick rings (the leads: their sweep)      the lights stay on longer
 *   K4 TONE    dark to harsh                                         the lights burn brighter
 *
 * THUNDER is the kick, DOOM a slow one far down, SPEED a short one that is all punch, TERROR one torn up
 * with noise and crushed. HOOVER is two swept saws and a swoop (LAVA's, harder), SCREECH a saw through a
 * squealing filter that falls, STAB a short chord of three, ALARM a siren.
 */
#include "internal.h"
#include "dsp.h"

enum { THUNDER, HOOVER, SCREECH, STAB, DOOM, SPEED, ALARM, TERROR };
#define KICK(a) ((a) == THUNDER || (a) == DOOM || (a) == SPEED || (a) == TERROR)

/* ---- sound ------------------------------------------------------------------------------ */
static struct {
    int algo;
    f32 punch, drive, tail, tone, pwm;
} G;
static f32 pwm_ph;

static void gabba_block(const Blk *b)
{
    G.algo = b->algo;
    G.punch = b->k[0];
    G.drive = b->k[1];
    G.tail = b->k[2];
    G.tone = b->k[3];
    pwm_ph = fractf(pwm_ph + 0.43f * b->step);   /* HOOVER's sweep, slow and not in time */
    G.pwm = 0.5f + (0.1f + 0.3f * b->k[2]) * tsin(pwm_ph);
}

static void gabba_note(Voice *v, const Blk *b)
{
    (void)b;
    if (!v->u[0]) v->u[0] = 0x6ABBA6ABu + v->idx * 7919u;
    if (KICK(G.algo) || v->env < 0.001f) {       /* a kick starts at the top of its sine every time */
        v->ph[0] = 0.0f;
        v->ph[1] = v->r1;
        v->ph[2] = v->r2;
        v->s[3] = v->s[4] = 0.0f;
    }
    if (v->env < 0.001f)
        v->s[0] = v->s[1] = v->s[2] = 0.0f;
}

/* the clip: soft into hard, so a driven sine goes square with its corners still round */
static inline f32 clip(f32 x)
{
    x = x / (1.0f + absf(x)) * 1.6f;
    return clampf(x, -1.0f, 1.0f);
}

static void gabba_render(Voice *v, const Blk *b, f32 *out, int n)
{
    Svf f;
    int algo = G.algo, i;
    f32 t0 = v->age, t1 = v->age + (f32)n * b->isr, pitch = v->pitch + b->bend, drive, cut, q = 0.7f, amp0 = 1.0f, amp1 = 1.0f;
    f32 d0, d1, dd, d, pa = v->ph[0], pb = v->ph[1], pc = v->ph[2], click = 0.0f, nz = 0.0f, crush = 0.0f;

    if (KICK(algo)) {
        /* the fall: from PUNCH's height onto the note, two octaves down, in a curve (a sweep of the
         * frequency, worked out at each end of the block and run straight between) */
        f32 top = 18.0f + 42.0f * G.punch, rate = 34.0f, len = 0.07f + 1.3f * G.tail * G.tail;
        pitch -= 24.0f;
        if (algo == DOOM) { pitch -= 5.0f; rate = 13.0f; len *= 2.2f; top *= 0.8f; }
        if (algo == SPEED) { rate = 70.0f; len *= 0.35f; top += 12.0f; }
        d0 = mtof(pitch + top * exp2fx(-t0 * rate)) * b->isr;
        d1 = mtof(pitch + top * exp2fx(-t1 * rate)) * b->isr;
        amp0 = exp2fx(-t0 / len);                /* the tail */
        amp1 = exp2fx(-t1 / len);
        drive = 1.5f + 40.0f * G.drive * G.drive;
        cut = 120.0f * exp2fx(G.tone * 6.8f);
        click = G.punch * 0.9f * exp2fx(-t0 * 260.0f);
        if (algo == TERROR) { nz = 0.12f + 0.25f * G.tone; crush = 0.25f + 0.6f * G.tone; }
        if (algo == DOOM) cut *= 0.55f;
    } else {
        f32 swoop = 0.0f;
        pitch -= 12.0f;
        drive = 1.0f + 9.0f * G.drive * G.drive;
        cut = 300.0f * exp2fx(G.tone * 5.6f);
        switch (algo) {
        case HOOVER:                             /* a swoop up into the note */
            swoop = -(3.0f + 9.0f * G.punch) * exp2fx(-t0 * 12.0f);
            break;
        case SCREECH:                            /* the filter squeals high, then falls on TAIL's time */
            q = 7.0f;
            cut = mtof(pitch + 12.0f) * (1.5f + (6.0f + 10.0f * G.punch) * exp2fx(-t0 * (1.5f + 10.0f * (1.0f - G.tail))))
                  * exp2fx((G.tone - 0.5f) * 1.5f);
            pitch += 12.0f;
            break;
        case STAB:                               /* short: gone on TAIL's time, held or not */
            amp0 = exp2fx(-t0 / (0.08f + 0.6f * G.tail));
            amp1 = exp2fx(-t1 / (0.08f + 0.6f * G.tail));
            cut *= 0.6f + 2.5f * G.punch * exp2fx(-t0 * 18.0f);
            q = 1.6f;
            break;
        case ALARM:                              /* the siren: a fast wail, faster with PUNCH, rising on TAIL */
            swoop = (0.8f + 1.2f * G.tail) * tsin(t0 * (5.0f + 9.0f * G.punch)) + 2.0f * G.tail * minf(t0, 1.0f);
            pitch += 12.0f;
            break;
        default: break;
        }
        d0 = d1 = minf(mtof(pitch + swoop) * b->isr, 0.3f);
    }
    svf_set(&f, minf(cut, 0.45f * b->sr), q, b->isr);
    dd = (d1 - d0) / (f32)n;
    d = d0;

    for (i = 0; i < n; i++) {
        f32 x, lo, bp, a = amp0 + (amp1 - amp0) * ((f32)i / (f32)n);
        switch (algo) {
        default:                                 /* the kicks */
            x = tsin(pa) * drive;
            if (click > 0.0f)
                x += noise_s(&v->u[0]) * click * drive * 0.5f;
            if (nz > 0.0f)
                x += noise_s(&v->u[0]) * nz * drive;
            x = clip(x) * a;
            if (crush > 0.0f) {                  /* TERROR: held for a while, a few steps deep */
                v->s[4] += 1.0f;
                if (v->s[4] >= 1.0f + 10.0f * crush) {
                    v->s[4] = 0.0f;
                    v->s[3] = (f32)ifloor(x * (14.0f - 10.0f * crush) + 0.5f) / (14.0f - 10.0f * crush);
                }
                x = v->s[3];
            }
            break;
        case HOOVER: {                           /* two PWM saws a little apart */
            f32 qa = pa + G.pwm, qb = pb + (1.0f - G.pwm), d2 = d * 1.012f;
            if (qa >= 1.0f) qa -= 1.0f;
            if (qb >= 1.0f) qb -= 1.0f;
            x = (saw_bl(pa, d) + saw_bl(qa, d) + saw_bl(pb, d2) + saw_bl(qb, d2)) * 0.3f;
            x = clip(x * drive);
            pb += d2; if (pb >= 1.0f) pb -= 1.0f;
            break;
        }
        case SCREECH:
            x = saw_bl(pa, d) * 0.8f;
            break;
        case STAB: {                             /* the note, a fifth and an octave over it */
            f32 d2 = d * 1.4983f, d3 = d * 2.0f * 1.003f;
            x = (pulse_bl(pa, d, 0.5f) + pulse_bl(pb, d2, 0.42f) + saw_bl(pc, minf(d3, 0.4f))) * 0.4f;
            x = clip(x * drive) * a;
            pb += d2; if (pb >= 1.0f) pb -= 1.0f;
            pc += d3; if (pc >= 1.0f) pc -= 1.0f;
            break;
        }
        case ALARM:
            x = clip(pulse_bl(pa, d, 0.5f) * drive * 0.7f);
            break;
        }
        SVF_TICK(f, &v->s[0], x, lo, bp);
        x = algo == SCREECH ? clip((bp * 0.9f + lo * 0.3f) * drive) : lo;
        v->s[2] += (x - v->s[2]) * 0.0008f;      /* no DC */
        out[i] = (x - v->s[2]) * 0.8f;
        pa += d; if (pa >= 1.0f) pa -= 1.0f;
        d += dd;
    }
    v->ph[0] = pa; v->ph[1] = pb; v->ph[2] = pc;
}

/* ---- picture ---------------------------------------------------------------------------- *
 * The festival at night: a stage with a small DJ at the decks and the crowd in front, dark against it.
 * At rest the DJ nods, the crowd sways and the stars twinkle. A note fires the light at its pitch (low
 * notes on the left, high on the right) and the people under it jump with their arms up; a kick (the
 * kicks are THUNDER, DOOM, SPEED and TERROR) puts the DJ's fist up and flashes the screen, and the crowd
 * bounces. The screen behind the DJ shows what is playing, its wave. Each algorithm is its own stage: THUNDER the main stage, HOOVER a big top, SCREECH lasers
 * from the booth, STAB three screens, DOOM a gothic arch in fog, SPEED strobes over a pit that never
 * stops, ALARM beacons on the truss, TERROR a bent truss on fire.
 *   PUNCH  how high the crowd jumps
 *   DRIVE  flames up from the front of the stage
 *   TAIL   how long the lights stay on
 *   TONE   the lighting: a dark, moody stage .. one washed in light, the fixtures haloed, the beams wide
 *          and bright, and the lights beside a note's firing with it
 * What stands in front is solid: each person, the DJ and the booth black out what is behind them before
 * their line is drawn, so no two outlines show through each other. */
#define NPPL 40
#define NLIT 6
#define NLASER 6
#define DECK 150.0f
#define SL 44.0f
#define SR 196.0f
static struct { uint8_t x, y, r10, cap; f32 j, jv, arms; } ppl[NPPL];
static uint8_t nppl;
static f32 lit[NLIT], dj, scr, pyro, spin, spinv;
static struct { f32 x, y, v; } laser[NLASER];
static uint32_t seen_g[NVOICE];
static f32 tt;

static void crowd_make(void)
{
    static const uint8_t ROW[3][3] = {{198, 60, 155}, {214, 75, 190}, {232, 90, 220}};   /* y, radius*10, spacing*10 */
    uint32_t s = 0x6ABBAu;
    int r;
    nppl = 0;
    for (r = 0; r < 3; r++) {
        f32 x = (r & 1) ? 2.0f : (f32)ROW[r][2] * 0.05f;
        for (; x < 244.0f && nppl < NPPL; x += (f32)ROW[r][2] * 0.1f) {
            ppl[nppl].x = (uint8_t)clampf(x + (rng_f(&s) - 0.5f) * 4.0f, 0.0f, 255.0f);
            ppl[nppl].y = (uint8_t)((f32)ROW[r][0] + (rng_f(&s) - 0.5f) * 3.0f);
            ppl[nppl].r10 = (uint8_t)((f32)ROW[r][1] * (0.85f + 0.3f * rng_f(&s)));
            ppl[nppl].cap = rng_f(&s) < 0.18f;
            ppl[nppl].j = ppl[nppl].jv = ppl[nppl].arms = 0.0f;
            nppl++;
        }
    }
}

static int nlit(int algo) { return algo == STAB ? 3 : NLIT; }
static f32 lit_x(int algo, int i) { return 56.0f + (f32)i * (128.0f / (f32)(nlit(algo) - 1)); }
static f32 top_y(int algo, f32 x)                /* where the lights hang */
{
    if (algo == HOOVER) return 40.0f + absf(x - 120.0f) * 0.5f;
    if (algo == DOOM) return 50.0f;
    if (algo == TERROR) return 48.0f + 8.0f * (1.0f - (x - SL) / (SR - SL));
    return 48.0f;
}

static void box_o(f32 x, f32 y, f32 w, f32 h, f32 lw, f32 a)
{
    f32 xy[8] = {x, y, x + w, y, x + w, y + h, x, y + h};
    g_poly(xy, 4, 1, lw, a);
}

/* something solid: its shape blacked out (what is behind it gone), then drawn */
static void solid_poly(const f32 *xy, int n, f32 lw, f32 a)
{
    g_mode(G_PAINT);
    g_fill(xy, n, 0.0f);
    g_mode(G_MAX);
    g_poly(xy, n, 1, lw, a);
}

static void solid_disc(f32 x, f32 y, f32 r, f32 lw, f32 a)
{
    g_mode(G_PAINT);
    g_disc(x, y, r + lw * 0.5f, 0.0f);
    g_mode(G_MAX);
    g_ring(x, y, r, lw, a);
}

static void stage(int algo, f32 t, const f32 *scope, int scope_pos)
{
    int i;
    if (algo == HOOVER) {                        /* a big top: the canvas in stripes from its peak */
        f32 xy[6] = {SL - 8.0f, DECK - 4.0f, 120.0f, 18.0f, SR + 8.0f, DECK - 4.0f};
        g_poly(xy, 3, 0, 2.2f, 0.85f);
        for (i = 1; i < 6; i++) {
            f32 x0 = SL - 8.0f + (f32)i * (SR - SL + 16.0f) / 6.0f;
            g_line(120.0f, 22.0f, x0, DECK - 56.0f + absf((f32)(i - 3)) * 6.0f, 1.0f, 0.35f);
        }
    } else if (algo == DOOM) {                   /* a gothic arch, twice */
        int k;
        for (k = 0; k < 2; k++) {
            f32 xy[2 * 22], in = (f32)k * 10.0f, a = k ? 0.35f : 0.85f;
            int n = 0, s;
            xy[n++] = SL + in; xy[n++] = DECK;
            for (s = 0; s <= 9; s++) {           /* each side: up and in to the point */
                f32 u = (f32)s / 9.0f, x = SL + in + (120.0f - SL - in) * (1.0f - (1.0f - u) * (1.0f - u)), y = 70.0f + in * 0.4f - (54.0f - in * 0.8f) * u * u;
                xy[n++] = x; xy[n++] = y;
            }
            for (s = 9; s >= 0; s--) {
                f32 u = (f32)s / 9.0f, x = SR - in - (SR - in - 120.0f) * (1.0f - (1.0f - u) * (1.0f - u)), y = 70.0f + in * 0.4f - (54.0f - in * 0.8f) * u * u;
                xy[n++] = x; xy[n++] = y;
            }
            xy[n++] = SR - in; xy[n++] = DECK;
            g_poly(xy, n / 2, 0, k ? 1.0f : 2.4f, a);
        }
    } else {                                     /* the truss: two towers and a beam across, latticed */
        f32 tilt = algo == TERROR ? 8.0f : 0.0f, x;
        g_line(SL, DECK, SL, 40.0f + tilt, 2.4f, 0.85f);
        g_line(SR, DECK, SR, 40.0f, 2.4f, 0.85f);
        g_line(SL - 4.0f, 40.0f + tilt, SR + 4.0f, 40.0f, 2.4f, 0.85f);
        g_line(SL - 4.0f, 48.0f + tilt, SR + 4.0f, 48.0f, 1.4f, 0.6f);
        for (x = SL; x < SR - 1.0f; x += 10.0f) {
            f32 y0 = 40.0f + tilt * (1.0f - (x - SL) / (SR - SL));
            g_line(x, y0, x + 5.0f, y0 + 8.0f, 1.0f, 0.4f);
            g_line(x + 5.0f, y0 + 8.0f, x + 10.0f, y0 - tilt * 10.0f / (SR - SL), 1.0f, 0.4f);
        }
        for (x = 52.0f; x < DECK; x += 10.0f) {
            g_line(SL - 4.0f, x, SL + 4.0f, x + 5.0f, 1.0f, 0.35f);
            g_line(SR - 4.0f, x, SR + 4.0f, x + 5.0f, 1.0f, 0.35f);
        }
        for (i = 0; i < 5; i++) {                /* the speakers hung each side */
            box_o(SL + 12.0f, 56.0f + (f32)i * 9.0f, 10.0f, 7.0f, 1.3f, 0.7f);
            box_o(SR - 22.0f, 56.0f + (f32)i * 9.0f, 10.0f, 7.0f, 1.3f, 0.7f);
        }
    }
    /* the screens: lit with a kick, a slow wave on them at rest */
    if (algo != SPEED) {
        static const uint8_t ONE[1][4] = {{84, 60, 72, 48}}, THREE[3][4] = {{56, 62, 38, 40}, {101, 58, 38, 44}, {146, 62, 38, 40}};
        const uint8_t (*sc)[4] = algo == STAB ? THREE : ONE;
        int ns = algo == STAB ? 3 : 1;
        for (i = 0; i < ns; i++) {
            f32 x = sc[i][0], y = sc[i][1], w = sc[i][2], h = sc[i][3];
            g_mode(G_PAINT);                     /* (solid: the tent's canvas does not show through) */
            g_rect(x - 1.0f, y - 1.0f, w + 2.0f, h + 2.0f, 0.0f);
            g_mode(G_MAX);
            if (scr > 0.02f)
                g_rect(x, y, w, h, scr * 0.7f);
            box_o(x, y, w, h, 1.6f, 0.8f);
            {                                    /* what is playing, on the screen: its wave, hung on a rising
                                                  * zero crossing (a flat line when nothing plays) */
                f32 px = 0.0f, py = 0.0f, gain = h * 0.38f * 30.0f, ca = 0.45f + 0.55f * sat(scr * 1.5f);   /* (over a flash, brighter than it) */
                int k, nstep = (int)(w / 3.0f), start = 0, off = i * 90, stride = KICK(algo) ? (SCOPE_N - 200) / nstep : 3;   /* (a kick is low:
                                                  * the whole of what is kept, for its shape) */
                for (k = 1; k < 200; k++) {
                    f32 p0 = scope[(scope_pos + k - 1) & (SCOPE_N - 1)], p1 = scope[(scope_pos + k) & (SCOPE_N - 1)];
                    if (p0 < 0.0f && p1 >= 0.0f) { start = k; break; }
                }
                for (k = 0; k <= nstep; k++) {
                    f32 nx = x + 2.0f + (w - 4.0f) * (f32)k / (f32)nstep;
                    f32 ny = y + h * 0.5f - clampf(scope[(scope_pos + start + off + k * stride) & (SCOPE_N - 1)] * gain, -h * 0.42f, h * 0.42f);
                    if (k)
                        g_line(px, py, nx, ny, 1.2f, ca);
                    px = nx; py = ny;
                }
            }
        }
    }
}

static void person_draw(int i, f32 t, f32 slow)
{
    f32 r = (f32)ppl[i].r10 * 0.1f, x = (f32)ppl[i].x + 0.7f * tsin(t * 0.18f * slow + (f32)i * 0.382f), y = (f32)ppl[i].y + ppl[i].j;
    f32 lit_a = 0.26f + 0.7f * sat(ppl[i].arms), xy[2 * 11];
    int k;
    if (ppl[i].arms > 0.08f) {                   /* arms up */
        f32 up = ppl[i].arms, hy = y - r * (0.4f + 1.6f * up);
        g_line(x - r * 0.9f, y + r * 0.9f, x - r * 1.4f, hy, r * 0.32f, 0.9f);
        g_line(x + r * 0.9f, y + r * 0.9f, x + r * 1.4f, hy, r * 0.32f, 0.9f);
        g_disc(x - r * 1.4f, hy - r * 0.1f, r * 0.28f, 0.9f);
        g_disc(x + r * 1.4f, hy - r * 0.1f, r * 0.28f, 0.9f);
    }
    for (k = 0; k < 9; k++) {                    /* the shoulders: the top of an ellipse, closed below */
        f32 an = 0.5f + (f32)k / 16.0f;          /* (in turns: west round the top to east) */
        xy[2 * k] = x + r * 1.55f * tsin(an + 0.25f);
        xy[2 * k + 1] = y + r * 1.9f + r * 1.2f * tsin(an);
    }
    xy[18] = x + r * 1.55f; xy[19] = y + r * 3.2f;
    xy[20] = x - r * 1.55f; xy[21] = y + r * 3.2f;
    g_mode(G_PAINT);
    g_fill(xy, 11, 0.0f);
    g_mode(G_MAX);
    g_poly(xy, 9, 0, 1.2f, lit_a);
    solid_disc(x, y, r, 1.3f, lit_a);
    if (ppl[i].cap)
        g_arc(x, y - r * 0.1f, r * 1.02f, 0.53f, 0.97f, 1.3f, 0.3f + 0.6f * sat(ppl[i].arms));
}

static void gabba_draw(const Vis *vis)
{
    f32 dt = vis->dt, punch = vis->k[0], drive = vis->k[1], tail = vis->k[2], tone = vis->k[3];
    f32 mt = smooth01(vis->algo_t), dim = 0.25f + 0.75f * absf(2.0f * mt - 1.0f), t, dec, slow, nod, arm;
    int algo = mt < 0.5f ? vis->algo_prev : vis->algo, i, j, kick = KICK(algo), nl = nlit(algo);

    slow = algo == DOOM ? 0.45f : algo == SPEED ? 1.8f : 1.0f;
    if (vis->fresh || !nppl) {
        crowd_make();
        for (i = 0; i < NVOICE; i++)
            seen_g[i] = vis->v[i].serial;
        for (i = 0; i < NLIT; i++)
            lit[i] = 0.0f;
        for (i = 0; i < NLASER; i++)
            laser[i].v = 0.0f;
        dj = scr = pyro = spinv = 0.0f;
    }
    tt += dt;
    t = tt;

    /* the notes */
    for (i = 0; i < NVOICE; i++) {
        const VVoice *v = &vis->v[i];
        f32 kx = 0.5f, tx, vel = 0.5f + 0.5f * (f32)v->vel / 127.0f;
        if (v->serial == seen_g[i])
            continue;
        seen_g[i] = v->serial;
        if (vis->key_lo < vis->key_hi)
            kx = sat((v->pitch - vis->key_lo) / (vis->key_hi - vis->key_lo));
        tx = 10.0f + kx * 220.0f;
        if (algo == SCREECH) {                   /* a laser from the booth, higher for higher notes */
            for (j = 0; j < NLASER - 1 && laser[j].v > 0.05f; j++)
                ;
            laser[j].x = tx; laser[j].y = 20.0f + (1.0f - kx) * 60.0f; laser[j].v = 1.0f;
        } else if (algo == ALARM)
            spinv += (2.0f + 4.0f * punch) * vel;
        else {
            lit[(int)(kx * (f32)(nl - 1) + 0.5f)] = 1.0f;
            if (algo == STAB) scr = 1.0f;
        }
        for (j = 0; j < nppl; j++) {
            int near = algo == STAB ? (int)((f32)ppl[j].x / 80.0f) == (int)(tx / 80.0f) : absf((f32)ppl[j].x - tx) < 14.0f + 14.0f * punch;
            if (near) {
                ppl[j].jv = minf(ppl[j].jv, -(70.0f + 140.0f * punch) * slow * vel * (0.7f + 0.3f * rng_f(vis->rng)));   /* (a jump, not
                                                  * added to one already going: taps in a row don't launch them) */
                ppl[j].arms = 1.0f;
            }
        }
        if (kick) {
            dj = 1.0f;
            scr = 1.0f;
            for (j = 0; j < nppl; j++)
                if (rng_f(vis->rng) < 0.5f)
                    ppl[j].jv = minf(ppl[j].jv, -(20.0f + 40.0f * punch) * slow * rng_f(vis->rng));
            if (drive > 0.25f || algo == TERROR)
                pyro = maxf(pyro, drive);
        }
    }
    dec = exp2fx(-dt * (6.5f - 5.2f * tail) * slow);
    for (i = 0; i < NLIT; i++) lit[i] *= dec;
    for (i = 0; i < NLASER; i++) laser[i].v *= dec;
    scr *= dec;
    dj *= exp2fx(-dt * 7.0f);
    pyro *= exp2fx(-dt * 5.0f);
    spin += spinv * dt;
    spinv *= exp2fx(-dt * (1.4f + 2.9f * (1.0f - tail)));
    for (i = 0; i < nppl; i++) {
        ppl[i].jv += 900.0f * slow * slow * dt;
        ppl[i].j += ppl[i].jv * dt;
        if (ppl[i].j > 0.0f) ppl[i].j = ppl[i].jv = 0.0f;
        if (ppl[i].j < -30.0f) { ppl[i].j = -30.0f; ppl[i].jv = maxf(ppl[i].jv, 0.0f); }   /* (never higher than a jump) */
        ppl[i].arms *= exp2fx(-dt * (3.6f - 2.6f * tail));
    }

    g_dim(dim);
    /* the stars, twinkling; DOOM's moon */
    {
        uint32_t s = 0x57A25u;
        for (i = 0; i < 16; i++) {
            f32 x = rng_f(&s) * 240.0f, y = rng_f(&s) * 34.0f, ph = rng_f(&s);
            g_disc(x, y, 0.9f, 0.25f + 0.2f * tsin(t * 0.2f + ph));
        }
        if (algo == DOOM) g_ring(204.0f, 22.0f, 8.0f, 1.2f, 0.4f);
    }
    /* TONE: the wash over the stage, there at rest too */
    g_glow(120.0f, 100.0f, 50.0f + 70.0f * tone, (0.04f + 0.3f * tone * tone) * (1.0f + 0.6f * scr));
    g_dim(dim * (0.5f + 0.5f * tone));           /* (a dark stage's lines are dim) */
    stage(algo, t, vis->scope, vis->scope_pos);
    g_dim(dim);

    /* the lights, and their beams down into the crowd */
    if (algo != SCREECH && algo != ALARM)
        for (i = 0; i < nl; i++) {
            f32 x = lit_x(algo, i), y = top_y(algo, x), v = lit[i], bx, nb = 0.0f;
            if (tone > 0.6f) {                   /* TONE up high: the lights beside a note fire with it */
                if (i > 0) nb = maxf(nb, lit[i - 1]);
                if (i < nl - 1) nb = maxf(nb, lit[i + 1]);
                v = maxf(v, nb * (tone - 0.6f) * 2.0f);
            }
            if (v > 0.03f) {
                bx = clampf(x + (x - 120.0f) * 0.9f + (algo == HOOVER ? 40.0f * tsin(t * 0.13f + (f32)i * 0.2f) : 0.0f), 0.0f, 240.0f);
                g_beam(x, y, bx, 236.0f, 2.0f + 3.0f * tone, 14.0f + 40.0f * tone, v * (0.2f + 0.8f * tone), 0.05f * v * tone, 0.6f);
                if (algo == SPEED && v > 0.5f)   /* SPEED: the strobe lights the stage */
                    g_rect(SL - 6.0f, 40.0f, SR - SL + 12.0f, DECK - 40.0f, (v - 0.5f) * 0.3f);
            }
            if (tone > 0.05f)
                g_glow(x, y, 5.0f + 12.0f * tone, (0.1f + 0.5f * v) * tone);
            g_disc(x, y, 3.0f, 0.15f + 0.4f * tone + 0.45f * v);
        }
    if (algo == SCREECH)
        for (i = 0; i < NLASER; i++)
            if (laser[i].v > 0.02f)
                g_line(120.0f, DECK - 18.0f, laser[i].x, laser[i].y, 1.2f + 1.5f * laser[i].v, laser[i].v * (0.3f + 0.7f * tone));
    if (algo == ALARM) {                         /* two beacons on the truss, turning while it sounds */
        f32 e = sat(spinv * 0.33f);
        for (i = 0; i < 2; i++) {
            f32 bx = i ? SR : SL, an = spin * (i ? -1.0f : 1.0f) * 0.16f;
            if (spinv > 0.05f)
                g_beam(bx, 34.0f, bx + 200.0f * tsin(an + 0.25f), 40.0f + 190.0f * absf(tsin(an)), 2.0f, 28.0f, 0.6f * e * (0.4f + 0.6f * tone), 0.0f, 0.6f);
            g_disc(bx, 34.0f, 5.0f, 0.3f + 0.7f * e);
        }
    }

    /* the deck, and the DJ at the decks */
    g_line(SL - 6.0f, DECK, SR + 6.0f, DECK, 2.4f, 0.9f);
    g_line(SL - 6.0f, DECK + 8.0f, SR + 6.0f, DECK + 8.0f, 1.0f, 0.45f);
    nod = tsin(t * (algo == DOOM ? 0.25f : 0.5f)) * 0.8f - dj * 2.0f;
    arm = dj;
    {
        f32 torso[8] = {112.0f, DECK - 22.0f, 128.0f, DECK - 22.0f, 131.0f, DECK - 8.0f, 109.0f, DECK - 8.0f};
        f32 hy = DECK - 29.0f + nod, ex = 136.0f - arm * 4.0f, ey = DECK - 14.0f - arm * 32.0f;
        f32 booth[8] = {98.0f, DECK - 12.0f, 142.0f, DECK - 12.0f, 142.0f, DECK, 98.0f, DECK};
        g_line(128.0f, DECK - 20.0f, 134.0f - arm * 2.0f, DECK - 16.0f - arm * 12.0f, 1.8f, 0.95f);   /* the right arm, behind */
        g_line(134.0f - arm * 2.0f, DECK - 16.0f - arm * 12.0f, ex, ey, 1.8f, 0.95f);
        if (arm > 0.15f) g_disc(ex, ey - 1.0f, 2.2f, 0.95f);
        solid_poly(torso, 4, 1.8f, 0.95f);
        solid_disc(120.0f, hy, 6.0f, 1.8f, 0.95f);
        g_arc(120.0f, hy - 1.0f, 7.5f, 0.55f, 0.95f, 2.0f, 0.95f);   /* the headphones */
        g_disc(112.6f, hy + 1.0f, 2.0f, 0.95f);
        g_disc(127.4f, hy + 1.0f, 2.0f, 0.95f);
        g_line(112.0f, DECK - 20.0f, 104.0f, DECK - 14.0f, 1.8f, 0.95f);
        solid_poly(booth, 4, 1.8f, 0.9f);
        g_ring(108.0f, DECK - 6.0f, 3.2f, 1.2f, 0.7f);
        g_ring(132.0f, DECK - 6.0f, 3.2f, 1.2f, 0.7f);
    }

    if (algo == DOOM)                            /* fog rolling over the front of the stage */
        for (j = 0; j < 3; j++) {
            f32 px = 0.0f, py = DECK + 4.0f + (f32)j * 6.0f, x;
            for (x = 8.0f; x <= 240.0f; x += 8.0f) {
                f32 y = DECK + 4.0f + (f32)j * 6.0f + tsin(x * 0.008f + t * 0.08f + (f32)j * 0.16f) * 2.5f;
                g_line(px, py, x, y, 1.2f, 0.3f);
                px = x; py = y;
            }
        }

    /* the flames: DRIVE's, at the front of the stage, and TERROR's along the top of its bent truss */
    {
        f32 fl = algo == TERROR ? 0.35f + pyro : pyro;
        if (fl > 0.03f) {
            static const uint8_t FX[4] = {46, 194, 90, 150};
            int nf = algo == TERROR ? 4 : 2;
            for (i = 0; i < nf; i++) {
                f32 fx = FX[i], fy = i < 2 ? DECK : top_y(TERROR, fx) - 6.0f;
                f32 h = (14.0f + 46.0f * fl * (0.5f + drive)) * (0.85f + 0.3f * tsin(t * 2.7f + fx));
                f32 xy[10] = {fx - 6.0f, fy, fx - 5.0f, fy - h * 0.45f, fx + 3.0f * tsin(t * 1.4f + fx), fy - h,
                              fx + 5.0f, fy - h * 0.45f, fx + 6.0f, fy};
                g_fill(xy, 5, sat(fl) * 0.85f);
            }
        }
    }

    /* the crowd, from the back row to the front, each one in front of the last */
    for (i = 0; i < nppl; i++)
        person_draw(i, t, slow);
    g_dim(1.0f);
}

const InstDef inst_gabba = {
    "GABBA",
    {255, 70, 40},
    {"PUNCH", "DRIVE", "TAIL", "TONE"},
    {"THUNDER", "HOOVER", "SCREECH", "STAB", "DOOM", "SPEED", "ALARM", "TERROR"},
    {{60, 65, 35, 55}, 0, {0, 40, 100, 12}, {0, 55, 0, 0}, {0, 3, 8, 50}, {0, 3, 1, 60}, {0, 0, 0}},
    0.3f,
    gabba_block, gabba_note, gabba_render, 0, gabba_draw,
};
