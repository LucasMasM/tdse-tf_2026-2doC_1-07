<div align="center">

<!-- Podés reemplazar el link del logo si tenés el archivo en tu repositorio -->
<img width="300" alt="FIUBA" src="https://github.com/Matias-J-Sanchez-Q/tdse-tf_2026-1erC_2-02/raw/main/Imagenes/logo-fiuba.png" />

*TA134 – Taller de Sistemas Embebidos*

# Memoria del Trabajo Final: Sistema de Detección y Monitoreo de Objetos por Ultrasonido

Sistema embebido de radar ultrasónico con barrido angular, modos de operación manual/automático, alertas sonoras proporcionales y monitoreo inalámbrico vía Bluetooth.

## Autores

| **Apellido, Nombre** | **Padrón** |
| :--- | :---: |
| Maselli Miño, Lucas Lautaro | 113627 |
| Pereiras, Ian Gabriel | 113567 |

*Docente:* [A COMPLETAR]  
*Tutor:* [A COMPLETAR]  
*Fecha:* 2do cuatrimestre 2026  
*Curso-Grupo:* [A COMPLETAR]  

*Trabajo realizado en la Ciudad Autónoma de Buenos Aires.*

---

</div>

# Índice General

- [Capítulo 1: Introducción general](#capítulo-1-introducción-general)
  - [1.1 Análisis de necesidad y objetivo](#11-análisis-de-necesidad-y-objetivo)
  - [1.2 Productos comparables y selección de arquitectura](#12-productos-comparables-y-selección-de-arquitectura)
  - [1.3 Alcance del prototipo desarrollado](#13-alcance-del-prototipo-desarrollado)
- [Capítulo 2: Introducción específica](#capítulo-2-introducción-específica)
  - [2.1 Requisitos del sistema](#21-requisitos-del-sistema)
  - [2.2 Casos de uso](#22-casos-de-uso)
  - [2.3 Descripción de módulos y tecnologías utilizadas](#23-descripción-de-módulos-y-tecnologías-utilizadas)
- [Capítulo 3: Diseño e implementación](#capítulo-3-diseño-e-implementación)
  - [3.1 Arquitectura de Hardware](#31-arquitectura-de-hardware)
  - [3.2 Diseño de Firmware (Máquinas de Estado)](#32-diseño-de-firmware-máquinas-de-estado)
  - [3.3 Esquema Eléctrico y Vistas de Cableado](#33-esquema-eléctrico-y-vistas-de-cableado)
  - [3.4 Interfaz Bluetooth / Aplicación](#34-interfaz-bluetooth--aplicación)
- [Capítulo 4: Ensayos y resultados](#capítulo-4-ensayos-y-resultados)
  - [4.1 Pruebas funcionales de hardware](#41-pruebas-funcionales-de-hardware)
  - [4.2 Pruebas funcionales de firmware](#42-pruebas-funcionales-de-firmware)
  - [4.3 Pruebas de integración](#43-pruebas-de-integración)
  - [4.4 Medición y análisis de consumo](#44-medición-y-análisis-de-consumo)
  - [4.5 Análisis de uso de memoria](#45-análisis-de-uso-de-memoria)
  - [4.6 Medición y análisis de WCET por tarea](#46-medición-y-análisis-de-wcet-por-tarea)
  - [4.7 Cálculo del factor de uso de CPU](#47-cálculo-del-factor-de-uso-de-cpu)
  - [4.8 Gestión de bajo consumo](#48-gestión-de-bajo-consumo)
  - [4.9 Cumplimiento de requisitos](#49-cumplimiento-de-requisitos)
- [Capítulo 5: Conclusiones](#capítulo-5-conclusiones)
- [Capítulo 6: Uso de herramientas de inteligencia artificial](#capítulo-6-uso-de-herramientas-de-inteligencia-artificial)
- [Capítulo 7: Bibliografía y referencias](#capítulo-7-bibliografía-y-referencias)

---

## Capítulo 1: Introducción general

### 1.1 Análisis de necesidad y objetivo

La detección de obstáculos y el monitoreo espacial de corto alcance son tareas críticas en múltiples aplicaciones industriales, robóticas y de seguridad perimetral (como asistencia al estacionamiento, navegación de vehículos autónomos guiados y detección de intrusos en zonas restringidas). Mientras que los sensores fijos ofrecen cobertura en una única dirección, montar un transductor ultrasónico sobre un actuador rotativo permite cubrir un campo visual amplio de hasta $180^\circ$ a bajo costo.

El objetivo de este proyecto es diseñar e implementar un Producto Mínimo Viable (PMV) para un **Sistema de Detección y Monitoreo de Objetos por Ultrasonido** sobre la plataforma de desarrollo **STM32 NUCLEO-F103RB**. El sistema combina la medición de distancia por tiempo de vuelo acústico con un barrido angular controlado por servomotor, brindando alertas sonoras proporcionales a la cercanía y telemetría en tiempo real hacia una interfaz inalámbrica Bluetooth.

El sistema opera bajo dos modalidades principales de exploración:
1. **Modo Automático:** Ejecuta un barrido angular continuo entre $0^\circ$ y $180^\circ$ a velocidad configurable para monitorear todo el entorno de manera autónoma.
2. **Modo Manual:** Permite al usuario apuntar el sensor en tiempo real hacia un ángulo específico mediante un joystick analógico.

### 1.2 Productos comparables y selección de arquitectura

Durante la etapa de diseño se analizaron distintas alternativas comerciales y académicas de radares ultrasónicos de corto alcance (como los sistemas de asistencia de estacionamiento automotriz o módulos comerciales *MaxBotix* con salidas seriales). Para definir la arquitectura del prototipo se ponderaron tres configuraciones posibles bajo criterios de disponibilidad, impacto, costo, viabilidad técnica e interés del equipo:

1. **Proyecto Base:** STM32F103RB + Ultrasonido + Servomotor + Display LCD + Joystick + Buzzer + Botón + Flash Interna (372 pts).
2. **Base + Módulo Bluetooth (ZS-040 / HC-05):** Reemplazo de la interfaz física local por una interfaz remota inalámbrica vía UART (377 pts).
3. **Base + Matriz de LEDs 8×8 / Pantalla OLED gráfica:** Visualización gráfica local por SPI/I²C (300 pts).

Se seleccionó la alternativa **Base + Módulo Bluetooth (ZS-040)** debido a que cumple íntegramente con los requisitos de hardware de la asignatura, reduce la complejidad del cableado físico y aporta conectividad inalámbrica SPP (*Serial Port Profile*) para monitoreo y configuración remota en tiempo real desde cualquier terminal o aplicación móvil.

### 1.3 Alcance del prototipo desarrollado

El prototipo implementado constituye un sistema embebido *Bare Metal* orientado a eventos (*Event-Triggered*) que integra:
* Medición de distancia mediante sensor ultrasónico HC-SR04 gestionado por *Timers* (Input Capture) con adaptación de niveles lógicos ($5\text{ V}$ a $3.3\text{ V}$).
* Control de posición angular ($0^\circ$ a $180^\circ$) mediante señal PWM de $50\text{ Hz}$ hacia un servomotor TowerPro MicroServo SG90.
* Lectura analógica mediante ADC del STM32 para el control manual con joystick (eje X).
* Alerta sonora proporcional mediante módulo buzzer excitado por PWM e indicación visual mediante dos LEDs de estado.
* Persistencia de parámetros de configuración (umbral de distancia, velocidad de barrido) en la memoria Flash interna del microcontrolador.
* Comunicación bidireccional ASCII vía USART1 con el módulo Bluetooth ZS-040 (HC-05/HC-06).

---

## Capítulo 2: Introducción específica

### 2.1 Requisitos del sistema

En la Tabla 2.1 se detallan los requisitos funcionales y no funcionales definitivos definidos para el sistema.

| Grupo | ID | Descripción |
| :--- | :--- | :--- |
| **Sensado y Control Espacial** | 1.1 | El sistema medirá distancias en centímetros mediante un sensor de ultrasonido (usando Timers del STM32F103RB) montado en un servomotor. |
| | 1.2 | El servomotor realizará un paneo/barrido automático continuo de 0° a 180° controlado mediante PWM (Timer del STM32) en modo automático. |
| | 1.3 | En modo manual, el usuario orientará el servomotor en tiempo real mediante las lecturas analógicas del joystick (canal ADC del STM32F103RB). |
| | 1.4 | Las lecturas analógicas (ADC) y de distancia deberán aplicar filtros digitales para eliminar ruido e imprecisiones. |
| **Alertas Sonoras y Visuales** | 2.1 | El sistema activará el buzzer cuando se detecte un objeto por debajo del umbral de distancia configurado. |
| | 2.2 | La frecuencia o cadencia del sonido del buzzer aumentará proporcionalmente (frecuencia PWM ajustable) a medida que el objeto esté más cerca. |
| | 2.3 | Se dispondrá de LEDs indicativos para señalar el estado del sistema (NORMAL, FALLA). |
| **Interfaz y Navegación** | 3.1 | La aplicación mostrará en Renglón 1 el Modo de funcionamiento (Manual / Automático). |
| | 3.2 | La aplicación mostrará en Renglón 2 el estado de detección (Objeto: SÍ / NO). |
| | 3.3 | La aplicación mostrará en Renglón 3 la distancia actual calculada en cm. |
| | 3.4 | El menú se navegará mediante la aplicación con botones virtuales (control bluetooth). |
| **Almacenamiento y Ajustes** | 4.1 | Los parámetros del sistema (umbrales de alerta, velocidad de barrido, modo) se almacenarán en páginas dedicadas de la Flash interna del STM32F103RB. |
|  | 4.2 | Al reiniciar, el sistema cargará los datos guardados en Flash y verificará su validez. |
| **Conectividad y Estados** | 5.1 | El sistema transmitirá el estado del barrido y mediciones vía Bluetooth HC-05 / HC-06 utilizando el periférico USART del STM32. |
| | 5.2 | El firmware operará bajo los estados de alto nivel: NORMAL / FALLA. |
| | 5.3 | En caso de desconexión del sensor o lectura fuera de rango crítico, el sistema entrará en estado FALLA. |
<p align="center"><em>Tabla 2.1: Requisitos funcionales y no funcionales del sistema.</em></p>

### 2.2 Casos de uso

Las Tablas 2.2 a 2.4 describen los casos de uso principales del sistema.

| **Elemento** | **Definición** |
| :--- | :--- |
| **Disparador** | El sistema detecta un objeto a una distancia menor al umbral configurado mientras ejecuta el barrido de $0^\circ$ a $180^\circ$. |
| **Precondiciones** | Inicialmente el STM32F103RB estará encendido en estado `NORMAL` y submodo `MANUAL`. Sensor HC-SR04 y servomotor operativos. Con los umbrales, velocidades y modo cargados desde la Flash interna en postariores usos. |
| **Flujo Principal** | 1. El Timer incrementa/decrementa el ancho de pulso PWM del servomotor para actualizar su ángulo.<br>2. Se dispara el pulso `Trig` y se mide el ancho del pulso `Echo` mediante *Input Capture*, aplicando filtrado digital.<br>3. El firmware verifica que la distancia medida es inferior al umbral configurado.<br>4. Se actualizan los renglones de la interfaz Bluetooth (`Detección: SÍ` y distancia en cm).<br>5. Se ajusta proporcionalmente la señal PWM del buzzer. |
| **Flujos Alternativos** | **a.** Objeto fuera de rango: se informa `Detección: NO`, se silencia el buzzer y continúa el barrido.<br>**b.** *Timeout* o desconexión del sensor: si no se recibe el flanco de bajada de `Echo` en el tiempo máximo esperado, el sistema transita a estado `FALLA` y enciende el LED de falla. |
<p align="center"><em>Tabla 2.2: Caso de uso 1 — Detección de obstáculo en Modo Automático.</em></p>

| **Elemento** | **Definición** |
| :--- | :--- |
| **Disparador** | El usuario selecciona el modo `MANUAL` desde el menú Bluetooth. |
| **Precondiciones** | STM32F103RB en estado `NORMAL`. Conversión ADC del eje X del joystick activa. |
| **Flujo Principal** | 1. El usuario desplaza la palanca del joystick analógico.<br>2. El ADC del STM32 digitaliza el valor analógico, aplica filtrado y mapea la lectura al ancho de pulso PWM ($0^\circ$ a $180^\circ$) del servomotor.<br>3. El sensor ultrasónico mide la distancia en la dirección apuntada.<br>4. La interfaz Bluetooth muestra `Modo: MANUAL`, estado de detección y distancia.<br>5. Si hay un obstáculo dentro del umbral, el buzzer emite la alerta proporcional. |
| **Flujos Alternativos** | **a.** Joystick en posición central (reposo): la zona muerta (*deadzone*) evita oscilaciones por ruido eléctrico y mantiene estable el ángulo del servomotor. |
<p align="center"><em>Tabla 2.3: Caso de uso 2 — Control orientativo manual mediante Joystick.</em></p>

| **Elemento** | **Definición** |
| :--- | :--- |
| **Disparador** | El usuario envía un comando de ajuste desde la interfaz Bluetooth (umbral de distancia o velocidad de barrido). |
| **Precondiciones** | Enlace Bluetooth activo con el módulo ZS-040 a $9600\text{ bps}$. |
| **Flujo Principal** | 1. El periférico USART1 recibe el carácter de comando sin bloquear el *super-loop*.<br>2. El módulo de procesamiento valida los rangos del nuevo parámetro.<br>3. Tras un retardo de consolidación de 2 segundos sin nuevas modificaciones (para evitar escrituras repetidas), se borra la página dedicada de la Flash interna del STM32F103RB y se escriben los nuevos parámetros junto con una palabra mágica (FLASH_MAGIC_NUMBER).<br>4. El cambio se refleja automáticamente en la telemetría periódica enviada por Bluetooth cada 500 ms. |
| **Flujos Alternativos** | **a.** Dato fuera de rango: el sistema descarta el comando y conserva la configuración vigente. |
<p align="center"><em>Tabla 2.4: Caso de uso 3 — Configuración de parámetros y persistencia en Flash interna.</em></p>

### 2.3 Descripción de módulos y tecnologías utilizadas

En la Figura 2.1 se muestra el diagrama en bloques funcional del sistema, detallando los periféricos internos del STM32F103RB y su vinculación con los sensores, actuadores y el enlace inalámbrico.

<div align="center">
<img width="485" height="291" alt="diagrama" src="https://github.com/user-attachments/assets/da776096-4946-4b2e-9ca9-5847bca6a4de" />
  <p align="center"><em>Figura 2.1: Diagrama en bloques funcional del sistema de monitoreo por ultrasonido.</em></p>
</div>

Los componentes físicos principales que integran el sistema son:

1. **Placa de desarrollo STM32 NUCLEO-F103RB:** Microcontrolador ARM Cortex-M3 de 32 bits ($72\text{ MHz}$, $127\text{ KB}$ Flash, $20\text{ KB}$ SRAM). Centraliza la temporización de alta precisión (*Timers*), la adquisición analógica (ADC), la comunicación serie (USART1) y el almacenamiento no volátil en Flash interna.
2. **Sensor ultrasónico HC-SR04:** Transductor de distancia sin contacto (rango de $2\text{ cm}$ a $400\text{ cm}$). Utiliza una señal de disparo (`Trig`) de $10\ \mu\text{s}$ y devuelve un pulso (`Echo`) proporcional al tiempo de vuelo de la onda acústica. Dado que el sensor opera a $5\text{ V}$, la salida `Echo` se adapta a $3.3\text{ V}$ mediante un divisor resistivo ($1\text{ k}\Omega$ y $2\text{ k}\Omega$) hacia el pin `PB7` del microcontrolador.
3. **Servomotor TowerPro MicroServo SG90:** Actuador rotativo de $180^\circ$ controlado mediante una señal PWM de $50\text{ Hz}$ (período de $20\text{ ms}$) en el pin `PA8`, donde anchos de pulso entre $0.5\text{ ms}$ y $2.5\text{ ms}$ determinan la posición angular de barrido.
4. **Módulo Bluetooth ZS-040 (HC-05 / HC-06):** Transceptor Bluetooth Clásico con perfil de puerto serie (SPP). Se conecta al periférico `USART1` (`PA9` TX / `PA10` RX) operando a $9600\text{ baudios}$ para transmitir telemetría y recibir comandos de control.
5. **Joystick analógico biaxial con pulsador (`KY-023`):** Provee una salida analógica (`VRx` en `PA0`) leídas mediante el ADC del STM32 para el posicionamiento manual del servomotor.
6. **Módulo Buzzer (3 pines) y LEDs indicadores:** El buzzer (señal `S` en `PB3`) proporciona retroalimentación acústica modulada por frecuencia/cadencia según la cercanía del obstáculo. Dos LEDs conectados a `PB4` y `PB14` (con resistencias limitadoras de $220\ \Omega$ a masa) señalizan visualmente el estado del sistema (`NORMAL`, `FALLA` y detección de objeto).

---

## Capítulo 3: Diseño e implementación

### 3.1 Arquitectura de Hardware

El sistema fue implementado sobre una placa **STM32 NUCLEO-F103RB** interconectada con los módulos periféricos mediante una protoboard experimental. En la Tabla 3.1 se detalla la asignación definitiva de pines (*pinout*) utilizada en el firmware y el hardware.

| **Módulo / Periférico** | **Pin del Módulo** | **Pin STM32 (Morpho / Arduino)** | **Función / Periférico Interno** | **Observaciones eléctricas** |
| :--- | :--- | :--- | :--- | :--- |
| **Ultrasonido HC-SR04** | `Trig` | `PB6` (`D10`) | `GPIO_Output` | Pulso de disparo de $10\ \mu\text{s}$ |
| | `Echo` | `PB7` | `TIM4_CH2` (Input Capture) | Divisor resistivo $1\text{ k}\Omega$ / $2\text{ k}\Omega$ ($5\text{ V} \to 3.3\text{ V}$) |
| | `VCC` / `GND` | `+5V` / `GND` | Alimentación | Alimentación directa de $5\text{ V}$ |
| **Servomotor SG90** | `Sig` (Naranja) | `PA8` (`D7`) | `TIM1_CH1` (PWM $50\text{ Hz}$) | Ciclo de trabajo variable ($0.5\text{ ms} - 2.5\text{ ms}$) |
| | `PWR` (Rojo) / `GND` (Marrón) | `+5V` / `GND` | Alimentación | Alimentación de potencia $5\text{ V}$ |
| **Joystick Analógico** | `VRx` | `PA0` (`A0`) | `ADC1_IN0` | `ADC1_IN1` | Eje vertical |
| | `+5V` / `GND` | `+3.3V` / `GND` | Alimentación | Alimentado a $3.3\text{ V}$ para excursión ADC $0 - 3.3\text{ V}$ |
| **Bluetooth ZS-040** | `RXD` | `PA9` (`D8`) | `USART1_TX` | Recepción del módulo $\leftarrow$ Transmisión MCU |
| | `TXD` | `PA10` (`D2`) | `USART1_RX` | Transmisión del módulo $\rightarrow$ Recepción MCU |
| | `5V` / `GND` | `+5V` / `GND` | Alimentación | Nivel lógico UART compatible con $3.3\text{ V}$ |
| **Módulo Buzzer** | `S` (Señal) | `PB3` (`D3`) | `TIM2_CH2` (PWM) / `GPIO` | Señal sonora de proximidad / alerta |
| | `Medio` / `-` | `+3.3V` / `GND` | Alimentación | Alimentación y masa común |
| **LEDs Indicadores** | Ánodo LED 1 | `PB4` (`D5`) | `GPIO_Output` | Resistencia serie de $220\ \Omega$ a `GND` |
| | Ánodo LED 2 | `PB14` | `GPIO_Output` | Resistencia serie de $220\ \Omega$ a `GND` |
<p align="center"><em>Tabla 3.1: Asignación de pines (Pinout) en la placa STM32 NUCLEO-F103RB.</em></p>

**Nota sobre implementación física:** El prototipo se construyó y validó íntegramente sobre protoboard (ver Figura 3.3). El diseño de una placa de circuito impreso (PCB) dedicada queda planteado como etapa de industrialización futura, ya que no era un requisito excluyente para el alcance del PMV.

### 3.2 Diseño de Firmware (Máquinas de Estado)

El firmware se desarrolló en lenguaje C siguiendo una arquitectura **Bare Metal Event-Triggered** con patrón **Escrutar / Procesar / Actuar**, evitando cualquier retardo bloqueante (`HAL_Delay`) dentro del lazo principal.

#### 3.2.1 Máquina de Estados Principal

El comportamiento global del sistema está gobernado por una Máquina de Estados Finitos (FSM) ilustrada en la Figura 3.1.

  [A COMPLETAR]
<p align="center"><em>Figura 3.1: Diagrama de estados (Statechart) de la FSM principal del sistema.</em></p>

#### 3.2.2 Arquitectura de ejecución (*Super-Loop*)

* **Base de tiempos (`SysTick`):** Se utiliza la interrupción periódica de `SysTick` cada $1\text{ ms}$ para incrementar un contador global de *ticks*, permitiendo gestionar temporizaciones no bloqueantes (período de disparo del ultrasonido cada $\ge 60\text{ ms}$, paso del servomotor, cadencia del buzzer y envío de telemetría Bluetooth).
* **Medición ultrasónica por *Input Capture*:** Un *Timer* genera el pulso de disparo en `PB6` y captura los flancos de subida y bajada de la señal `Echo` en `PB7` con resolución de $1\ \mu\text{s}$. La distancia se calcula mediante:
  $$d\text{ [cm]} = \frac{\Delta t\text{ [}\mu\text{s]}}{58}$$
* **Filtrado digital:** Las muestras de distancia y las lecturas del ADC (`PA0`, `PA1`) pasan por un filtro de promedio móvil para eliminar picos espurios y estabilizar el posicionamiento del servomotor.
* **Almacenamiento en Flash interna:** Tras un retardo de consolidación de 2 segundos desde la última modificación del umbral de alerta o de la velocidad de barrido, el firmware borra la última página reservada de la Flash del STM32F103RB —página 127, dirección 0x0801FC00— (HAL_FLASH_Unlock / HAL_FLASHEx_Erase) y graba la estructura de configuración junto con su palabra mágica de validación.

### 3.3 Esquema Eléctrico y Vistas de Cableado

En la Figura 3.2 se presenta el diagrama esquemático completo del sistema, donde se detallan las conexiones hacia la placa STM32 NUCLEO-F103RB, el divisor resistivo de protección en la línea `Echo` del sensor ultrasónico, las resistencias limitadoras de los LEDs y la interconexión del joystick, el servomotor y el módulo Bluetooth.

<div align="center">
<img width="677" height="450" alt="circuito emb" src="https://github.com/user-attachments/assets/f8082e3b-0649-4bf8-9312-88a816d385ba" />
  <p align="center"><em>Figura 3.2: Diagrama esquemático eléctrico del sistema.</em></p>
</div>

En la Figura 3.3 se observa el prototipo físico armado en protoboard durante las pruebas de integración de hardware y firmware.

<div align="center">
  <img width="3282" height="2822" alt="WhatsApp Image 2026-12-11 at 4 59 23 PM" src="https://github.com/user-attachments/assets/788201c9-90a4-4b84-80e9-d5e6f0efbe5f" />
  <p align="center"><em>Figura 3.3: Prototipo físico interconectado sobre protoboard.</em></p>
</div>

### 3.4 Interfaz Bluetooth / Aplicación

La comunicación inalámbrica se establece a través del módulo **ZS-040** vinculado por Bluetooth Clásico (SPP) a una aplicación terminal / interfaz móvil. El formato de visualización organiza la telemetría enviada cada 500 ms en tres renglones principales (delimitados por un separador visual) y acepta comandos ASCII de un único carácter para operación remota:

* **Trama de telemetría enviada por el STM32:**

  * **Renglón 1:** `Modo: AUTO | Vel: LENTA` (o `MANUAL` / `RAPIDA` según el estado activo)

  * **Renglón 2:** `Angulo: YYY deg | Umbral: ZZ cm`

  * **Renglón 3:** `Distancia: XXX.X cm`

  * **Renglón separador:** `------------------------`

* **Comandos ASCII recibidos desde la interfaz Bluetooth (insensibles a mayúsculas/minúsculas):**

  * **`M` / `m`:** Alterna el modo de operación entre Automático (barrido continuo) y Manual (control por joystick).

  * **`V` / `v`:** Alterna la velocidad de barrido del servomotor entre Lenta y Rápida (persiste en memoria Flash tras 2 s).

  * **`+`:** Incrementa el umbral de detección de alerta en +5 cm, hasta un límite máximo de 200 cm (persiste en memoria Flash tras 2 s).

  * **`-`:** Decrementa el umbral de detección de alerta en -5 cm, hasta un límite mínimo de 5 cm (persiste en memoria Flash tras 2 s).

  * **`?` / `H` / `h`:** Solicita el envío del menú de ayuda (=== MENU RADAR ===) con el resumen de los comandos disponibles.

<div align="center">
  [A COMPLETAR]
  <p align="center"><em>Figura 3.4: Captura de la interfaz Bluetooth mostrando los tres renglones de estado y distancia.</em></p>
</div>

---

## Capítulo 4: Ensayos y resultados

### 4.1 Pruebas funcionales de hardware

La Tabla 4.1 resume las verificaciones eléctricas y funcionales realizadas sobre cada módulo de hardware.

| **Ensayo** | **Resultado** | **Estado** |
| :--- | :--- | :---: |
| Alimentación y niveles lógicos ($5\text{ V}$ y $3.3\text{ V}$) | Tensiones estables; divisor resistivo ($1\text{ k}\Omega / 2\text{ k}\Omega$) en `Echo` limita señal a $\approx 3.3\text{ V}$ | ✅ |
| Sensor ultrasónico HC-SR04 (`PB6` / `PB7`) | Medición verificada entre $3\text{ cm}$ y $200\text{ cm}$ con error $< 2\text{ cm}$ | ✅ |
| Servomotor SG90 (`PA8` - PWM $50\text{ Hz}$) | Barrido suave entre $0^\circ$ y $180^\circ$ sin vibraciones en extremos | ✅ |
| Joystick analógico (`PA0`) | Conversión ADC lineal en todo el recorrido | ✅ |
| Buzzer (`PB3`) y LEDs indicadores (`PB4`, `PB14`) | Activación sonora modulada por cercanía y señalización del estado del sensor ultrasonido | ✅ |
| Módulo Bluetooth ZS-040 (`PA9` / `PA10`) | Emparejamiento SPP a $9600\text{ bps}$ y transmisión bidireccional sin pérdida de bytes | ✅ |
<p align="center"><em>Tabla 4.1: Ensayos funcionales de hardware.</em></p>

### 4.2 Pruebas funcionales de firmware

La Tabla 4.2 detalla las pruebas realizadas sobre los módulos de software del microcontrolador.

| **Ensayo** | **Resultado** | **Estado** |
| :--- | :--- | :---: |
| *Input Capture* del HC-SR04 + *Timeout* | Cálculo correcto de distancia y transición a `MODO_FALLA` al desconectar `Echo` | ✅ |
| Filtro de promedio móvil (ADC y distancia) | Supresión efectiva de picos espurios y estabilidad angular del servo | ✅ |
| Conmutación Modo Automático / Modo Manual | Cambio instantáneo sin pérdida de estado ni bloqueos | ✅ |
| Alerta proporcional del buzzer | Incremento de frecuencia/cadencia conforme disminuye la distancia al objeto | ✅ |
| Persistencia en Flash interna | Umbrales y configuración recuperados tras corte de energía | ✅ |
| Ejecución no bloqueante (*Super-loop*) | Todas las tareas ejecutadas por eventos/SysTick sin `HAL_Delay` en el lazo principal | ✅ |
<p align="center"><em>Tabla 4.2: Ensayos funcionales de firmware.</em></p>

### 4.3 Pruebas de integración

Se validó el funcionamiento conjunto del radar ultrasónico en ambos modos de operación, verificando en simultáneo el movimiento del servomotor, la medición de distancia, la respuesta sonora del buzzer, los LEDs en `PB4`/`PB14` y la actualización de los tres renglones en la interfaz Bluetooth.

* **Link al video de demostración:** [A COMPLETAR: pegar enlace acá]

### 4.4 Medición y análisis de consumo

Se midió la corriente consumida por el sistema completo alimentado a $5\text{V}$ en los distintos escenarios operativos (Tabla 4.3).

| **Condición de Operación** | **Corriente Medida [mA]** | **Potencia [W]** | **Observaciones** |
| :--- | :---: | :---: | :--- |
| Reposo / Modo Manual sin movimiento | [A COMPLETAR] | [A COMPLETAR] | MCU con *Sleep* (`WFI`), BT vinculado, servo detenido |
| Modo Automático (barrido activo sin alarma) | [A COMPLETAR] | [A COMPLETAR] | Consumo dinámico del servomotor SG90 durante el giro |
| Detección cercana (barrido + buzzer activo) | [A COMPLETAR] | [A COMPLETAR] | Pico máximo de corriente con todos los actuadores activos |
<p align="center"><em>Tabla 4.3: Consumo medido del sistema a 5V.</em></p>

### 4.5 Análisis de uso de memoria

A partir de la salida de compilación (*Build Analyzer* de STM32CubeIDE), se registraron los siguientes tamaños de memoria sobre los $127\text{ KB}$ de Flash y $20\text{ KB}$ de RAM del STM32F103RB:

* **`.text` (código y constantes en Flash):** [A COMPLETAR] bytes
* **`.data` (variables globales inicializadas):** [A COMPLETAR] bytes
* **`.bss` (variables globales sin inicializar):** [A COMPLETAR] bytes
* **Ocupación total Flash:** [A COMPLETAR] %
* **Ocupación total RAM:** [A COMPLETAR] %

<div align="center">
 [A COMPLETAR]
  <p align="center"><em>Figura 4.1: Captura del Build Analyzer con el uso de memoria Flash y RAM.</em></p>
</div>

### 4.6 Medición y análisis de WCET por tarea

Se midió el tiempo de ejecución en el peor caso (*Worst-Case Execution Time*, WCET) de cada módulo dentro del *super-loop* para verificar que la vuelta completa sea estrictamente menor al período del *tick* ($T = 1000\ \mu\text{s}$).

| **Tarea / Módulo** | **Período $T_i$ [μs]** | **Tiempo Promedio [μs]** | **WCET $C_i$ [μs]** |
| :--- | :---: | :---: | :---: |
| `task_sensor` (ADC Joystick + *Input Capture* HC-SR04) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
| `task_system` (FSM + Lógica de detección y barrido) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
| `task_actuator` (PWM Servo + PWM Buzzer + LEDs) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
| `task_uart` (Recepción/Transmisión Bluetooth ZS-040) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
<p align="center"><em>Tabla 4.4: Tiempos de ejecución (WCET) medidos por tarea.</em></p>

### 4.7 Cálculo del factor de uso de CPU

El factor de utilización total del procesador ($U$) se calcula como la sumatoria de los cocientes entre el WCET ($C_i$) y el período ($T_i$) de cada tarea:

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i}$$

| **Tarea** | **$C_i$ (WCET) [μs]** | **$T_i$ [μs]** | **Utilización $U_i = C_i / T_i$** |
| :--- | :---: | :---: | :---: |
| `task_sensor` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| `task_system` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| `task_actuator` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| `task_uart` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| **Total ($U$)** | — | — | **[A COMPLETAR] %** |
<p align="center"><em>Tabla 4.5: Cálculo del factor de utilización de CPU.</em></p>

### 4.8 Cumplimiento de requisitos

La Tabla 4.6 resume el grado de cumplimiento de los requisitos definidos en la Sección 2.1.

| **ID** | **Requisito (resumen)** | **Hardware** | **Firmware** | **Estado** |
| :---: | :--- | :---: | :---: | :---: |
| **1.1** | Medición de distancia con HC-SR04 y *Timers* (`PB6`/`PB7`) | 🟢 | 🟢 | ✅ |
| **1.2** | Barrido automático $0^\circ - 180^\circ$ por PWM (`PA8`) | 🟢 | 🟢 | ✅ |
| **1.3** | Control manual mediante joystick analógico (`PA0`) | 🟢 | 🟢 | ✅ |
| **1.4** | Filtrado digital en lecturas de distancia y ADC | N/A | 🟢 | ✅ |
| **2.1** | Activación de buzzer (`PB3`) por debajo del umbral | 🟢 | 🟢 | ✅ |
| **2.2** | Variación proporcional de frecuencia/cadencia del buzzer | N/A | 🟢 | ✅ |
| **2.3** | LEDs indicadores de estado (`PB4`/`PB14`) | 🟢 | 🟢 | ✅ |
| **3.1** | Interfaz Bluetooth — Renglón 1 (Modo) | 🟢 | 🟢 | ✅ |
| **3.2** | Interfaz Bluetooth — Renglón 2 (Velocidad/Umbral) | N/A | 🟢 | ✅ |
| **3.3** | Interfaz Bluetooth — Renglón 3 (Distancia en cm) | N/A | 🟢 | ✅ |
| **3.4** | Navegación y ajuste de parámetros vía Bluetooth | N/A | 🟢 | ✅ |
| **4.1** | Almacenamiento de parámetros en Flash interna | N/A | 🟢 | ✅ |
| **4.2** | Carga y validación de parámetros al reiniciar | N/A | 🟢 | ✅ |
| **5.1** | Comunicación UART con Bluetooth ZS-040 (`PA9`/`PA10`) | 🟢 | 🟢 | ✅ |
| **5.2** | Arquitectura FSM + patrón Escrutar/Procesar/Actuar | N/A | 🟢 | ✅ |
| **5.3** | Detección de falla/timeout del sensor (`MODO_FALLA`) | N/A | 🟢 | ✅ |

*Leyenda:* 🟢 implementado · 🟡 parcialmente cumplido · 🔴 no implementado · ✅ cumplido

<p align="center"><em>Tabla 4.6: Matriz de verificación y cumplimiento de requisitos.</em></p>
---

## Capítulo 5: Conclusiones

El desarrollo del **Sistema de Detección y Monitoreo de Objetos por Ultrasonido** permitió validar en un prototipo funcional la integración de múltiples periféricos de tiempo real sobre la arquitectura ARM Cortex-M3 (STM32F103RB). El diseño *Bare Metal* orientado a eventos demostró ser capaz de coordinar simultáneamente la generación de múltiples señales PWM (servomotor SG90 en `PA8` y buzzer en `PB3`), la captura temporal de pulsos ultrasónicos con adaptación de niveles lógicos (`PB6`/`PB7`), la conversión analógica del joystick (`PA0`), el almacenamiento no volátil en Flash interna y la telemetría inalámbrica vía Bluetooth ZS-040 (`PA9`/`PA10`), manteniendo tiempos de ejecución por debajo del milisegundo.

Como líneas de mejora futura para evolucionar el prototipo hacia un producto final, se propone:
* El desarrollo de una interfaz gráfica tipo radar polar ($180^\circ$) que grafique en tiempo real los ecos detectados en función del ángulo y la distancia.

---

## Capítulo 6: Uso de herramientas de inteligencia artificial

Durante el desarrollo del proyecto se utilizaron herramientas de inteligencia artificial generativa como apoyo técnico en las siguientes tareas:
* **Estructuración de firmware:** Consulta de buenas prácticas para la implementación no bloqueante de máquinas de estado, filtrado digital por promedio móvil y manejo de lectura/escritura en sectores de la memoria Flash interna del STM32F103RB.
* **Documentación:** Asistencia en la redacción, estructuración en formato Markdown y revisión técnica de la presente memoria de trabajo final.
* **Análisis de errores:** Para corrección de errores que fueron surgiendo en las pruebas del software cuando compilaba o se debugeaba el código.

Todas las sugerencias y fragmentos de código fueron revisados, adaptados y validados experimentalmente por los integrantes del equipo sobre el hardware real.

---
## Capítulo 7: Bibliografía y referencias

[1] S. Naimi, S. Naimi y M. A. Mazidi, *The STM32F103 Arm Microcontroller and Embedded Systems: Using Assembly and C*. MicroDigitalEd Books, 2020.

[2] D. Ibrahim, *Nucleo Boards Programming with the STM32CubeIDE: Hands-on in more than 50 projects*. Elektor International Media B.V., 2020.

[3] C. Noviello, *Mastering STM32: A step-by-step guide to the most complete ARM Cortex-M platform, using a free and powerful development environment based on Eclipse and GCC*. Leanpub, 2016.

[4] M. Barr, *Embedded C Coding Standard (BARR-C:2018)*. Createspace Independent Publishing Platform, 2018.

[5] P. A. Laplante y S. J. Ovaska, *Real-Time Systems Design and Analysis: Tools for the Practitioner*, 4.ª ed. Wiley-IEEE Press, 2011.
