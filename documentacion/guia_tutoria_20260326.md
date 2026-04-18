# Guía post-tutoría — 26 de marzo de 2026

Notas de la reunión con el tutor Jesús García, organizadas y desarrolladas.

---

## Cambio de enfoque

La plataforma principal de desarrollo es QEMU (no ESP32). Si todo funciona, la validación final se hará sobre una Raspberry Pi 3. La fase TEE/OP-TEE no es solo contexto: las TAs van a ejecutar directamente las primitivas PQC.

---

## Objetivo: TAs con criptografía post-cuántica en OP-TEE

La idea general es desarrollar TAs que usen ML-DSA (firma digital) y ML-KEM (encapsulamiento de claves) desde el Secure World. Las claves privadas nunca salen del SW.

### TA de firma digital (ML-DSA) — empezar por esta

Operaciones que debe exponer:

1. Generación de claves (keypair): la clave privada se queda en el SW; la pública se devuelve al NW.
2. Firma: el NW envía datos, la TA los firma con la clave privada y devuelve la firma.
3. Verificación: el NW envía datos + firma + clave pública, la TA verifica y devuelve OK/error.

El tutor ha indicado que se empiece por ML-DSA porque la firma es más directa de probar: generas claves, firmas algo, verificas. Es autocontenido.

### TA de encapsulamiento de claves (ML-KEM) — segunda fase

Operaciones que debe exponer:

1. Generación de claves (keypair): la clave privada (decapsulación) se queda en el SW; la pública se devuelve al NW.
2. Encapsulación: dado una clave pública, genera un secreto compartido y un ciphertext. El secreto compartido se queda en el SW.
3. Decapsulación: dado un ciphertext, usa la clave privada para recuperar el secreto compartido. El secreto nunca sale del SW.

La gracia de hacer esto en una TA es que el material criptográfico sensible (clave privada, secreto compartido) está aislado por hardware del Normal World.

---

## Implementación técnica: linkado con biblioteca criptográfica

Las TAs no implementan los algoritmos PQC directamente. Usan una biblioteca criptográfica externa que se enlaza (linkea) con el binario de la TA en tiempo de compilación.

El tutor ha mencionado una biblioteca que han desarrollado en el departamento. Ha dicho algo que sonaba a "PABC" o similar — queda pendiente que envíe la información exacta: nombre, repositorio y cómo integrarla con el sistema de build de OP-TEE.

Alternativas conocidas por si acaso:
- PQClean: implementaciones de referencia limpias, fáciles de integrar como fuente C.
- mldsa-native (pq-code-package): la que mencionó Jesús al principio del TFG.
- liboqs (Open Quantum Safe): más pesada, pensada para Linux completo.

En cualquier caso, el patrón es el mismo: la TA llama a funciones de la biblioteca (keygen, sign, verify, encaps, decaps) y el Makefile de la TA tiene que enlazar los .o o .a correspondientes.

---

## Recurso: GlobalPlatform TEE Committee

Enlace que ha pasado el tutor: https://globalplatform.org/technical-committees/trusted-execution-environment-tee-committee/

Aquí están las especificaciones oficiales del TEE (arquitectura, API interna, API cliente). Útil para referenciar en la memoria y para consultar detalles de la API cuando se desarrollen las TAs.

---

## Pendiente del tutor

- Información sobre la biblioteca criptográfica del departamento ("PABC" o similar): nombre exacto, repositorio, instrucciones de integración, y si ya tiene prueba de conectividad con OP-TEE.

---

## Estructura de la última sección del TFG (experimentos)

El tutor ha indicado que la última sección del trabajo debe ser la parte experimental. Esto encaja con lo que ya hay en el capítulo 4. La estructura quedaría:

1. Entorno de experimentación (ya escrito)
2. Validación con ejemplos de OP-TEE (ya escrito)
3. TA/CA secure_counter con medidas de timing (ya escrito)
4. TA con ML-DSA: diseño, implementación, resultados (por hacer)
5. TA con ML-KEM: diseño, implementación, resultados (por hacer)
6. Validación en Raspberry Pi 3 si da tiempo (por hacer)

---

## Próximos pasos en orden

1. Esperar a que el tutor envíe la info de la biblioteca criptográfica del departamento.
2. Investigar cómo linkar una biblioteca externa en una TA de OP-TEE (modificar sub.mk, añadir fuentes o .a al build).
3. Implementar la TA de ML-DSA (keygen + sign + verify) y su CA correspondiente.
4. Probar y medir tiempos.
5. Implementar la TA de ML-KEM (keygen + encaps + decaps).
6. Probar y medir tiempos.
7. Documentar todo en el capítulo 4.
8. Si el tutor confirma Raspberry Pi 3: portar el entorno OP-TEE a esa plataforma.
