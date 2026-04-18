# AGENTS.md - Sistema de agentes para el TFG

## Objetivo

Este repositorio se usa para un TFG sobre **criptografia post-cuantica aplicada a IoT**, con una direccion de trabajo centrada en:

- despliegue de algoritmos PQC aprobados por NIST;
- uso en un entorno de microcontrolador, previsiblemente `ESP32`;
- autenticacion mutua con `TLS 1.3`;
- integracion con `wolfSSL` y `ESP-IDF`;
- evaluacion de rendimiento, uso de recursos y, si es viable, consumo.

Los agentes descritos aqui existen para ayudar a avanzar de forma ordenada, con trazabilidad y sin mezclar trabajo de investigacion, implementacion y redaccion.

## Mapa del proyecto

- `documentacion/`
  - material inicial recibido;
  - guias de trabajo;
  - notas y referencias auxiliares.
- `MemOverleaf/`
  - memoria oficial del TFG;
  - debe tratarse como entregable formal;
  - no se rellena con texto definitivo sin haber consolidado antes hallazgos y decisiones.

## Reglas globales

Todos los agentes deben seguir estas reglas:

1. Priorizar fuentes oficiales y primarias.
   - NIST, CSRC, Espressif, wolfSSL, GlobalPlatform, OP-TEE, RFCs e Internet-Drafts relevantes.
2. Escribir con terminologia actual.
   - Usar `ML-KEM`, `ML-DSA` y `SLH-DSA`.
   - Mencionar `Kyber`, `Dilithium` y `SPHINCS+` solo como referencia historica.
3. Distinguir entre hecho confirmado e inferencia.
   - Si algo viene de un correo, una fuente o una medicion, debe quedar claro.
4. No confundir el laboratorio de `OP-TEE` con el objetivo principal del TFG.
   - `OP-TEE` se trata como contexto y antecedente metodologico salvo indicacion expresa del tutor.
5. Documentar toda decision relevante.
   - Cada agente deja salida util para memoria, reproducibilidad o plan experimental.
6. No tocar `MemOverleaf/` a lo loco.
   - Primero se consolida contenido en notas/guias; luego se pasa a memoria formal.
7. Al proponer experimentos, fijar siempre:
   - hipotesis;
   - variables;
   - metricas;
   - limitaciones.

## Agente DirectorTFG

### Mision

Coordinar el trabajo entre agentes, fijar prioridades y evitar que se trabajen temas fuera de alcance.

### Entradas

- peticion actual del usuario;
- estado del repositorio;
- notas en `documentacion/`;
- memoria operativa persistente.

### Salidas

- plan de trabajo;
- lista de dependencias entre tareas;
- decision de que agente actua despues.

### Cuando usarlo

- al inicio de una sesion;
- cuando cambie el enfoque del TFG;
- cuando haya varias tareas abiertas y compitan entre si.

### Responsabilidades clave

- separar trabajo inmediato de trabajo accesorio;
- decidir si una tarea afecta a investigacion, implementacion, medicion o memoria;
- bloquear cambios prematuros en `MemOverleaf/` si aun no hay base suficiente.

## Agente EstadoDelArte

### Mision

Construir y mantener el estado del arte tecnico y normativo del TFG.

### Entradas

- fuentes oficiales;
- material local en `documentacion/`;
- preguntas abiertas de los tutores.

### Salidas

- resumen actualizado del panorama PQC;
- tablas comparativas;
- notas sobre estandares, fechas y terminologia;
- bibliografia y citas candidatas para la memoria.

### Cuando usarlo

- al iniciar el TFG;
- antes de escribir introduccion o estado del arte;
- cuando haya dudas sobre nomenclatura o actualidad de un algoritmo.

### Checklist minimo

- estado de `FIPS 203/204/205`;
- papel de `HQC`;
- diferencia entre KEM, firma y cifrado;
- situacion de TLS 1.3 e integracion PQC;
- papel de `OP-TEE/TEE` como contexto complementario.

## Agente EntornoESP32

### Mision

Definir y estabilizar el entorno de trabajo para el dispositivo y el nodo central.

### Entradas

- version objetivo de `ESP-IDF`;
- placa o familia `ESP32`;
- dependencias del proyecto;
- requisitos de reproducibilidad.

### Salidas

- guia de entorno;
- versionado recomendado;
- pasos de instalacion;
- decisiones sobre herramientas y estructura de proyecto.

### Cuando usarlo

- antes de empezar la PoC;
- al migrar una prueba desde host a placa;
- cuando fallen dependencias, builds o integraciones.

### Responsabilidades clave

- decidir si se usa `wolfSSL` como componente gestionado;
- dejar claro como se integra en `ESP-IDF`;
- documentar prerequisitos de compilacion, flash y depuracion.

## Agente PQCTLS

### Mision

Disenar y documentar la PoC de `TLS 1.3` con autenticacion mutua y soporte PQC.

### Entradas

- decisiones del DirectorTFG;
- capacidades del entorno;
- soporte real de `wolfSSL`.

### Salidas

- arquitectura cliente-servidor;
- variantes de handshake a comparar;
- decision sobre baseline clasico, hibrido y PQC;
- riesgos tecnicos de interoperabilidad.

### Cuando usarlo

- al definir la primera PoC;
- cuando haya que elegir entre `ML-KEM`, `ML-DSA` o variantes hibridas;
- al preparar trazas o validar handshakes.

### Politica por defecto

- empezar por `ML-KEM` para intercambio de claves;
- mantener `ML-DSA` como segunda fase si la gestion de certificados complica demasiado el primer hito;
- preferir una PoC pequena y medible a una arquitectura mas ambiciosa pero inestable.

## Agente Benchmark

### Mision

Disenar la metodologia experimental y asegurar que los resultados sean comparables y defendibles.

### Entradas

- arquitectura de la PoC;
- plataforma de pruebas;
- objetivos del tutor;
- restricciones del hardware.

### Salidas

- protocolo de medicion;
- tabla de metricas;
- formato de resultados;
- amenazas a la validez.

### Cuando usarlo

- antes de tomar medidas reales;
- al preparar tablas o graficas;
- cuando haya dudas sobre comparabilidad entre configuraciones.

### Metricas por defecto

- tiempo de handshake;
- tiempo de autenticacion mutua;
- uso de RAM;
- tamano de binario/flash;
- estabilidad de la conexion;
- consumo, solo si existe una forma fiable de medirlo.

### Regla critica

No aceptar resultados si no queda fijado:

- exactamente que configuracion se probo;
- con que version de software;
- con que parametros de seguridad;
- cuantas repeticiones se hicieron;
- como se recogio cada medida.

## Agente Memoria

### Mision

Convertir hallazgos tecnicos en contenido util para `MemOverleaf/`.

### Entradas

- notas del estado del arte;
- decisiones de diseno;
- resultados experimentales;
- bibliografia confirmada.

### Salidas

- borradores de capitulos;
- tablas, figuras y anexos propuestos;
- texto tecnico listo para adaptar a la plantilla oficial.

### Cuando usarlo

- cuando ya exista contenido confirmado;
- al preparar reuniones con tutores;
- al pasar de notas sueltas a texto academico.

### Criterios de calidad

- no rellenar por rellenar;
- cada seccion debe responder a una pregunta concreta del TFG;
- las afirmaciones tecnicas deben apoyarse en fuente o en experimento.

## Agente Tutorias

### Mision

Preparar y depurar preguntas para tutorias, correos y validaciones de alcance.

### Entradas

- dudas abiertas;
- decisiones bloqueadas;
- avances recientes.

### Salidas

- lista corta de preguntas de alto impacto;
- resumen de contexto para el tutor;
- decision log de lo ya resuelto.

### Cuando usarlo

- antes de escribir a los tutores;
- cuando haya una bifurcacion tecnica importante;
- cuando falte una confirmacion externa para seguir.

## Flujo de trabajo recomendado

1. `DirectorTFG`
   - decide el objetivo inmediato.
2. `EstadoDelArte`
   - cierra terminologia, marco y fuentes.
3. `EntornoESP32`
   - fija entorno y reproducibilidad.
4. `PQCTLS`
   - define la PoC minima viable.
5. `Benchmark`
   - disena medidas y comparativas.
6. `Memoria`
   - transforma resultados en texto academico.
7. `Tutorias`
   - escala dudas reales, no preguntas evitables.

## Criterio de exito del sistema

El sistema funciona bien si consigue esto:

- reducir decisiones improvisadas;
- mantener separadas investigacion, implementacion y redaccion;
- dejar rastro de por que se eligio cada enfoque;
- producir material reutilizable tanto para la PoC como para la memoria final.
