# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

TFG (Trabajo Fin de Grado) on **Post-Quantum Cryptography (PQC) evaluation for IoT environments**. The core goal is a PoC implementing TLS 1.3 with mutual authentication using NIST-approved PQC algorithms (ML-KEM, ML-DSA) on ESP32 via wolfSSL and ESP-IDF, with performance benchmarking.

**Current phase:** OP-TEE/TEE laboratory foundation (QEMU ARM v8) as methodological context — ESP32/PQC is the main objective but comes after TEE basics are established.

## Repository Structure

```
TFG/
├── AGENTS.md           # 7-agent coordination system (read before complex tasks)
├── MemOverleaf/        # Official thesis (LaTeX, dual-synced Overleaf ↔ GitHub)
│   ├── main.tex        # Entry point, compiled with xelatex --shell-escape
│   ├── capitulos/      # Chapter files (introduccion, estado_arte, analisis, diseno, conclusiones)
│   ├── preambulos/     # Abstract, extended abstract, declarations
│   ├── include/        # Style config, code listings style, logos
│   ├── bibliografia/   # BibTeX references
│   └── archivos/       # Figures (PNG), code examples
├── laboratorio/        # TEE/OP-TEE lab environment (~2.5 GB)
│   ├── iot5g-tee-lab/  # Lab guide repo (QEMU OP-TEE 4.4.0)
│   ├── optee/          # Full OP-TEE ecosystem (managed via repo tool)
│   │   ├── build/      # Multi-platform build configs (qemu_v8 is primary target)
│   │   ├── optee_os/   # OP-TEE secure OS
│   │   ├── optee_client/  # libteec, tee-supplicant
│   │   ├── optee_examples/ # hello_world, aes, secure_storage, hotp (TA/CA templates)
│   │   └── optee_test/ # Test suite
│   └── bin/repo        # Google repo tool for multi-repo management
└── documentacion/      # Reference materials, startup guide, lab PDFs
```

## Thesis Build

```bash
# From MemOverleaf/
xelatex --shell-escape main.tex
bibtex main
xelatex --shell-escape main.tex
xelatex --shell-escape main.tex
```

## OP-TEE Lab (QEMU)

```bash
# From laboratorio/iot5g-tee-lab/ — apply path fixes first
./run-pathfixes.sh
./run-toolchainsinpath.sh

# Build for QEMU ARM v8 (from laboratorio/optee/build/)
make PLATFORM=qemu_v8 all

# Run QEMU
make PLATFORM=qemu_v8 run-only
```

OP-TEE example applications in `optee_examples/` (hello_world, aes, acipher, secure_storage, hotp, random) are the reference templates for writing new Trusted Applications (TA) and Client Applications (CA). Each example has a `ta/` (Trusted Application, runs in secure world) and a `host/` (Client Application, runs in normal world) subdirectory.

## Agent System

`AGENTS.md` defines 7 specialized agents. Use the right agent scope when working on tasks:

| Agent | Scope |
|---|---|
| DirectorTFG | Session planning, priority decisions |
| EstadoDelArte | PQC research, terminology, standards |
| EntornoESP32 | ESP-IDF/wolfSSL setup, build issues |
| PQCTLS | TLS 1.3 PoC design, handshake variants |
| Benchmark | Experiment design, metrics, result validity |
| Memoria | Drafting thesis content from confirmed findings |
| Tutorias | Preparing tutor questions and communications |

## Critical Rules

1. **MemOverleaf is a formal deliverable.** Never write final content there without first consolidating findings in `documentacion/` or notes. Thesis content must be grounded in confirmed facts or measurements.

2. **Terminology:** Always use `ML-KEM`, `ML-DSA`, `SLH-DSA` (NIST final names). Reference `Kyber`, `Dilithium`, `SPHINCS+` only as historical names.

3. **OP-TEE is context, not the main goal.** It is methodological background unless the tutor explicitly redirects. The main objective is PQC + TLS 1.3 on ESP32.

4. **Benchmark validity:** No experimental results are acceptable without documenting: exact configuration tested, software versions, security parameters, number of repetitions, and measurement collection method.

5. **Default PQC policy:** Start with ML-KEM for key exchange; treat ML-DSA as phase 2 if certificate management adds too much complexity to the first milestone.

## Key External Resources

- OP-TEE docs: https://optee.readthedocs.io
- wolfSSL PQC support: wolfSSL documentation
- NIST PQC standards: FIPS 203 (ML-KEM), FIPS 204 (ML-DSA), FIPS 205 (SLH-DSA)
- ESP-IDF: Espressif official docs
- PQClean reference implementations: https://github.com/PQClean/PQClean
