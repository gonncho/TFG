# Notas Consolidadas - TFG: Evaluacion de Criptografia Post-Cuantica para IoT

**Autor:** Gonzalo Vicente Perez
**Fecha de consolidacion:** 22 de marzo de 2026
**Fuentes:** Apuntes manuscritos, guias de laboratorio (Lab1-LabGuide.pdf, Lab1-TEElab.pdf), resultados de pruebas en QEMU ARM v8

---

## Indice

1. [Conceptos fundamentales de TEE](#1-conceptos-fundamentales-de-tee)
2. [Separacion NW-SW](#2-separacion-nw-sw)
3. [Secure Monitor](#3-secure-monitor)
4. [Proceso de Secure Boot](#4-proceso-de-secure-boot)
5. [Arquitectura de OP-TEE (Figure 3 del Lab Guide)](#5-arquitectura-de-op-tee-figure-3-del-lab-guide)
6. [IEC 62443](#6-iec-62443)
7. [Interaccion CA-TA (GlobalPlatform Client API)](#7-interaccion-ca-ta-globalplatform-client-api)
8. [Resultados de pruebas del laboratorio](#8-resultados-de-pruebas-del-laboratorio)
9. [Entorno de ejecucion desplegado](#9-entorno-de-ejecucion-desplegado)

---

## 1. Conceptos fundamentales de TEE

*(Basado en apuntes manuscritos)*

- **TEE (Trusted Execution Environment):** Conjunto de componentes hardware y software que crea un area segura de memoria y ejecucion dentro del procesador principal.

- **Secure World (SW):** Entorno donde corre el software confiable, dentro del TEE.

- **Normal World (NW) / REE (Rich Execution Environment):** Entorno donde se ejecuta software no confiable (sistema operativo convencional, aplicaciones de usuario, etc.).

### Propiedades de seguridad del TEE

El TEE ofrece las siguientes garantias:

1. **Aislamiento** entre ambos mundos (NW y SW).
2. **Confidencialidad** dentro del entorno seguro.
3. **Integridad** del software y del entorno de ejecucion.
4. **Autenticidad** dentro del TEE.

### Principios clave

- Aunque el REE se comprometa, el TEE protege al software confiable frente al REE. Es decir, un atacante que obtenga control total del Normal World no puede acceder a los recursos del Secure World.

- Un recurso es en todo momento gestionado por un REE o por un TEE. Si es gestionado por este ultimo, se aisla de otros entornos de ejecucion salvo que el acceso sea explicitamente autorizado.

- Un TEE considera cualquiera de sus recursos confiable siempre que no se comparta con otros TEE. Funciona como un **sistema cerrado**: la confianza se mantiene dentro de los limites del propio TEE.

---

## 2. Separacion NW-SW

*(Basado en apuntes manuscritos)*

### Normal World (NW)

- Ejecuta un conjunto de aplicaciones en el tope de un sistema operativo con NW Kernel y abstraccion hardware.
- Es el entorno convencional (Linux, Android, etc.).

### Secure World (SW)

- Ejecuta aplicaciones confiables (Trusted Applications, TA) en el tope de un Secure SO y librerias del SW Kernel.
- **Principio de diseno:** El SO confiable debe ser lo mas pequeno posible para reducir vulnerabilidades y espacio de ataque. Esta filosofia de minimalismo es igualmente aplicable a las aplicaciones ejecutadas en el SW.

### Implicacion practica

La separacion entre ambos mundos se implementa a nivel hardware (ARM TrustZone en el caso de procesadores ARM), lo que garantiza que el aislamiento no depende unicamente de mecanismos software que podrian ser comprometidos.

---

## 3. Secure Monitor

*(Basado en apuntes manuscritos)*

El Secure Monitor es el componente de mas alto privilegio en la arquitectura TrustZone. Sus funciones son:

1. **Configuracion hardware:** Configura componentes HW para asegurar la ejecucion de las politicas de seguridad, incluyendo el control de accesos a regiones de memoria.

2. **Nivel de privilegios:** Opera al mas alto nivel de privilegios del procesador (EL3 en ARMv8).

3. **Cambio de contexto seguro:** Se encarga del cambio seguro del NW al SW y viceversa. Este cambio se desencadena mediante instrucciones SMC (Secure Monitor Call).

4. **Respuesta a solicitudes:** Incluye la gestion de respuestas a aplicaciones del NW que soliciten la ejecucion de aplicaciones confiables en el SW.

---

## 4. Proceso de Secure Boot

*(Basado en apuntes manuscritos)*

El Secure Boot es el proceso que garantiza que solo software verificado y confiable se ejecute en el sistema. Se apoya en la **Raiz de Confianza** (Root of Trust), tipicamente un componente hardware inmutable.

### Secuencia de arranque

1. El sistema operativo arranca en el SW; el **bootloader** verifica el Secure SO mediante firmas criptograficas.

2. Si la verificacion es exitosa, el bootloader carga:
   - El **Secure SO** en la region de memoria del SW.
   - El **Non-Secure SO** en la region de memoria del NW.

3. El bootloader inicia el proceso de boot del SW yendo a la direccion de comienzo del Secure SO.

4. El Secure SO inicializa los **registros hardware** y las **estructuras de datos** requeridas para la operacion segura.

5. Finalmente, el Secure SO transfiere el control al **Non-Secure SO** en el NW, completando el proceso de arranque.

### Cadena de confianza

Cada etapa del boot verifica la siguiente, creando una cadena de confianza que se extiende desde el hardware (Root of Trust) hasta el software de aplicacion.

---

## 5. Arquitectura de OP-TEE (Figure 3 del Lab Guide)

*(Basado en apuntes manuscritos, referente a la Figura 3 de Lab1-LabGuide.pdf, pagina 7)*

La arquitectura de OP-TEE se organiza en **4 cuadrantes** definidos por dos ejes: mundo (NW/SW) y nivel de privilegio (User/Kernel). Contiene 9 componentes principales:

### 5.1 Normal World - User Space

**Componente 1: Aplicacion (Client Application, CA)**
- Proceso Linux que quiere utilizar servicios seguros del TEE.
- Es la aplicacion de usuario convencional que inicia la comunicacion con el Secure World.

**Componente 2: Daemon (tee-supplicant)**
- Actua como asistente del Secure World desde el Normal World.
- Resuelve peticiones RPC (Remote Procedure Call) del OP-TEE OS que este ultimo no puede resolver por si mismo (por ejemplo, acceso a sistema de ficheros para cargar TAs dinamicas).

**Componente 3: API (TEE Client API / libteec)**
- Correspondiente con la libreria `libteec`.
- La CA la invoca para comunicarse con el kernel del TEE.
- Implementa la especificacion GlobalPlatform TEE Client API.

**Componente 4: Interfaz User-Kernel (ioctl)**
- Mecanismo de comunicacion que va del user-space al kernel.
- Utiliza llamadas `ioctl` sobre el dispositivo `/dev/tee*`.

### 5.2 Normal World - Kernel Space

**Componente 5: Subsistema TEE del Kernel Linux**

Contiene tres subcomponentes:

- **OP-TEE Driver:** Recibe los `ioctl` del user-space y los traduce a operaciones internas del subsistema TEE.
- **OP-TEE Msg:** Formatea los mensajes que cruzan la frontera NW a SW, serializando los parametros en el formato esperado por el OP-TEE OS.
- **SMC Call:** Llamada que constituye el punto hardware de transicion entre NW y SW. Causa una excepcion de procesador que cambia el contexto al Secure World (EL3 -> S-EL1).

### 5.3 Secure World - User Space

**Componente 6: Dynamic Trusted Applications (Dynamic TA)**
- Aplicaciones seguras cargadas bajo demanda.
- Se almacenan como ficheros firmados en el sistema de ficheros del NW y se cargan al SW cuando se solicitan.
- Son las TAs que desarrolla el programador (hello_world, aes, etc.).

**Componente 7: TEE Internal APIs**
- APIs utilizadas por las TA desde el Secure World.
- Incluyen APIs criptograficas, de almacenamiento seguro, de tiempo, etc.
- Definidas por la especificacion GlobalPlatform TEE Internal Core API.

### 5.4 Secure World - Kernel Space

**Componente 8: OP-TEE Trusted OS**
- Kernel seguro con TCB (Trusted Computing Base) minimo.
- Gestiona la planificacion de TAs, la memoria segura y la comunicacion con el NW.

**Componente 9: Static Trusted Applications (Pseudo TAs)**
- TAs compiladas directamente dentro del binario de OP-TEE OS.
- Estan **siempre disponibles** y no se cargan desde disco.
- Son pseudo-TAs para servicios core del sistema (gestion de claves, invocacion de sistema, etc.).
- Ejemplo: `PTA_SYSTEM` para servicios internos del TEE.

### Flujo de comunicacion completo

```
CA (NW User)
  -> libteec (TEE Client API)
    -> ioctl
      -> OP-TEE Driver (NW Kernel)
        -> OP-TEE Msg (formateo)
          -> SMC Call (frontera HW)
            -> OP-TEE Trusted OS (SW Kernel)
              -> Dynamic/Static TA (SW User)
```

---

## 6. IEC 62443

*(Basado en la guia de laboratorio)*

### Descripcion general

IEC 62443 es un **marco de referencia internacional para ciberseguridad en sistemas de control industrial (ICS)**. Define un enfoque sistematico para la seguridad en entornos industriales y de IoT.

### Niveles de seguridad

Define **5 niveles de seguridad** (SL0 a SL4):

| Nivel | Descripcion |
|-------|-------------|
| SL0   | Sin requisitos de seguridad |
| SL1   | Proteccion contra violaciones casuales o coincidentes |
| SL2   | Proteccion contra violaciones intencionadas con medios simples |
| SL3   | Proteccion contra violaciones intencionadas con medios sofisticados |
| SL4   | Proteccion contra violaciones intencionadas con medios muy sofisticados (nivel estado-nacion) |

### Categorias de requisitos funcionales (FR)

Los niveles de seguridad se aplican a requerimientos agrupados en **7 categorias funcionales**:

| ID  | Nombre                                    | Descripcion |
|-----|-------------------------------------------|-------------|
| FR1 | IAC - Identification and Authentication Control | Control de identificacion y autenticacion |
| FR2 | UC - Use Control                          | Control de uso y autorizacion |
| FR3 | SI - System Integrity                     | Integridad del sistema |
| FR4 | DC - Data Confidentiality                 | Confidencialidad de datos |
| FR5 | RDF - Restricted Data Flow                | Flujo de datos restringido |
| FR6 | TRE - Timely Response to Events           | Respuesta oportuna a eventos |
| FR7 | RA - Resource Availability                | Disponibilidad de recursos |

### Estructura jerarquica de requisitos

Cada FR contiene:
- **Security Requirements (SR):** Requisitos de seguridad concretos.
- **Requirement Enhancements (RE):** Mejoras opcionales sobre los SR, aplicables a niveles de seguridad superiores.
- **Requisitos a nivel de componente:** Especificaciones para componentes individuales del sistema.

### Ejemplo ilustrativo

**SR 1.5 - Authenticator Management** (Gestion de autenticadores):
- Se requiere para todos los niveles de seguridad **excepto SL0**.
- Su enhancement "Hardware security for software process of identity credentials" (seguridad hardware para el proceso software de credenciales de identidad) solo se exige para **SL3 y SL4**.

### Relevancia para el TFG

Este marco es relevante porque establece los requisitos de seguridad que tecnologias como TEE y criptografia post-cuantica ayudan a cumplir en entornos IoT industriales.

---

## 7. Interaccion CA-TA (GlobalPlatform Client API)

*(Basado en la guia de laboratorio)*

### Ciclo de vida de una sesion

La comunicacion entre una Client Application (CA) y una Trusted Application (TA) sigue un ciclo de vida bien definido:

```
TEEC_InitializeContext
  -> TEEC_OpenSession
    -> TEEC_InvokeCommand (x N veces)
  -> TEEC_CloseSession
-> TEEC_FinalizeContext
```

### Funciones de la API

| Funcion | Descripcion |
|---------|-------------|
| `TEEC_InitializeContext` | Inicializa la conexion entre la CA y el TEE. Establece el canal de comunicacion basico. |
| `TEEC_OpenSession` | Abre una sesion entre la CA y una TA especifica (identificada por UUID). Puede fallar segun la gestion de sesiones de la TA (por ejemplo, si no acepta multiples sesiones simultaneas). |
| `TEEC_InvokeCommand` | Invoca comandos definidos por la TA. Se pueden realizar multiples invocaciones dentro de una misma sesion. El payload se envia mediante una estructura `TEEC_Operation` con hasta **4 parametros**. |
| `TEEC_CloseSession` | Cierra la sesion activa entre la CA y la TA. |
| `TEEC_FinalizeContext` | Cierra la conexion al TEE y libera los recursos asociados. |

### Tipos de parametros (TEEC_Operation)

Cada invocacion puede incluir hasta 4 parametros, clasificados en tres tipos:

**1. Value**
- Datos crudos pasados por valor.
- Contiene dos campos `uint32_t` (a y b).
- Direccionalidad: `INPUT`, `OUTPUT` o `INOUT`.

**2. Temporary Memory Reference (TEEC_TempMemoryReference)**
- Referencia a un bloque de memoria compartida temporal.
- Se asigna y libera automaticamente por la API.
- Direccionalidad: `INPUT`, `OUTPUT` o `INOUT`.

**3. Registered Memory Reference (TEEC_RegisteredMemoryReference)**
- Referencia a un bloque de memoria compartida pre-registrado mediante `TEEC_RegisterSharedMemory`.
- Mas eficiente para transferencias grandes o repetidas.
- Direccionalidad: `INPUT`, `OUTPUT` o `INOUT`.

### Identificadores de tipo

Los tipos se codifican en el campo `paramTypes` de `TEEC_Operation` usando la macro `TEEC_PARAM_TYPES(p0, p1, p2, p3)`, donde cada parametro puede ser:
- `TEEC_NONE` - parametro no utilizado
- `TEEC_VALUE_INPUT` / `TEEC_VALUE_OUTPUT` / `TEEC_VALUE_INOUT`
- `TEEC_MEMREF_TEMP_INPUT` / `TEEC_MEMREF_TEMP_OUTPUT` / `TEEC_MEMREF_TEMP_INOUT`
- `TEEC_MEMREF_WHOLE` / `TEEC_MEMREF_PARTIAL_INPUT` / `TEEC_MEMREF_PARTIAL_OUTPUT` / `TEEC_MEMREF_PARTIAL_INOUT`

---

## 8. Resultados de pruebas del laboratorio

### 8.1 hello_world - Prueba basica de comunicacion CA-TA

**Resultado en Normal World (consola puerto 54320):**
```
Invoking TA to increment 42
TA incremented value to 43
```

**Resultado en Secure World (consola puerto 54321):**
```
[lookup TA UUID] -> [ldelf loads ELF]
-> TA_CreateEntryPoint
-> TA_OpenSessionEntryPoint
-> "Hello World!"
-> "Got value: 42 from NW"
-> "Increase value to: 43"
-> [close session]
-> "Goodbye!"
-> TA_DestroyEntryPoint
-> [destroy context]
```

**Conclusion:** Flujo CA-TA end-to-end funcional. Demuestra el ciclo completo:
- Creacion del contexto y apertura de sesion.
- Invocacion de comando con paso de parametro (valor 42 enviado del NW al SW).
- La TA procesa el parametro (incrementa a 43) y devuelve el resultado al NW.
- Cierre de sesion y destruccion del contexto.
- Se observan todos los entry points del ciclo de vida de una TA (Create, OpenSession, InvokeCommand, CloseSession, Destroy).

---

### 8.2 AES - Cifrado simetrico en Secure World

**Resultado en Normal World:**
```
Prepare session with the TA
Prepare encode operation
Load key in TA
Reset ciphering operation in TA (IV reset)
Encode buffer from TA
Prepare decode operation
Load key in TA
Reset ciphering operation in TA (IV reset)
Decode buffer from TA
Clear text and decoded text match
```

**Resultado en Secure World:**
```
open session
alloc_resources
set_aes_key
reset_aes_iv
cipher_buffer (encode)
alloc_resources
set_aes_key
reset_aes_iv
cipher_buffer (decode)
close session
release session
destroy context
```

**Conclusion:** Operacion criptografica AES completa ejecutada integramente en el Secure World. Puntos clave:
- La **clave AES permanece aislada** en el SW en todo momento. Solo el texto cifrado/descifrado cruza la frontera NW-SW.
- Se demuestra el ciclo completo de cifrado-descifrado: el texto claro original coincide con el texto descifrado ("Clear text and decoded text match").
- Se utilizan operaciones separadas para encode y decode, cada una con su propia asignacion de recursos, carga de clave y reset de IV.
- Esto ilustra el modelo de seguridad del TEE: el NW delega las operaciones criptograficas al SW sin tener acceso al material criptografico.

---

### 8.3 Random - Generacion de aleatoriedad en Secure World

**Resultado en Normal World:**
```
Invoking TA to generate random UUID
Generated UUID: 0xc5c71a0364e9bfabcf39b8a844bf482
```

**Resultado en Secure World:**
```
random_number_generate called
"Generating random data over 16 bytes"
close session
destroy context
```

**Conclusion:** El Secure World dispone de una **fuente de aleatoriedad confiable** (TRNG o PRNG del TEE), completamente aislada del Normal World. Puntos clave:
- Se generan 16 bytes (128 bits) de datos aleatorios, formateados como UUID.
- La generacion ocurre integramente en el SW, garantizando que la entropia no puede ser manipulada desde el NW.
- Esto es fundamental para aplicaciones criptograficas: generacion de claves, nonces, IVs, etc.
- En el contexto del TFG, una fuente de aleatoriedad confiable es prerequisito para cualquier implementacion criptografica segura, incluyendo la criptografia post-cuantica.

---

## 9. Entorno de ejecucion desplegado

### Configuracion del laboratorio

| Componente | Version / Detalle |
|------------|-------------------|
| Plataforma | QEMU ARM v8 (aarch64-softmmu) |
| OP-TEE | 4.4.0 |
| ARM Trusted Firmware | BL1/BL2/BL31 v2.10.0 |
| U-Boot | 2023.07.02 |
| Consola Normal World | Puerto 54320 |
| Consola Secure World | Puerto 54321 |

### Notas de compilacion

- Compilacion realizada con `RUST_ENABLE=n` (ejemplos en Rust deshabilitados por incompatibilidad de version del compilador Rust con la version de OP-TEE).
- Plataforma de build: `PLATFORM=qemu_v8`.
- El entorno se gestiona desde `laboratorio/optee/build/` usando el sistema de build de OP-TEE basado en Makefiles.

### Comandos de referencia

```bash
# Aplicar correcciones de rutas
cd laboratorio/iot5g-tee-lab/
./run-pathfixes.sh
./run-toolchainsinpath.sh

# Compilar todo
cd laboratorio/optee/build/
make PLATFORM=qemu_v8 all

# Ejecutar QEMU
make PLATFORM=qemu_v8 run-only
```

### Acceso a consolas

Una vez lanzado QEMU, se accede a las consolas mediante:
- **Normal World:** `nc localhost 54320` o terminal dedicado.
- **Secure World:** `nc localhost 54321` o terminal dedicado.

---

## Notas finales

Este documento consolida todo el conocimiento adquirido durante la fase de laboratorio TEE/OP-TEE. Sirve como base de referencia para:

1. **Redaccion de la memoria:** Los conceptos y resultados aqui documentados se trasladaran a los capitulos correspondientes de `MemOverleaf/` una vez verificados y revisados.

2. **Contexto metodologico:** El trabajo con TEE establece la base para comprender los entornos de ejecucion segura en IoT, contexto necesario antes de abordar la implementacion de criptografia post-cuantica (ML-KEM, ML-DSA) sobre ESP32 con wolfSSL.

3. **Trazabilidad:** Cada seccion referencia su fuente (apuntes manuscritos, guia de laboratorio, resultados de pruebas) para mantener la trazabilidad del conocimiento.
