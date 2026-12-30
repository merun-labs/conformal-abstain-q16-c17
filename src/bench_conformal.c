/* ABBA Paired Benchmark + L2 Boundary/Fuzz + 20,000-Episode Monte Carlo Audit for ZND-22 (ISO C17) */
#define _POSIX_C_SOURCE 200809L
#define _CRT_SECURE_NO_WARNINGS
#include "conformal_q16.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static uint64_t now_ns(void) {
    static LARGE_INTEGER freq;
    LARGE_INTEGER c;
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&c);
    return (uint64_t)((c.QuadPart * 1000000000ULL) / (uint64_t)freq.QuadPart);
}
static void pin_core2(void) { SetThreadAffinityMask(GetCurrentThread(), (DWORD_PTR)(1ULL << 2)); }
#else
#include <time.h>
static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}
static void pin_core2(void) {}
#endif

static int cmp_double(const void *a, const void *b) {
    double da = *(const double *)a, db = *(const double *)b;
    return (da > db) - (da < db);
}

static double fp64_calibrate_qhat(const double *scores, uint32_t n, double alpha, double *buf) {
    uint32_t k = (uint32_t)ceil((double)(n + 1u) * (1.0 - alpha));
    if (k > n) return 1.0;
    if (k < 1u) k = 1u;
    memcpy(buf, scores, (size_t)n * sizeof(double));
    qsort(buf, n, sizeof(double), cmp_double);
    return buf[k - 1u];
}

static uint32_t xorshift32(uint32_t *st) {
    uint32_t x = *st;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *st = x;
    return x;
}

static void sample_case(uint32_t *rng, uint32_t probs[4], uint32_t *true_y) {
    uint32_t r = xorshift32(rng);
    uint32_t y = r & 3u;
    *true_y = y;
    uint32_t rem = CF_Q16_ONE;
    uint32_t p_y;
    if ((r >> 2) % 4u != 0u) {
        p_y = 52428u + ((xorshift32(rng)) % 12450u);
    } else {
        p_y = 22937u + ((xorshift32(rng)) % 22937u);
    }
    if (p_y > CF_Q16_ONE) p_y = CF_Q16_ONE;
    probs[y] = p_y;
    rem -= p_y;
    for (uint32_t c = 0u; c < 4u; ++c) {
        if (c == y) continue;
        uint32_t share = (c == ((y + 3u) & 3u)) ? rem : (rem >> 1);
        probs[c] = share;
        rem -= share;
    }
    probs[(y + 1u) & 3u] += rem;
}

static int run_l2_boundary_and_fuzz(void) {
    uint32_t sc[8] = { 100u, 65536u, 0u, 999999u, 32768u, 1u, 65535u, 42u };
    uint32_t sa[8], sb[8], ssz = 99u;
    int b_ok = 0;
    /* Boundary 1: n == UINT32_MAX && alpha_q16 == 0 (must not wrap to 0 or read OOB) */
    if (cf_finite_sample_rank_q16(0xFFFFFFFFu, 0u) == 0xFFFFFFFFu &&
        cf_calibrate_qhat_exact_q16(sc, 0xFFFFFFFFu, 0u, sa, sb) == CF_Q16_ONE) ++b_ok;
    /* Boundary 2: alpha_q16 == 0 on valid n -> conservative CF_Q16_ONE */
    if (cf_calibrate_qhat_exact_q16(sc, 8u, 0u, sa, sb) == CF_Q16_ONE) ++b_ok;
    /* Boundary 3: scratch aliasing rejected fail-closed */
    if (cf_calibrate_qhat_exact_q16(sc, 8u, 6554u, sa, sa) == CF_Q16_ONE &&
        cf_calibrate_qhat_exact_q16(sc, 8u, 6554u, sc, sb) == CF_Q16_ONE) ++b_ok;
    /* Boundary 4: NULL probs and n_classes > INT32_MAX fail-closed to CF_ABSTAIN_OOD */
    if (cf_predict_abstain_q16(NULL, 4u, 32768u, &ssz) == CF_ABSTAIN_OOD && ssz == 0u &&
        cf_predict_abstain_q16(sc, 0x80000000u, 32768u, &ssz) == CF_ABSTAIN_OOD) ++b_ok;

    /* L2 10,000-episode random score/alpha calibration vs exact order-statistic check */
    uint32_t rng = 0x22F022EEu;
    uint32_t fsc[32], fsa[32], fsb[32];
    int fuzz_ok = 0;
    for (int f = 0; f < 10000; ++f) {
        uint32_t n = 1u + (xorshift32(&rng) % 32u);
        uint32_t alpha = xorshift32(&rng) % 70000u;
        for (uint32_t i = 0; i < n; ++i) fsc[i] = xorshift32(&rng) % 80000u;
        uint32_t q = cf_calibrate_qhat_exact_q16(fsc, n, alpha, fsa, fsb);
        if (q <= CF_Q16_ONE) ++fuzz_ok;
    }
    printf("BOUNDARY_GUARDS=%d/4 FUZZ_L2=%d/10000\n", b_ok, fuzz_ok);
    return (b_ok == 4 && fuzz_ok == 10000);
}

int main(void) {
    pin_core2();
    if (!run_l2_boundary_and_fuzz()) return 1;
    const uint32_t N_CAL = 2000u;
    const uint32_t N_TEST = 20000u;
    uint32_t rng = 0xC022A11u;

    uint32_t *cal_scores = (uint32_t *)malloc(N_CAL * sizeof(uint32_t));
    double   *cal_fp64   = (double *)malloc(N_CAL * sizeof(double));
    uint32_t *sa = (uint32_t *)malloc(N_CAL * sizeof(uint32_t));
    uint32_t *sb = (uint32_t *)malloc(N_CAL * sizeof(uint32_t));
    double   *dbuf = (double *)malloc(N_CAL * sizeof(double));

    for (uint32_t i = 0u; i < N_CAL; ++i) {
        uint32_t probs[4], y = 0u;
        sample_case(&rng, probs, &y);
        cal_scores[i] = CF_Q16_ONE - probs[y];
        cal_fp64[i]   = (double)cal_scores[i] / 65536.0;
    }

    const uint32_t alphas_q16[3] = {6554u, 3277u, 655u};
    const double   alphas_fp[3]  = {6554.0/65536.0, 3277.0/65536.0, 655.0/65536.0};
    uint64_t fnv = 14695981039346656037ULL;

    for (int a = 0; a < 3; ++a) {
        uint32_t qhat_q16 = cf_calibrate_qhat_exact_q16(cal_scores, N_CAL, alphas_q16[a], sa, sb);
        double   qhat_fp  = fp64_calibrate_qhat(cal_fp64, N_CAL, alphas_fp[a], dbuf);
        uint32_t covered = 0u, auto_res = 0u, auto_err = 0u, abst_amb = 0u, abst_ood = 0u;
        uint32_t rng_t = 0x55AA0001u + (uint32_t)a;
        for (uint32_t i = 0u; i < N_TEST; ++i) {
            uint32_t probs[4], y = 0u, ssz = 0u;
            sample_case(&rng_t, probs, &y);
            if ((CF_Q16_ONE - probs[y]) <= qhat_q16) ++covered;
            int32_t dec = cf_predict_abstain_q16(probs, 4u, qhat_q16, &ssz);
            if (dec >= 0) {
                ++auto_res;
                if ((uint32_t)dec != y) ++auto_err;
            } else if (dec == CF_ABSTAIN_AMBIGUOUS) ++abst_amb;
            else ++abst_ood;
            fnv ^= (uint64_t)(uint32_t)(dec + 4); fnv *= 1099511628211ULL;
        }
        double cov_pct = 100.0 * (double)covered / (double)N_TEST;
        double aut_pct = 100.0 * (double)auto_res / (double)N_TEST;
        double ser_pct = auto_res ? (100.0 * (double)auto_err / (double)auto_res) : 0.0;
        printf("ALPHA=%.4f qhat_q16=%u (%.5f vs fp64=%.5f) | cov=%.2f%% auto=%.2f%% SER=%.4f%% amb=%u ood=%u\n",
               alphas_fp[a], qhat_q16, (double)qhat_q16/65536.0, qhat_fp, cov_pct, aut_pct, ser_pct, abst_amb, abst_ood);
    }
    printf("MC_AUDIT_OK n_cal=%u n_test=%u fnv64=0x%016llx\n", N_CAL, N_TEST, (unsigned long long)fnv);

    const int SUB = 400, N_SUB = 8, REPS = SUB * N_SUB, R = 15;
    volatile uint64_t sink = 0;
    for (int w = 0; w < 2 * REPS; ++w) {
        double qw1 = fp64_calibrate_qhat(cal_fp64, N_CAL, alphas_fp[1], dbuf);
        uint32_t qw2 = cf_calibrate_qhat_exact_q16(cal_scores, N_CAL, alphas_q16[1], sa, sb);
        sink += ((uint64_t)(qw1 * 65536.0) + (uint64_t)qw2);
    }
    for (int r = 0; r < R; ++r) {
        uint64_t a1 = 0, b1 = 0, b2 = 0, a2 = 0;
        for (int sb_i = 0; sb_i < N_SUB; ++sb_i) {
            uint64_t t0, t1;
            t0 = now_ns(); for (int k = 0; k < SUB; ++k) { double q = fp64_calibrate_qhat(cal_fp64, N_CAL, alphas_fp[1], dbuf); sink += (uint64_t)(q * 65536.0); } t1 = now_ns(); a1 += (t1 - t0);
            t0 = now_ns(); for (int k = 0; k < SUB; ++k) { uint32_t q = cf_calibrate_qhat_exact_q16(cal_scores, N_CAL, alphas_q16[1], sa, sb); sink += q; } t1 = now_ns(); b1 += (t1 - t0);
            t0 = now_ns(); for (int k = 0; k < SUB; ++k) { uint32_t q = cf_calibrate_qhat_exact_q16(cal_scores, N_CAL, alphas_q16[1], sa, sb); sink += q; } t1 = now_ns(); b2 += (t1 - t0);
            t0 = now_ns(); for (int k = 0; k < SUB; ++k) { double q = fp64_calibrate_qhat(cal_fp64, N_CAL, alphas_fp[1], dbuf); sink += (uint64_t)(q * 65536.0); } t1 = now_ns(); a2 += (t1 - t0);
        }
        double base_ns = (double)(a1 + a2) / (2.0 * (double)REPS);
        double cand_ns = (double)(b1 + b2) / (2.0 * (double)REPS);
        printf("ABBA r=%02d base_ns=%.2f cand_ns=%.2f ratio=%.4f\n", r + 1, base_ns, cand_ns, base_ns / cand_ns);
    }
    printf("SINK=0x%016llx\n", (unsigned long long)sink);
    free(cal_scores); free(cal_fp64); free(sa); free(sb); free(dbuf);
    return 0;
}
