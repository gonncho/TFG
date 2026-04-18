# Guia de primeros pasos para el TFG

Fecha: 2026-03-15

## 1. Punto de partida real

Ahora mismo el arranque real del TFG no debe plantearse sobre `ESP32`, porque no tienes hardware fisico y porque la documentacion que te han pasado apunta primero a otra cosa: un entorno de **Trusted Execution Environment** con `OP-TEE` ejecutado sobre `QEMU`.

La lectura correcta del momento actual es esta:

- la linea general del TFG sigue siendo seguridad para IoT y posible extension a post-cuántica;
- pero la **primera fase practica** debe apoyarse en el material que te han dado;
- ese material gira alrededor de `TEE`, `OP-TEE`, `QEMU`, `Trusted Applications`, perfilado de tiempos y relacion con `IEC 62443`;
- por tanto, tu trabajo inmediato es **entender, desplegar y documentar ese laboratorio**.

## 2. Que te piden exactamente en la documentacion local

De `documentacion/Lab1-LabGuide.pdf` y `documentacion/Lab1-TEElab.pdf` salen estos objetivos concretos:

1. Desplegar un escenario `OP-TEE` en un dispositivo emulado.
2. Crear una `TA` (Trusted Application) y una `CA` (Client Application).
3. Hacer que la `TA` tenga dos operaciones:
   - una que almacene estado o datos;
   - otra que devuelva el resultado de una operacion afectada por ese estado.
4. Medir tiempos desde la perspectiva de la `CA` y de la `TA`.
5. Redactar un informe que discuta:
   - como ayuda el uso de `TEE` a cubrir requisitos de `IEC 62443`;
   - resultados de tiempos;
   - como estan implementadas `TA` y `CA`;
   - como se almacenan y usan los datos;
   - si la `TA` puede almacenar secretos;
   - como limitar el ataque de una `CA` maliciosa.

Esto es importante: aunque tu TFG pueda crecer despues hacia PQC e incluso hacia microcontroladores reales, **lo que te han dado ya define una primera linea de trabajo totalmente valida** y con entregables claros.

## 3. Como reinterpretar el TFG a partir de esto

La reinterpretacion mas util ahora es:

- `TEE/OP-TEE/QEMU` = entorno de arranque y base experimental inmediata;
- `IEC 62443` = marco para justificar la utilidad de la seguridad por aislamiento;
- `PQC` = linea de estado del arte y de posible extension posterior;
- `ESP32` = objetivo futuro o comparativa futura, no el primer bloqueo tecnico.

En resumen:

- no debes esperar a tener `ESP32` para avanzar;
- puedes avanzar mucho estudiando, desplegando y documentando el laboratorio de `OP-TEE`;
- todo lo que aprendas ahi te sirve para la memoria:
  - aislamiento;
  - superficie de ataque;
  - credenciales;
  - almacenamiento seguro;
  - metodologia de medidas;
  - discusion de requisitos de seguridad.

## 4. Recursos que debes usar primero

### Documentacion local

1. `documentacion/Lab1-LabGuide.pdf`
2. `documentacion/Lab1-TEElab.pdf`
3. `documentacion/Enlaces.md`

### Repo del laboratorio

- Guia local:
  - `https://ants-gitlab.inf.um.es/jesusgar/iot5g-tee-lab`

Si ese repo no esta clonado localmente o requiere acceso, una de tus primeras tareas practicas es simplemente confirmar que puedes entrar y usarlo. Si no, eso se convierte en una pregunta inmediata para tus tutores.

### Fuentes externas prioritarias para esta fase

1. OP-TEE documentation
   - https://optee.readthedocs.io/en/latest/
2. GlobalPlatform TEE System Architecture
   - https://globalplatform.org/specs-library/tee-system-architecture/
3. GlobalPlatform TEE Internal Core API
   - https://globalplatform.org/specs-library/tee-internal-core-api-specification/
4. GlobalPlatform TEE Client API
   - https://globalplatform.org/specs-library/tee-client-api-specification/

### Fuentes externas de la linea PQC, pero ya no como prioridad inmediata

1. NIST PQC project
   - https://www.nist.gov/programs-projects/post-quantum-cryptography
2. FIPS 203, 204 y 205
   - https://csrc.nist.gov/pubs/fips/203/final
   - https://csrc.nist.gov/pubs/fips/204/final
   - https://csrc.nist.gov/pubs/fips/205/final
3. Referencia local sobre implementacion de `ML-DSA`
   - https://github.com/pq-code-package/mldsa-native

## 5. Conceptos que debes dominar en esta fase

Antes de intentar modificar nada, deberias poder explicar con tus palabras:

- que es un `TEE`;
- diferencia entre `Normal World` y `Secure World`;
- que hace un `Secure Monitor`;
- que es una `TA`;
- que es una `CA`;
- como interactuan `CA` y `TA`;
- por que `OP-TEE` sigue la API de `GlobalPlatform`;
- que significa almacenar estado o secretos en una `TA`;
- por que una `CA` maliciosa sigue siendo un riesgo aunque exista aislamiento;
- como se puede conectar este laboratorio con `IEC 62443`.

## 6. Lo que aporta exactamente el laboratorio a tu TFG

Aunque el laboratorio no sea aun "post-cuántico", te aporta piezas muy valiosas para la memoria:

- un caso practico de seguridad en sistemas embebidos/IoT;
- una plataforma reproducible sin depender de hardware fisico;
- una forma de hablar de aislamiento y confianza;
- un contexto tecnico para discutir credenciales y secretos;
- una metodologia de medicion;
- una forma de enlazar tecnologia concreta con requisitos de seguridad.

Dicho de otra forma: este laboratorio no es tiempo perdido ni un rodeo. Es una base muy razonable para arrancar el TFG.

## 7. Ruta practica recomendada

### Paso 0. Confirmar acceso al repo

Tu primer check practico es confirmar que puedes usar:

- `https://ants-gitlab.inf.um.es/jesusgar/iot5g-tee-lab`

Sin eso, el laboratorio se queda en teoria. Si no tienes acceso o no sabes si lo tienes, hay que preguntarlo pronto.

### Paso 1. Leer la documentacion local de principio a fin

No para memorizarla, sino para sacar estas respuestas:

- que se construye;
- que se ejecuta;
- que se mide;
- que se entrega;
- que preguntas tecnicas exige responder.

### Paso 2. Entender el flujo `CA -> TEE -> TA`

La documentacion local ya te dice que una `CA`:

- inicializa contexto;
- abre sesion;
- invoca comandos;
- cierra sesion.

Y tambien te dice que una `TA` define puntos de entrada concretos y se carga en el `Secure World`.

Ese flujo es central. Si lo entiendes bien, ya puedes empezar a escribir bastante informacion util para el TFG.

### Paso 3. Levantar el entorno emulado

El objetivo no es solo "que arranque", sino entender:

- que componentes se levantan;
- que parte vive en `Normal World`;
- que parte vive en `Secure World`;
- donde queda la `CA`;
- donde queda la `TA`;
- como se despliega y firma la `TA`.

### Paso 4. Revisar ejemplos de `OP-TEE`

La propia guia recomienda apoyarse en aplicaciones de ejemplo. Debes mirar:

- estructura de carpetas;
- `host/` para la `CA`;
- `ta/` para la `TA`;
- `Makefile`, `sub.mk`, cabeceras y puntos de entrada;
- como se declaran e invocan comandos.

### Paso 5. Implementar o estudiar la `TA/CA` minima

La aplicacion minima del laboratorio debe demostrar:

- almacenamiento de estado;
- una operacion dependiente del estado;
- intercambio correcto de parametros;
- invocacion desde `CA`;
- ejecucion en el `Secure World`.

### Paso 6. Medir y documentar

No dejes las medidas para el final. Desde el principio apunta:

- que estas midiendo;
- desde donde lo mides;
- que variables cambian;
- cuantas repeticiones haces;
- que limitaciones tiene la medida en emulacion.

## 8. Que deberias documentar ya en tus notas

Aunque no se toque `MemOverleaf`, deberias empezar a dejar por escrito:

- un resumen de `IEC 62443`;
- por lo menos 4 requisitos de seguridad que pueda ayudar a reforzar un `TEE`;
- el flujo de llamada entre `CA` y `TA`;
- los ficheros tipicos de una `TA`;
- la arquitectura `Normal World / Secure World`;
- riesgos de una `CA` maliciosa;
- una tabla de metricas y observaciones;
- limitaciones del entorno `QEMU`.

Esto luego pasa casi directamente a estado del arte, analisis y metodologia.

## 9. Huecos que debes cubrir con fuentes externas

La documentacion local sirve para arrancar, pero no basta sola. Hay huecos claros:

1. Arquitectura formal de `TEE`
   - cubrir con `GlobalPlatform TEE System Architecture`.
2. Detalle de APIs de `CA` y `TA`
   - cubrir con `TEE Client API` y `TEE Internal Core API`.
3. Detalles practicos de `OP-TEE`
   - cubrir con la documentacion oficial de `OP-TEE`.
4. Estado actual de la linea PQC
   - cubrir con NIST y, cuando toque, con implementaciones concretas.
5. Justificacion academica del laboratorio en el contexto del TFG
   - cubrir conectando `TEE`, `credenciales`, `almacenamiento seguro`, `aislamiento` y `seguridad IoT`.

## 10. Como encaja la linea PQC en este arranque

No hace falta abandonar PQC. Lo correcto es recolocarlo:

- en esta fase, PQC va sobre todo al **estado del arte**;
- `TEE/OP-TEE/QEMU` va a la **base experimental inmediata**;
- mas adelante podras argumentar una evolucion del trabajo hacia:
  - credenciales o almacenamiento seguro para material criptografico;
  - integracion de algoritmos PQC;
  - comparativa con entornos mas cercanos a microcontrolador real.

Asi el TFG sigue teniendo coherencia: no estas cambiando de tema, estas arrancando por el entorno que si tienes disponible.

## 11. Preguntas utiles para la siguiente tutoria

1. Quieren que el laboratorio `OP-TEE` sea la primera prueba de concepto formal del TFG o solo una fase de aprendizaje?
2. Esperan que la memoria ya empiece a recoger bastante informacion teorica sobre `TEE`, `IEC 62443` y `OP-TEE`?
3. El repo `iot5g-tee-lab` esta pensado como base principal de trabajo en esta fase?
4. Cuando hablan de PQC, esperan una extension posterior del laboratorio o una linea paralela de estado del arte?
5. Ven razonable posponer la parte de `ESP32` hasta tener hardware disponible?

## 12. Prioridad real para los proximos dias

Si tuviera que resumir tu prioridad real en una sola frase, seria esta:

**Entender y dejar bien documentado el laboratorio `TEE/OP-TEE/QEMU`, porque es el entorno de trabajo que ya tienes y el que mas rendimiento te va a dar ahora mismo para avanzar el TFG.**
