/* conformal-abstain-q16-c17 — Zero-FP, Division-Free Split Conformal Prediction & Abstention (ZND-22)
 * License: MIT | Author: R. Morbeck (Merun Labs, 2026)
 */
#ifndef CONFORMAL_Q16_H
#define CONFORMAL_Q16_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CF_Q16_ONE 65536u

typedef enum {
    CF_ABSTAIN_OOD       = -2, /* |C(x)| == 0 (out-of-distribution / empty prediction set) */
    CF_ABSTAIN_AMBIGUOUS = -1  /* |C(x)| >= 2 (ambiguous: escalate to human reviewer) */
    /* >= 0: singleton class index certified under conformal threshold q_hat */
} cf_decision_t;

/* Pure Zero-FP, Division-Free, Zero-Malloc TU (src/conformal_q16_tu.c) */
uint32_t cf_finite_sample_rank_q16(uint32_t n, uint32_t alpha_q16);
uint32_t cf_calibrate_qhat_exact_q16(const uint32_t *scores_q16, uint32_t n, uint32_t alpha_q16,
                                     uint32_t *scratch_a, uint32_t *scratch_b);
int32_t  cf_predict_abstain_q16(const uint32_t *probs_q16, uint32_t n_classes, uint32_t qhat_q16,
                                uint32_t *out_set_size);

#ifdef __cplusplus
}
#endif
#endif
