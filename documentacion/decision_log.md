# Decision Log - TFG PQC/IoT

## 2026-04-08 - Papel de `dpabc`

Decision:
- `dpabc` se mantiene dentro del proyecto como referencia de integracion de una
  biblioteca criptografica externa en una `TA` de `OP-TEE`.

Motivacion:
- ya existe en el repositorio y compila dentro de `optee_examples_ext`;
- demuestra enlazado de codigo criptografico ajeno al arbol principal de
  `OP-TEE`;
- aporta una ruta metodologica valida para almacenamiento seguro, build de la
  `TA` y empaquetado en la imagen.

Implicacion:
- `dpabc` no se trata como entregable principal del TFG;
- su uso experimental queda restringido a benchmark auxiliar o comparativa de
  integracion si aporta contexto;
- el baseline principal sigue siendo `secure_counter` y la primera `TA` PQC
  propia pasa a ser `ML-DSA`.

## 2026-04-08 - Implementacion candidata para `ML-DSA`

Decision:
- la primera integracion PQC en `OP-TEE` se implementa con la variante
  `ML-DSA-65` de `PQClean`, usando la implementacion `clean`.

Motivacion:
- la variante `clean` reduce dependencias de arquitectura y simplifica la
  portabilidad a una `TA`;
- la estructura del codigo es mas facil de vendorizar y auditar que otras
  alternativas mas optimizadas;
- encaja mejor con un primer hito defendible centrado en funcionalidad y
  reproducibilidad.

Implicacion:
- la primera `TA` PQC se centra en `keygen`, `sign` y `verify`;
- el rendimiento absoluto no debe interpretarse como techo de la plataforma;
- si mas adelante hace falta optimizacion, podran estudiarse variantes
  `aarch64` o bibliotecas alternativas.

## 2026-04-08 - Politica de claves en la `TA` ML-DSA

Decision:
- la clave privada generada por la `TA` se almacena en `TEE_STORAGE_PRIVATE`
  mediante un objeto persistente.

Motivacion:
- refuerza la afirmacion de que el material sensible no abandona el
  `Secure World`;
- evita depender solo de estado de sesion volatile;
- aproxima mejor el comportamiento a un escenario real de custodia de claves.

Implicacion:
- `keygen` devuelve solo la clave publica;
- `sign` recupera la clave privada desde almacenamiento seguro;
- `verify` opera sobre mensaje, firma y clave publica sin exponer secretos.

## 2026-04-08 - Estado de validacion

Decision:
- se considera validada la ejecucion funcional de `ML-DSA` en `QEMU` mediante
  una ruta automatizada que arranca el laboratorio, ejecuta la `CA` y extrae
  resultados desde consola;
- las medidas que se consideran defendibles en esta fase son las observadas
  desde la `CA` en el `NW`, no las trazas internas del `SW`.

Motivacion:
- la compilacion cruzada de la `TA` y de la `CA` ya era una evidencia tecnica
  fuerte de integracion correcta;
- la automatizacion actual ejecuta `optee_example_ml_dsa` sin intervencion
  manual y deja trazas reproducibles en `serial0.log` y `serial1.log`;
- en la ultima campaña automatizada se obtuvieron cinco ejecuciones correctas
  con medias de `33624 us` en `keygen`, `22239 us` en firma y `3736 us` en
  verificacion, todas con `verify_ok=1`;
- la instrumentacion de depuracion dentro de la `TA` muestra una discrepancia de
  formato en las trazas del `SW`, por lo que no se usa como fuente principal de
  resultados.

Implicacion:
- la memoria ya puede reflejar validacion funcional real en `QEMU`;
- los resultados actuales deben presentarse como tiempos de round-trip
  `NW->SW->NW` para una configuracion concreta del laboratorio;
- sigue pendiente ampliar el protocolo experimental con mas repeticiones y
  configuraciones antes de sacar conclusiones comparativas fuertes.

## 2026-04-16 - Validacion funcional de `ML-KEM` en `QEMU`

Decision:
- se considera validada la ejecucion funcional de `ML-KEM-768` en `QEMU`
  mediante una ruta automatizada equivalente a la ya usada para `ML-DSA`;
- la fuente principal de resultados vuelve a ser la salida observada desde la
  `CA` del `NW`.

Motivacion:
- la segunda `TA` ya compila, se firma y se despliega dentro del laboratorio;
- la automatizacion actual ejecuta `optee_example_ml_kem` sin intervencion
  manual y produce artefactos persistentes en `JSON` y `Markdown`;
- en la campaña regenerada el 16 de abril de 2026 se obtuvieron veinte
  ejecuciones correctas con `shared_secret_ok=1` en todos los casos, con medias
  de `29999 us` en `keygen`, `2913 us` en encapsulacion y `17572 us` en
  decapsulacion.

Implicacion:
- la memoria ya puede tratar `ML-KEM` como segundo resultado experimental
  consolidado, no como trabajo futuro inmediato;
- el siguiente salto relevante deja de ser una nueva `TA` PQC y pasa a ser la
  validacion fuera de `QEMU`.

## 2026-04-16 - Alcance de cierre previo a la siguiente tutoria

Decision:
- el entregable principal para la siguiente reunion con el tutor se fija como
  `QEMU + memoria`, sin depender de hardware real disponible antes de esa
  fecha;
- `Raspberry Pi 3` y `ESP32/wolfSSL` quedan como siguientes fases, no como
  compromiso de implementacion inmediato.

Motivacion:
- las notas de la reunion del 26 de marzo de 2026 fijaron `QEMU` como
  plataforma principal de desarrollo;
- no hay hardware confirmado antes de la proxima tutoria;
- cerrar el estado documental y experimental de `ML-DSA` y `ML-KEM` aporta mas
  valor inmediato que abrir una PoC de red sin base cerrada.

Implicacion:
- la memoria debe quedar alineada con dos `TA`s PQC ya consolidadas;
- la siguiente decision tecnica externa a confirmar con el tutor es si el
  siguiente salto debe ser `Raspberry Pi 3`, `ESP32` o ambas rutas en fases
  distintas.
