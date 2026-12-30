/* Isolated Zero-FP, Division-Free, Zero-Malloc Split Conformal Calibration & Abstention TU (ZND-22) */
#include "conformal_q16.h"

/* Exact finite-sample split-conformal rank k = ceil((n + 1) * (1 - alpha)) using pure shift (0-DIV).
 * alpha_q16 in [1, 65535] represents alpha = alpha_q16 / 65536.
 * Fail-closed saturation: for alpha_q16 == 0 or n == UINT32_MAX, prevents 32-bit wrap to 0.
 */
uint32_t cf_finite_sample_rank_q16(uint32_t n, uint32_t alpha_q16) {
    if (n == 0u) return 1u;
    if (alpha_q16 >= CF_Q16_ONE) return 1u;
    if (alpha_q16 == 0u) return (n == 0xFFFFFFFFu) ? 0xFFFFFFFFu : (n + 1u);
    uint64_t one_minus_a = (uint64_t)(CF_Q16_ONE - alpha_q16);
    uint64_t num = ((uint64_t)n + 1ULL) * one_minus_a;
    uint64_t k = (num + 65535ULL) >> 16; /* exact ceil(num / 65536) without hardware DIV */
    if (k < 1ULL) k = 1ULL;
    uint64_t max_k = (n == 0xFFFFFFFFu) ? 0xFFFFFFFFULL : ((uint64_t)n + 1ULL);
    if (k > max_k) k = max_k;
    return (uint32_t)k;
}

/* 2-pass LSD radix sort over 16-bit nonconformity scores in [0, 65536] using only 1 KiB stack counts */
static void radix_sort_u17(const uint32_t *in, uint32_t n, uint32_t *tmp, uint32_t *out) {
    uint32_t cnt[256];
    /* Pass 0: bits 0..7 */
    for (uint32_t i = 0; i < 256u; ++i) cnt[i] = 0u;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t v = in[i] > CF_Q16_ONE ? CF_Q16_ONE : in[i];
        cnt[v & 0xFFu] += 1u;
    }
    uint32_t sum = 0u;
    for (uint32_t i = 0; i < 256u; ++i) { uint32_t c = cnt[i]; cnt[i] = sum; sum += c; }
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t v = in[i] > CF_Q16_ONE ? CF_Q16_ONE : in[i];
        tmp[cnt[v & 0xFFu]++] = v;
    }

    /* Pass 1: bits 8..16 (values 0..256 -> clamp 256 to 255 bucket with exact post-pass for 65536) */
    uint32_t n_max = 0u;
    for (uint32_t i = 0; i < 256u; ++i) cnt[i] = 0u;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t v = tmp[i];
        if (v == CF_Q16_ONE) ++n_max;
        else cnt[(v >> 8) & 0xFFu] += 1u;
    }
    sum = 0u;
    for (uint32_t i = 0; i < 256u; ++i) { uint32_t c = cnt[i]; cnt[i] = sum; sum += c; }
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t v = tmp[i];
        if (v < CF_Q16_ONE) out[cnt[(v >> 8) & 0xFFu]++] = v;
    }
    for (uint32_t i = 0; i < n_max; ++i) out[sum + i] = CF_Q16_ONE;
}

uint32_t cf_calibrate_qhat_exact_q16(const uint32_t *scores_q16, uint32_t n, uint32_t alpha_q16,
                                     uint32_t *scratch_a, uint32_t *scratch_b) {
    if (!scores_q16 || n == 0u || n == 0xFFFFFFFFu || alpha_q16 == 0u ||
        !scratch_a || !scratch_b || scratch_a == scratch_b || scratch_a == scores_q16) {
        return CF_Q16_ONE;
    }
    uint32_t k = cf_finite_sample_rank_q16(n, alpha_q16);
    if (k == 0u || k > n) return CF_Q16_ONE; /* finite-sample conservative guarantee when (n+1)(1-a) > n */
    radix_sort_u17(scores_q16, n, scratch_a, scratch_b);
    return scratch_b[k - 1u];
}

int32_t cf_predict_abstain_q16(const uint32_t *probs_q16, uint32_t n_classes, uint32_t qhat_q16,
                               uint32_t *out_set_size) {
    if (!probs_q16 || n_classes == 0u || n_classes > 0x7FFFFFFFu) {
        if (out_set_size) *out_set_size = 0u;
        return CF_ABSTAIN_OOD;
    }
    uint32_t sz = 0u;
    int32_t chosen = CF_ABSTAIN_OOD;
    for (uint32_t c = 0u; c < n_classes; ++c) {
        uint32_t p = probs_q16[c] > CF_Q16_ONE ? CF_Q16_ONE : probs_q16[c];
        uint32_t s = CF_Q16_ONE - p;
        if (s <= qhat_q16) {
            if (sz == 0u) chosen = (int32_t)c;
            ++sz;
        }
    }
    if (out_set_size) *out_set_size = sz;
    if (sz == 1u) return chosen;
    if (sz == 0u) return CF_ABSTAIN_OOD;
    return CF_ABSTAIN_AMBIGUOUS;
}
