# `conformal-abstain-q16-c17` (`ZND-22` · `v1.0.1`)

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25802180.svg)](https://doi.org/10.5281/zenodo.25802180)
[![ORCID](https://img.shields.io/badge/ORCID-0009--0009--8291--4263-A6CE39.svg)](https://orcid.org/0009-0009-8291-4263)
[![Bitcoin Prior Art](https://img.shields.io/badge/Bitcoin%20Block-%23982298-F7931A.svg)](proof/registrarobra/README.md)
**Selective Abstention and Split Conformal Calibration in Division-Free Q16.16 ISO C17 and Z3**

- **Author:** R. Morbeck (Merun Labs, Brasília, DF, Brazil · ORCID: `0009-0009-8291-4263`)
- **Preprint (EN + PT-BR, CC BY 4.0):** [`paper/ZND-22_Selective_Abstention_Conformal_Calibration_Q16_C17_EN.pdf`](paper/ZND-22_Selective_Abstention_Conformal_Calibration_Q16_C17_EN.pdf) and [`paper/ZND-22_Abstencao_Seletiva_Calibracao_Conformal_Q16_C17_PT-BR.pdf`](paper/ZND-22_Abstencao_Seletiva_Calibracao_Conformal_Q16_C17_PT-BR.pdf)
- **Permanent Archival DOI (Zenodo / CERN):** [`10.5281/zenodo.25802180`](https://doi.org/10.5281/zenodo.25802180) (Concept DOI — resolves to latest version)
- **Code License:** MIT (`LICENSE`)

## Summary of Verified Results (`2026-12-29`)

| Check | Windows 11 (`MSVC 19.50 /O2`) | Linux WSL2 (`GCC 13.3.0 -O2`) |
|---|---|---|
| Isolated TU `.text` | `919 B` (`4` C funcs) | `1063 B` (`4` ELF syms) |
| 6-Class ISA Gate v1.2 (`FP/FMA/DIV/CHK/ABI/EVEX`) | `0 / 0 / 0 / 0 / 16 / 0` (`PASS`) | `0 / 0 / 0 / 0 / 0 / 0` (`PASS`) |
| Cross-OS Parity Hash (`FNV-64`) | `0x406f160a334b9664` | `0x406f160a334b9664` |
| ABBA Median `p50` (`max` tail, `r=15`, Core 2) | `140481.98 -> 6418.73 ns/cal` (`max=6765.28`, `21.87x`, `rIQR=2.08%`) | `109238.43 -> 6483.30 ns/cal` (`max=6555.67`, `16.88x`, `rIQR=2.12%`) |
| Exact $2^{15}$ Wilcoxon / Cliff's $\delta$ | `p = 6.10e-05`, `\|delta\| = 1.00` | `p = 6.10e-05`, `\|delta\| = 1.00` |
| Formal Proofs (`Z3 5.5.0`) | `6/6 PASS (2 SAT + 4 UNSAT)` | `6/6 PASS (2 SAT + 4 UNSAT)` |

## Quick Reproduction (`< 30 s`)

Prerequisite: ISO C17 compiler (`gcc` or `cl.exe`) and Python 3 with `z3-solver` (`python3 -m pip install z3-solver`).

```bash
# Linux / WSL2
make test

# Windows (x64 Native Tools Command Prompt for VS)
build_msvc.bat
```

## AI-Accelerated Research Disclosure

This open-access technical preprint and its companion MIT artifact were developed by the human author with AI-assisted drafting and code-review tooling. All formal Z3 proofs, 6-class assembly audits, and dual-compiler benchmarks were executed directly on local hardware and independently audited by the author, who assumes sole scientific responsibility.

## Prior-Art & Blockchain Provenance

Cryptographic prior-art certificates (EN + PT-BR preprints in 8 languages, deterministic `v1.0.0` source snapshot in EN, and independent OpenTimestamps `.ots` proofs anchored on Bitcoin Mainnet via RegistrarObra) are archived in [`proof/registrarobra/`](proof/registrarobra/README.md).
