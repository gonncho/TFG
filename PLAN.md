# PLAN.md - Plan operativo actual del TFG

Actualizado: 2026-04-16

---

## Estado actual

| Bloque | Estado |
|--------|--------|
| Baseline OP-TEE (`hello_world`, `aes`, `random`, `secure_counter`) | COMPLETADO |
| Referencia metodológica `dpabc` | COMPLETADO |
| TA PQC `ML-DSA-65` en `QEMU` | COMPLETADO |
| TA PQC `ML-KEM-768` en `QEMU` | COMPLETADO |
| Capítulos 1–5 con contenido real | COMPLETADO |
| Regeneración de resultados oficiales `JSON/Markdown` | COMPLETADO |
| Alineación final de memoria y anexos con `ML-KEM` | COMPLETADO |
| Compilación local XeLaTeX | BLOQUEADA POR TOOLCHAIN |
| Validación sobre Raspberry Pi 3 | PENDIENTE |
| PoC final con `ESP32` + `wolfSSL` + `TLS 1.3` | PENDIENTE |

---

## Entregable fijado para la próxima tutoría

El alcance de cierre antes de la próxima reunión con el tutor queda fijado como
`QEMU + memoria`. No se depende de hardware real antes de esa fecha.

Esto implica:

1. dejar cerradas las dos `TA`s PQC (`ML-DSA` y `ML-KEM`) con campañas
   automatizadas reproducibles;
2. alinear memoria, resumen, abstract, anexos y documentación operativa con ese
   estado real;
3. llevar a la tutoría una lista corta de decisiones externas para la siguiente
   fase (`Raspberry Pi 3`, `ESP32` o ambas rutas por separado).

---

## Resultados experimentales vigentes

### `ML-DSA`

- Script oficial: `./scripts/run_qemu_ml_dsa.sh`
- Artefactos: `documentacion/resultados/optee_ml_dsa_qemu_latest.{json,md}`
- Campaña vigente: 20 ejecuciones, `all_verify_ok=true`
- Medias vigentes:
  - `keygen`: `29510 us`
  - `sign`: `22678 us`
  - `verify`: `3224 us`

### `ML-KEM`

- Script oficial: `./scripts/run_qemu_ml_kem.sh`
- Artefactos: `documentacion/resultados/optee_ml_kem_qemu_latest.{json,md}`
- Campaña vigente: 20 ejecuciones, `all_shared_secret_ok=true`
- Medias vigentes:
  - `keygen`: `29999 us`
  - `encaps`: `2913 us`
  - `decaps`: `17572 us`

---

## Trabajo inmediato restante

1. Verificar la compilación completa de la memoria en un entorno con `xelatex`.
2. Revisar el PDF final para comprobar:
   - tabla de contenidos correcta;
   - capítulos y anexos alineados con `ML-DSA` y `ML-KEM`;
   - ausencia de placeholders y contradicciones narrativas.
3. Llevar a la tutoría una nota corta de estado y decisiones abiertas.

---

## Siguiente fase tras la tutoría

La siguiente fase técnica ya no es implementar otra `TA` PQC, sino validar
fuera de `QEMU`:

1. `Raspberry Pi 3` como continuación natural del camino `OP-TEE`, si hay
   hardware disponible.
2. `ESP32` + `ESP-IDF` + `wolfSSL` + `TLS 1.3` como objetivo final de PoC IoT,
   previsiblemente empezando por `ML-KEM` para establecimiento de clave.

---

## Verificación mínima

```bash
./scripts/run_qemu_ml_dsa.sh
./scripts/run_qemu_ml_kem.sh

python3 - <<'PY'
import json
for p in [
    'documentacion/resultados/optee_ml_dsa_qemu_latest.json',
    'documentacion/resultados/optee_ml_kem_qemu_latest.json',
]:
    d = json.load(open(p))
    print(p, d['num_runs'])
PY
```
