# Guía pre-tutoría — 16 de abril de 2026

Resumen preparado para la próxima reunión de seguimiento del TFG.

---

## 1. Estado consolidado

La plataforma principal de trabajo sigue siendo `OP-TEE 4.4.0` sobre `QEMU`.
Con el estado actual del repositorio ya no estamos solo en la fase de baseline:
hay dos `Trusted Applications` post-cuánticas integradas y validadas.

### Bloques ya cerrados

1. Baseline `OP-TEE/QEMU`
   - `hello_world`, `aes`, `random` y `secure_counter`.
2. Caso metodológico de integración externa
   - `dpabc` queda como referencia de build y enlazado, no como resultado final.
3. TA de firma digital
   - `ML-DSA-65` con `KEYGEN`, `SIGN` y `VERIFY`.
4. TA de encapsulamiento de claves
   - `ML-KEM-768` con `KEYGEN`, `ENCAPS` y `DECAPS`.

---

## 2. Evidencia experimental disponible

Los resultados oficiales regenerados el 16 de abril de 2026 son:

### `ML-DSA`

- Script: `./scripts/run_qemu_ml_dsa.sh`
- Artefactos: `documentacion/resultados/optee_ml_dsa_qemu_latest.{json,md}`
- 20 ejecuciones correctas de 20 (`all_verify_ok=true`)
- Medias:
  - `keygen`: `29510 us`
  - `sign`: `22678 us`
  - `verify`: `3224 us`

### `ML-KEM`

- Script: `./scripts/run_qemu_ml_kem.sh`
- Artefactos: `documentacion/resultados/optee_ml_kem_qemu_latest.{json,md}`
- 20 ejecuciones correctas de 20 (`all_shared_secret_ok=true`)
- Medias:
  - `keygen`: `29999 us`
  - `encaps`: `2913 us`
  - `decaps`: `17572 us`

Interpretación operativa:

- `ML-DSA` y `ML-KEM` ya no están “por implementar”.
- El siguiente salto no es una tercera `TA`, sino salir de `QEMU` o abrir la
  PoC de red del objetivo final.

---

## 3. Qué queda listo para enseñar en la tutoría

1. Dos campañas reproducibles en `QEMU`, una por algoritmo.
2. Capítulos de memoria alineados con ambos resultados experimentales.
3. Resumen, abstract y anexo actualizados para que `ML-KEM` deje de aparecer
   como trabajo futuro inmediato.
4. Plan operativo actualizado con alcance realista: cierre en `QEMU + memoria`.

---

## 4. Decisiones que conviene confirmar con el tutor

1. ¿La siguiente validación práctica debe ser `Raspberry Pi 3` como continuación
   del camino `OP-TEE`, o conviene saltar directamente al objetivo final con
   `ESP32`?
2. Si se abre la fase IoT, ¿el primer hito debe centrarse solo en `ML-KEM` para
   establecimiento de clave en `TLS 1.3`, dejando `ML-DSA` para una segunda
   fase ligada a certificados y autenticación mutua?
3. ¿Prefieren cerrar antes una comparativa más sistemática dentro de `QEMU`
   (baseline vs `ML-DSA` vs `ML-KEM`) o empezar ya la validación fuera de
   emulación en cuanto haya hardware?

---

## 5. Bloqueos reales

El único bloqueo técnico inmediato detectado en este entorno no es del proyecto
en sí, sino de la herramienta local de compilación de la memoria:

- `xelatex` no está instalado en esta máquina.

Eso impide verificar aquí mismo la compilación final del PDF, aunque el
contenido y la coherencia interna sí han quedado actualizados. La revisión final
del documento completo debe hacerse en Overleaf o en un entorno con `XeLaTeX`.
