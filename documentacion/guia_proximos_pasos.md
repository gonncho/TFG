# Guía de próximos pasos — TFG PQC/IoT

Actualizada: 2026-03-24

---

## Estado actual (resumen)

### Fase TEE/OP-TEE — COMPLETADA

Todo lo que pedía la guía de laboratorio está hecho:

| Tarea | Estado |
|-------|--------|
| Desplegar OP-TEE en QEMU ARM v8 | Hecho |
| Validar con hello_world, AES, random | Hecho |
| Implementar TA/CA personalizada (secure_counter) | Hecho |
| Medir tiempos desde CA (clock_gettime) y TA (TEE_GetSystemTime) | Hecho |
| Documentar en capítulo 4 con imagen y tabla de resultados | Hecho |
| Estado del arte TEE, OP-TEE, PQC, IEC 62443 (cap. 2) | Hecho |

### Memoria — en progreso

| Capítulo | Estado |
|----------|--------|
| Cap. 1 — Introducción | Esqueleto, sin contenido real |
| Cap. 2 — Estado del arte | Completo (PQC, TEE, OP-TEE, IEC 62443, PQC+TEE) |
| Cap. 3 — Análisis | Esqueleto, sin contenido real |
| Cap. 4 — Diseño | Completo (entorno QEMU, hello_world/AES/random, secure_counter) |
| Cap. 5 — Conclusiones | Esqueleto |
| Bibliografía | Completa (14 referencias reales) |
| Acrónimos | Pendiente (sigue siendo el template) |

---

## Próximos pasos ordenados

### 1. Cerrar la documentación de la fase TEE (cap. 4)

Queda una sección importante que la guía de laboratorio pide explícitamente: la **discusión IEC 62443**. Hay que añadir una subsección al capítulo 4 que analice qué requisitos concretos de la norma quedan cubiertos por los mecanismos demostrados en el laboratorio. El capítulo 2 ya presenta el estándar; aquí toca conectarlo con los resultados prácticos:

- FR 1 (IAC): autenticación de la TA mediante UUID firmado; solo una CA con el UUID correcto puede abrir sesión.
- FR 2 (UC): la TA controla qué operaciones puede invocar la CA; no hay acceso directo al estado interno.
- FR 3 (SI): arranque seguro (BL1→BL2→BL31→OP-TEE) verifica criptográficamente cada etapa.
- FR 4 (DC): clave AES nunca sale del SW (demostrado con el ejemplo AES); estado de secure_counter inaccesible desde NW.

También hay que discutir brevemente los límites: qué no cubre el TEE (por ejemplo, no protege frente a ataques físicos en hardware barato, ni resuelve la revocación de credenciales por sí solo).

### 2. Reemplazar el fichero de acrónimos

`MemOverleaf/anexos/_acronimos.tex` sigue siendo el template. Hay que vaciarlo y poner los del TFG:
TEE, TA, CA, NW, SW, REE, PQC, ML-KEM, ML-DSA, SLH-DSA, TRNG, PRNG, IACS, FR, SR, SMC, UUID, IoT, TLS, ESP32, FIPS.

### 3. Escribir el capítulo 1 (Introducción)

El esqueleto ya existe. El contenido debería cubrir:
- Motivación: por qué la criptografía actual es vulnerable al ordenador cuántico y por qué IoT es el entorno más expuesto.
- Contexto personal (estación meteorológica, privacidad de datos de hogar): buen gancho para arrancar.
- Objetivo del TFG: evaluar PQC en entornos IoT con recursos limitados, con PoC TLS 1.3 + autenticación mutua en ESP32.
- Estructura del documento.

### 4. Escribir el capítulo 3 (Análisis)

Cubre objetivos y metodología. Debe incluir:
- Objetivos concretos del trabajo (desplegar, medir, comparar).
- Metodología: fases (TEE/QEMU como base → ESP32 como plataforma real → benchmarks).
- Métricas que se van a usar: tiempo de handshake, uso de RAM, tamaño de binario, consumo si medible.
- Justificación de las plataformas elegidas.

### 5. Fase ESP32 — el núcleo del TFG

Esta es la parte que los tutores describieron como objetivo principal. Pasos cuando haya hardware:

**5a. Configurar ESP-IDF + wolfSSL con soporte PQC**
- Instalar ESP-IDF (v5.x recomendado).
- Compilar wolfSSL con `--enable-kyber` (ML-KEM) para ESP32.
- Primer test: conexión TLS básica funcionando.

**5b. PoC TLS 1.3 con autenticación mutua**
- Cliente: ESP32 con wolfSSL.
- Servidor: Linux (Raspberry Pi o PC) con wolfSSL o OpenSSL + liboqs.
- Handshake TLS 1.3 con ML-KEM para el intercambio de claves.
- Autenticación mutua: certificados ML-DSA (fase 2, añade complejidad).

**5c. Benchmarks**
- Medir tiempo de handshake completo.
- Medir uso de RAM durante el handshake.
- Comparar clásico (ECDHE/RSA) vs post-cuántico (ML-KEM/ML-DSA).
- Variar parámetros: ML-KEM-512 vs ML-KEM-768 vs ML-KEM-1024.
- Si el hardware lo permite: medir consumo energético.

### 6. Completar capítulos 4 y 5 con resultados ESP32

Una vez hechos los benchmarks, el capítulo 4 se amplía con los resultados y el capítulo 5 (conclusiones) recoge la valoración final: viabilidad de PQC en IoT, cuellos de botella identificados, líneas futuras.

---

## Preguntas pendientes para tutores

1. ¿Tienen ESP32 disponible en el laboratorio o hay que conseguirlo?
2. ¿Para el servidor del PoC TLS prefieren OpenSSL+liboqs o wolfSSL también en el lado servidor?
3. ¿Quieren ML-DSA (firma) en la primera entrega o es suficiente con ML-KEM (intercambio de claves)?
4. ¿Hay algún plazo de entrega intermedio o revisión de memoria prevista?

---

## Referencias útiles para la fase ESP32

- wolfSSL con PQC: documentación oficial wolfSSL + `--enable-kyber`
- ESP-IDF: https://docs.espressif.com/projects/esp-idf/
- PQClean (implementaciones de referencia): https://github.com/PQClean/PQClean
- mldsa-native (tutor Jesús): https://github.com/pq-code-package/mldsa-native
- liboqs (Open Quantum Safe): https://github.com/open-quantum-safe/liboqs
