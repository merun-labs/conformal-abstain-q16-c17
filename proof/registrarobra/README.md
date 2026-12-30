# Cryptographic Prior-Art Proofs — `ZND-22` (`conformal-abstain-q16-c17` · `v1.0.0`)

This directory archives definitive, independently verifiable prior-art certificates and OpenTimestamps (`.ots`) proofs anchored on the **Bitcoin Mainnet** via [RegistrarObra](https://registrarobra.com.br/verificar) (zero-upload local SHA-256 hashing; no private cadastral form is published here).

## Bitcoin Mainnet Anchor (Confirmed)

- **Bitcoin Block:** `#982298`
- **Block Hash:** `000000000000000000022df1d557ce00facacb2fe01afdfadacd0afff6e90100`
- **Block Timestamp:** `2026-12-30 11:33:57 UTC` (`30/12/2026 08:33:57 BRT`)
- **Bitcoin Transaction:** [`86451d580b653651f32e107a09c2c4e582c5c27047c7fba2513d1b61bbdc996a`](https://mempool.space/tx/86451d580b653651f32e107a09c2c4e582c5c27047c7fba2513d1b61bbdc996a)
- **Merkle Batch ID:** `fd9222f9-3a8d-418f-abfb-85c0a6b4e61a`
- **Declared Author / Entity:** `R. Morbeck` — `Merun Labs Ltda` (`ORCID 0009-0009-8291-4263`)

## Anchored Artifacts (`v1.0.0`)

| Artifact | Reference | Registration ID | SHA-256 (Original File) | Certificates | OTS Proof |
| :--- | :---: | :--- | :--- | :---: | :--- |
| `paper/ZND-22_Selective_Abstention_Conformal_Calibration_Q16_C17_EN.pdf` | `REG-2026-1230-9C10E4C9` | `9c10e4c9-511e-4dab-a69e-f22171d05c29` | `6746bc613e6276809b1deed889ef27370d263efaf772c389e126a00d8d3f4b3c` | `paper-en/` (`8` langs) | `ots/prova-blockchain-arquivo-9C10E4C9.ots` |
| `paper/ZND-22_Abstencao_Seletiva_Calibracao_Conformal_Q16_C17_PT-BR.pdf` | `REG-2026-1230-B7F334ED` | `b7f334ed-4cbe-4f2e-9d10-5ff63b977a1d` | `c89b162887ef4cbd84aa92e81052b161d3ff1ca46993d352edee43b8539088fe` | `paper-pt-br/` (`8` langs) | `ots/prova-blockchain-arquivo-B7F334ED.ots` |
| `conformal-abstain-q16-c17_v1.0.0_2026-12-29_SOURCE_SNAPSHOT.txt` (canonical deterministic `v1.0.0` source manifest) | `REG-2026-1230-70724155` | `70724155-10a1-4bb6-baa4-310b3f08c8c4` | `72667c00657693ae6e6dec041f8376cf71fc0b36aba75e4fddff24a18bcfee45` | `source-v1.0.0/` (`en`) | `ots/prova-blockchain-arquivo-70724155.ots` |

## Independent Verification (Zero Dependence on RegistrarObra)

Because future releases on `main` may revise the PDFs while these `.ots` proofs are permanently bound to the exact `v1.0.0` bytes, always extract the tagged `v1.0.0` PDF via `git show` before verifying with `ots`:

```bash
# Verify EN preprint (v1.0.0) against Bitcoin block #982298
git show v1.0.0:paper/ZND-22_Selective_Abstention_Conformal_Calibration_Q16_C17_EN.pdf > /tmp/ZND-22_EN_v1.0.0.pdf
sha256sum /tmp/ZND-22_EN_v1.0.0.pdf
# Expected: 6746bc613e6276809b1deed889ef27370d263efaf772c389e126a00d8d3f4b3c
ots verify -f /tmp/ZND-22_EN_v1.0.0.pdf proof/registrarobra/ots/prova-blockchain-arquivo-9C10E4C9.ots

# Verify PT-BR preprint (v1.0.0) against Bitcoin block #982298
git show v1.0.0:paper/ZND-22_Abstencao_Seletiva_Calibracao_Conformal_Q16_C17_PT-BR.pdf > /tmp/ZND-22_PT-BR_v1.0.0.pdf
sha256sum /tmp/ZND-22_PT-BR_v1.0.0.pdf
# Expected: c89b162887ef4cbd84aa92e81052b161d3ff1ca46993d352edee43b8539088fe
ots verify -f /tmp/ZND-22_PT-BR_v1.0.0.pdf proof/registrarobra/ots/prova-blockchain-arquivo-B7F334ED.ots
```

Alternatively, verify any SHA-256 directly on any public Bitcoin explorer (`mempool.space` / `blockstream.info`) or at `https://registrarobra.com.br/verificar`.
