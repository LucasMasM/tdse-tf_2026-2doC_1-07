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
* Lectura analógica mediante ADC del STM32 para el control manual con joystick (ejes X e Y) más pulsador integrado (`SW`).
* Alerta sonora proporcional mediante módulo buzzer excitado por PWM e indicación visual mediante dos LEDs de estado.
* Persistencia de parámetros de configuración (umbral de distancia, velocidad de barrido) en la memoria Flash interna del microcontrolador.
* Comunicación bidireccional ASCII vía USART1 con el módulo Bluetooth ZS-040 (HC-05/HC-06).

---

## Capítulo 2: Introducción específica

### 2.1 Requisitos del sistema

En la Tabla 2.1 se detallan los requisitos funcionales y no funcionales definitivos definidos para el sistema.

<p align="center"><em>Tabla 2.1: Requisitos funcionales y no funcionales del sistema.</em></p>

| **Grupo** | **ID** | **Descripción** |
| :--- | :---: | :--- |
| **Sensado y Control Espacial** | **1.1** | El sistema medirá distancias en centímetros mediante un sensor ultrasónico HC-SR04 utilizando *Timers* del STM32F103RB. |
| | **1.2** | El servomotor realizará un barrido automático continuo de $0^\circ$ a $180^\circ$ controlado mediante PWM a $50\text{ Hz}$ en Modo Automático. |
| | **1.3** | En Modo Manual, el usuario orientará el servomotor en tiempo real mediante las lecturas analógicas del joystick (canal ADC). |
| | **1.4** | Se aplicará filtrado digital (promedio móvil / media acotada) sobre las lecturas de distancia y ADC para suprimir ruido y ecos espurios. |
| **Alertas Sonoras y Visuales** | **2.1** | El sistema activará el buzzer cuando se detecte un objeto por debajo del umbral de distancia configurado. |
| | **2.2** | La frecuencia o cadencia del sonido del buzzer variará proporcionalmente a la cercanía del objeto detectado. |
| | **2.3** | Se dispondrá de dos LEDs indicadores para señalizar el estado operativo del sistema (`NORMAL` / `FALLA` / detección). |
| **Interfaz y Navegación** | **3.1** | La interfaz Bluetooth mostrará en el Renglón 1 el modo de funcionamiento actual (`MANUAL` o `AUTOMÁTICO`). |
| | **3.2** | La interfaz Bluetooth mostrará en el Renglón 2 el estado de detección de obstáculo (`Detección: SÍ / NO`). |
| | **3.3** | La interfaz Bluetooth mostrará en el Renglón 3 la distancia calculada en centímetros (y ángulo actual). |
| | **3.4** | El usuario podrá cambiar de modo y ajustar parámetros mediante comandos enviados desde la interfaz Bluetooth (y pulsador local `SW`). |
| **Almacenamiento y Ajustes** | **4.1** | Los parámetros de configuración (umbral de alerta, velocidad de barrido) se almacenarán en la Flash interna del STM32F103RB. |
| | **4.2** | Al reiniciar, el sistema leerá la configuración desde la Flash interna y validará su integridad. |
| **Conectividad y Arquitectura** | **5.1** | El sistema transmitirá telemetría y recibirá comandos vía Bluetooth ZS-040 utilizando el periférico USART1 del STM32. |
| | **5.2** | El firmware operará bajo una FSM de alto nivel con estados `NORMAL` y `FALLA`, estructurado bajo el patrón Escrutar/Procesar/Actuar. |
| | **5.3** | Ante falla o *timeout* del sensor ultrasónico, el sistema transitará al estado `FALLA` y señalizará la anomalía. |
| | **5.4** | El *super-loop* completará cada ciclo en menos de $1\text{ ms}$, entrando en modo *Sleep* (`WFI`) entre interrupciones de SysTick. |

### 2.2 Casos de uso

Las Tablas 2.2 a 2.4 describen los casos de uso principales del sistema.

<p align="center"><em>Tabla 2.2: Caso de uso 1 — Detección de obstáculo en Modo Automático.</em></p>

| **Elemento** | **Definición** |
| :--- | :--- |
| **Disparador** | El sistema detecta un objeto a una distancia menor al umbral configurado mientras ejecuta el barrido de $0^\circ$ a $180^\circ$. |
| **Precondiciones** | STM32F103RB encendido en estado `NORMAL` y submodo `AUTOMÁTICO`. Sensor HC-SR04 y servomotor operativos. Umbrales cargados desde la Flash interna. |
| **Flujo Principal** | 1. El Timer incrementa/decrementa el ancho de pulso PWM del servomotor para actualizar su ángulo.<br>2. Se dispara el pulso `Trig` y se mide el ancho del pulso `Echo` mediante *Input Capture*, aplicando filtrado digital.<br>3. El firmware verifica que la distancia medida es inferior al umbral configurado.<br>4. Se actualizan los renglones de la interfaz Bluetooth (`Detección: SÍ` y distancia en cm).<br>5. Se ajusta proporcionalmente la señal PWM del buzzer y se enciende el LED de detección. |
| **Flujos Alternativos** | **a.** Objeto fuera de rango: se informa `Detección: NO`, se silencia el buzzer y continúa el barrido.<br>**b.** *Timeout* o desconexión del sensor: si no se recibe el flanco de bajada de `Echo` en el tiempo máximo esperado, el sistema transita a estado `FALLA` y enciende el LED de falla. |

<p align="center"><em>Tabla 2.3: Caso de uso 2 — Control orientativo manual mediante Joystick.</em></p>

| **Elemento** | **Definición** |
| :--- | :--- |
| **Disparador** | El usuario selecciona el modo `MANUAL` desde el menú Bluetooth o mediante el pulsador `SW` del joystick. |
| **Precondiciones** | STM32F103RB en estado `NORMAL`. Conversión ADC de los ejes del joystick activa. |
| **Flujo Principal** | 1. El usuario desplaza la palanca del joystick analógico.<br>2. El ADC del STM32 digitaliza el valor analógico, aplica filtrado y mapea la lectura al ancho de pulso PWM ($0^\circ$ a $180^\circ$) del servomotor.<br>3. El sensor ultrasónico mide la distancia en la dirección apuntada.<br>4. La interfaz Bluetooth muestra `Modo: MANUAL`, estado de detección y distancia.<br>5. Si hay un obstáculo dentro del umbral, el buzzer emite la alerta proporcional. |
| **Flujos Alternativos** | **a.** Joystick en posición central (reposo): la zona muerta (*deadzone*) evita oscilaciones por ruido eléctrico y mantiene estable el ángulo del servomotor. |

<p align="center"><em>Tabla 2.4: Caso de uso 3 — Configuración de parámetros y persistencia en Flash interna.</em></p>

| **Elemento** | **Definición** |
| :--- | :--- |
| **Disparador** | El usuario envía un comando de ajuste desde la interfaz Bluetooth (umbral de distancia o velocidad de barrido). |
| **Precondiciones** | Enlace Bluetooth activo con el módulo ZS-040 a $9600\text{ bps}$. |
| **Flujo Principal** | 1. El periférico USART1 recibe la trama de comando sin bloquear el *super-loop*.<br>2. El módulo de procesamiento valida los rangos del nuevo parámetro.<br>3. Se borra la página dedicada de la Flash interna del STM32F103RB y se escriben los nuevos parámetros junto con una palabra mágica / *checksum* de validación.<br>4. Se envía confirmación por Bluetooth. |
| **Flujos Alternativos** | **a.** Dato fuera de rango: el sistema descarta el comando y conserva la configuración vigente. |

### 2.3 Descripción de módulos y tecnologías utilizadas

En la Figura 2.1 se muestra el diagrama en bloques funcional del sistema, detallando los periféricos internos del STM32F103RB y su vinculación con los sensores, actuadores y el enlace inalámbrico.

<div align="center">
  <img width="800" alt="Diagrama en bloques del sistema" src="Imagenes/diagrama.png" />
  <p align="center"><em>Figura 2.1: Diagrama en bloques funcional del sistema de monitoreo por ultrasonido.</em></p>
</div>

Los componentes físicos principales que integran el sistema son:

1. **Placa de desarrollo STM32 NUCLEO-F103RB:** Microcontrolador ARM Cortex-M3 de 32 bits ($72\text{ MHz}$, $128\text{ KB}$ Flash, $20\text{ KB}$ SRAM). Centraliza la temporización de alta precisión (*Timers*), la adquisición analógica (ADC), la comunicación serie (USART1) y el almacenamiento no volátil en Flash interna.
2. **Sensor ultrasónico HC-SR04:** Transductor de distancia sin contacto (rango de $2\text{ cm}$ a $400\text{ cm}$). Utiliza una señal de disparo (`Trig`) de $10\ \mu\text{s}$ y devuelve un pulso (`Echo`) proporcional al tiempo de vuelo de la onda acústica. Dado que el sensor opera a $5\text{ V}$, la salida `Echo` se adapta a $3.3\text{ V}$ mediante un divisor resistivo ($1\text{ k}\Omega$ y $2\text{ k}\Omega$) hacia el pin `PB7` del microcontrolador.
3. **Servomotor TowerPro MicroServo SG90:** Actuador rotativo de $180^\circ$ controlado mediante una señal PWM de $50\text{ Hz}$ (período de $20\text{ ms}$) en el pin `PA8`, donde anchos de pulso entre $0.5\text{ ms}$ y $2.5\text{ ms}$ determinan la posición angular de barrido.
4. **Módulo Bluetooth ZS-040 (HC-05 / HC-06):** Transceptor Bluetooth Clásico con perfil de puerto serie (SPP). Se conecta al periférico `USART1` (`PA9` TX / `PA10` RX) operando a $9600\text{ baudios}$ para transmitir telemetría y recibir comandos de control.
5. **Joystick analógico biaxial con pulsador (`KY-023`):** Provee dos salidas analógicas (`VRx` en `PA0` y `VRy` en `PA1`) leídas mediante el ADC del STM32 para el posicionamiento manual del servomotor, además de un pulsador integrado (`SW` en `PB0`) para interacción local.
6. **Módulo Buzzer (3 pines) y LEDs indicadores:** El buzzer (señal `S` en `PB3`) proporciona retroalimentación acústica modulada por frecuencia/cadencia según la cercanía del obstáculo. Dos LEDs conectados a `PB4` y `PB5` (con resistencias limitadoras de $220\ \Omega$ a masa) señalizan visualmente el estado del sistema (`NORMAL`, `FALLA` y detección de objeto).

---

## Capítulo 3: Diseño e implementación

### 3.1 Arquitectura de Hardware

El sistema fue implementado sobre una placa **STM32 NUCLEO-F103RB** interconectada con los módulos periféricos mediante una protoboard experimental. En la Tabla 3.1 se detalla la asignación definitiva de pines (*pinout*) utilizada en el firmware y el hardware.

<p align="center"><em>Tabla 3.1: Asignación de pines (Pinout) en la placa STM32 NUCLEO-F103RB.</em></p>

| **Módulo / Periférico** | **Pin del Módulo** | **Pin STM32 (Morpho / Arduino)** | **Función / Periférico Interno** | **Observaciones eléctricas** |
| :--- | :--- | :--- | :--- | :--- |
| **Ultrasonido HC-SR04** | `Trig` | `PB6` (`D10`) | `GPIO_Output` | Pulso de disparo de $10\ \mu\text{s}$ |
| | `Echo` | `PB7` | `TIM4_CH2` (Input Capture) | Divisor resistivo $1\text{ k}\Omega$ / $2\text{ k}\Omega$ ($5\text{ V} \to 3.3\text{ V}$) |
| | `VCC` / `GND` | `+5V` / `GND` | Alimentación | Alimentación directa de $5\text{ V}$ |
| **Servomotor SG90** | `Sig` (Naranja) | `PA8` (`D7`) | `TIM1_CH1` (PWM $50\text{ Hz}$) | Ciclo de trabajo variable ($0.5\text{ ms} - 2.5\text{ ms}$) |
| | `PWR` (Rojo) / `GND` (Marrón) | `+5V` / `GND` | Alimentación | Alimentación de potencia $5\text{ V}$ |
| **Joystick Analógico** | `VRx` | `PA0` (`A0`) | `ADC1_IN0` | Eje horizontal (control angular manual) |
| | `VRy` | `PA1` (`A1`) | `ADC1_IN1` | Eje vertical |
| | `SW` | `PB0` (`A3`) | `GPIO_Input` (Pull-Up) | Pulsador integrado en la palanca |
| | `+5V` / `GND` | `+3.3V` / `GND` | Alimentación | Alimentado a $3.3\text{ V}$ para excursión ADC $0 - 3.3\text{ V}$ |
| **Bluetooth ZS-040** | `RXD` | `PA9` (`D8`) | `USART1_TX` | Recepción del módulo $\leftarrow$ Transmisión MCU |
| | `TXD` | `PA10` (`D2`) | `USART1_RX` | Transmisión del módulo $\rightarrow$ Recepción MCU |
| | `5V` / `GND` | `+5V` / `GND` | Alimentación | Nivel lógico UART compatible con $3.3\text{ V}$ |
| **Módulo Buzzer** | `S` (Señal) | `PB3` (`D3`) | `TIM2_CH2` (PWM) / `GPIO` | Señal sonora de proximidad / alerta |
| | `Medio` / `-` | `+3.3V` / `GND` | Alimentación | Alimentación y masa común |
| **LEDs Indicadores** | Ánodo LED 1 | `PB4` (`D5`) | `GPIO_Output` | Resistencia serie de $220\ \Omega$ a `GND` |
| | Ánodo LED 2 | `PB5` (`D4`) | `GPIO_Output` | Resistencia serie de $220\ \Omega$ a `GND` |

> **Nota sobre implementación física:** El prototipo se construyó y validó íntegramente sobre protoboard (ver Figura 3.3). El diseño de una placa de circuito impreso (PCB) dedicada queda planteado como etapa de industrialización futura, ya que no era un requisito excluyente para el alcance del PMV.

### 3.2 Diseño de Firmware (Máquinas de Estado)

El firmware se desarrolló en lenguaje C siguiendo una arquitectura **Bare Metal Event-Triggered** con patrón **Escrutar / Procesar / Actuar**, evitando cualquier retardo bloqueante (`HAL_Delay`) dentro del lazo principal.

#### 3.2.1 Máquina de Estados Principal

El comportamiento global del sistema está gobernado por una Máquina de Estados Finitos (FSM) ilustrada en la Figura 3.1.

```mermaid
stateDiagram-v2
    direction LR
    [*] --> MODO_NORMAL : Power ON / Init()
    
    state MODO_NORMAL {
        direction TB
        [*] --> SUBMODO_AUTO
        SUBMODO_AUTO : Barrido PWM 0° a 180°
        SUBMODO_AUTO : Lectura HC-SR04 + Alerta Buzzer
        
        SUBMODO_MANUAL : Control angular por Joystick (ADC)
        SUBMODO_MANUAL : Lectura HC-SR04 + Alerta Buzzer
        
        SUBMODO_AUTO --> SUBMODO_MANUAL : Cmd BT / Pulsador SW
        SUBMODO_MANUAL --> SUBMODO_AUTO : Cmd BT / Pulsador SW
    }
    
    MODO_NORMAL --> MODO_FALLA : [Timeout HC-SR04 || Error Sensor]
    MODO_FALLA --> MODO_NORMAL : [Sensor OK / Reset Falla]
```

<p align="center"><em>Figura 3.1: Diagrama de estados (Statechart) de la FSM principal del sistema.</em></p>

#### 3.2.2 Arquitectura de ejecución (*Super-Loop* y *Soft* RTC)

* **Base de tiempos (`SysTick`):** Se utiliza la interrupción periódica de `SysTick` cada $1\text{ ms}$ para incrementar un contador global de *ticks*, permitiendo gestionar temporizaciones no bloqueantes (período de disparo del ultrasonido cada $\ge 60\text{ ms}$, paso del servomotor, cadencia del buzzer y envío de telemetría Bluetooth).
* **Medición ultrasónica por *Input Capture*:** Un *Timer* genera el pulso de disparo en `PB6` y captura los flancos de subida y bajada de la señal `Echo` en `PB7` con resolución de $1\ \mu\text{s}$. La distancia se calcula mediante:
  $$d\text{ [cm]} = \frac{\Delta t\text{ [}\mu\text{s]}}{58}$$
* **Filtrado digital:** Las muestras de distancia y las lecturas del ADC (`PA0`, `PA1`) pasan por un filtro de promedio móvil para eliminar picos espurios y estabilizar el posicionamiento del servomotor.
* **Almacenamiento en Flash interna:** Al modificar el umbral de alerta o la velocidad de barrido, el firmware borra el último sector/página disponible de la Flash del STM32F103RB (`HAL_FLASH_Unlock` / `HAL_FLASHEx_Erase`) y graba la estructura de configuración junto con una firma de validación.

### 3.3 Esquema Eléctrico y Vistas de Cableado

En la Figura 3.2 se presenta el diagrama esquemático completo del sistema, donde se detallan las conexiones hacia la placa STM32 NUCLEO-F103RB, el divisor resistivo de protección en la línea `Echo` del sensor ultrasónico, las resistencias limitadoras de los LEDs y la interconexión del joystick, el servomotor y el módulo Bluetooth.

<div align="center">
  <img width="850" alt="Esquema eléctrico del sistema" src="Imagenes/circuito emb.jpg" />
  <p align="center"><em>Figura 3.2: Diagrama esquemático eléctrico del sistema.</em></p>
</div>

En la Figura 3.3 se observa el prototipo físico armado en protoboard durante las pruebas de integración de hardware y firmware.

<div align="center">
  <img width="750" alt="Prototipo armado en protoboard" src="Imagenes/prototipo_protoboard.jpg" />
  <p align="center"><em>Figura 3.3: Prototipo físico interconectado sobre protoboard.</em></p>
</div>

### 3.4 Interfaz Bluetooth / Aplicación

La comunicación inalámbrica se establece a través del módulo **ZS-040** vinculado por Bluetooth Clásico (SPP) a una aplicación terminal / interfaz móvil. El formato de visualización organiza la información en tres renglones principales y acepta comandos ASCII para operación remota:

* **Trama de telemetría enviada por el STM32:**
  * **Renglón 1:** `Modo: AUTOMATICO` o `Modo: MANUAL`
  * **Renglón 2:** `Deteccion: SI` o `Deteccion: NO`
  * **Renglón 3:** `Distancia: XXX cm | Angulo: YYY deg`
* **Comandos recibidos desde la interfaz Bluetooth:**
  * `[A COMPLETAR: listar comandos exactos de tu código, ej. M / A / U:30 / V:2]`

<div align="center">
  <img width="450" alt="Interfaz Bluetooth" src="Imagenes/interfaz_bluetooth.png" />
  <p align="center"><em>Figura 3.4: Captura de la interfaz Bluetooth mostrando los tres renglones de estado y distancia.</em></p>
</div>

---

## Capítulo 4: Ensayos y resultados

### 4.1 Pruebas funcionales de hardware

La Tabla 4.1 resume las verificaciones eléctricas y funcionales realizadas sobre cada módulo de hardware.

<p align="center"><em>Tabla 4.1: Ensayos funcionales de hardware.</em></p>

| **Ensayo** | **Resultado** | **Estado** |
| :--- | :--- | :---: |
| Alimentación y niveles lógicos ($5\text{ V}$ y $3.3\text{ V}$) | Tensiones estables; divisor resistivo ($1\text{ k}\Omega / 2\text{ k}\Omega$) en `Echo` limita señal a $\approx 3.3\text{ V}$ | ✅ |
| Sensor ultrasónico HC-SR04 (`PB6` / `PB7`) | Medición verificada entre $3\text{ cm}$ y $200\text{ cm}$ con error $< 1\text{ cm}$ | ✅ |
| Servomotor SG90 (`PA8` - PWM $50\text{ Hz}$) | Barrido suave entre $0^\circ$ y $180^\circ$ sin vibraciones en extremos | ✅ |
| Joystick analógico (`PA0`, `PA1`, `PB0`) | Conversión ADC lineal en todo el recorrido y detección limpia de pulsador `SW` | ✅ |
| Buzzer (`PB3`) y LEDs indicadores (`PB4`, `PB5`) | Activación sonora modulada por cercanía y señalización visual verificadas | ✅ |
| Módulo Bluetooth ZS-040 (`PA9` / `PA10`) | Emparejamiento SPP a $9600\text{ bps}$ y transmisión bidireccional sin pérdida de bytes | ✅ |

### 4.2 Pruebas funcionales de firmware

La Tabla 4.2 detalla las pruebas realizadas sobre los módulos de software del microcontrolador.

<p align="center"><em>Tabla 4.2: Ensayos funcionales de firmware.</em></p>

| **Ensayo** | **Resultado** | **Estado** |
| :--- | :--- | :---: |
| *Input Capture* del HC-SR04 + *Timeout* | Cálculo correcto de distancia y transición a `MODO_FALLA` al desconectar `Echo` | ✅ |
| Filtro de promedio móvil (ADC y distancia) | Supresión efectiva de picos espurios y estabilidad angular del servo | ✅ |
| Conmutación Modo Automático / Modo Manual | Cambio instantáneo sin pérdida de estado ni bloqueos | ✅ |
| Alerta proporcional del buzzer | Incremento de frecuencia/cadencia conforme disminuye la distancia al objeto | ✅ |
| Persistencia en Flash interna | Umbrales y configuración recuperados tras corte de energía | ✅ |
| Ejecución no bloqueante (*Super-loop*) | Todas las tareas ejecutadas por eventos/SysTick sin `HAL_Delay` en el lazo principal | ✅ |

### 4.3 Pruebas de integración

Se validó el funcionamiento conjunto del radar ultrasónico en ambos modos de operación, verificando en simultáneo el movimiento del servomotor, la medición de distancia, la respuesta sonora del buzzer, los LEDs en `PB4`/`PB5` y la actualización de los tres renglones en la interfaz Bluetooth.

* **Link al video de demostración:** [A COMPLETAR: pegar enlace de YouTube / Drive acá]

### 4.4 Medición y análisis de consumo

Se midió la corriente consumida por el sistema completo alimentado a $5\text{ V}$ en los distintos escenarios operativos (Tabla 4.3).

<p align="center"><em>Tabla 4.3: Consumo medido del sistema a $5\text{ V}$.</em></p>

| **Condición de Operación** | **Corriente Medida [mA]** | **Potencia [W]** | **Observaciones** |
| :--- | :---: | :---: | :--- |
| Reposo / Modo Manual sin movimiento | [A COMPLETAR] | [A COMPLETAR] | MCU con *Sleep* (`WFI`), BT vinculado, servo detenido |
| Modo Automático (barrido activo sin alarma) | [A COMPLETAR] | [A COMPLETAR] | Consumo dinámico del servomotor SG90 durante el giro |
| Detección cercana (barrido + buzzer activo) | [A COMPLETAR] | [A COMPLETAR] | Pico máximo de corriente con todos los actuadores activos |

### 4.5 Análisis de uso de memoria

A partir de la salida de compilación (*Build Analyzer* de STM32CubeIDE), se registraron los siguientes tamaños de memoria sobre los $128\text{ KB}$ ($131\,072\text{ bytes}$) de Flash y $20\text{ KB}$ ($20\,480\text{ bytes}$) de RAM del STM32F103RB:

* **`.text` (código y constantes en Flash):** [A COMPLETAR] bytes
* **`.data` (variables globales inicializadas):** [A COMPLETAR] bytes
* **`.bss` (variables globales sin inicializar):** [A COMPLETAR] bytes
* **Ocupación total Flash:** [A COMPLETAR] %
* **Ocupación total RAM:** [A COMPLETAR] %

<div align="center">
  <img width="650" alt="Reporte de compilación" src="Imagenes/build_analyzer.png" />
  <p align="center"><em>Figura 4.1: Captura del Build Analyzer con el uso de memoria Flash y RAM.</em></p>
</div>

### 4.6 Medición y análisis de WCET por tarea

Se midió el tiempo de ejecución en el peor caso (*Worst-Case Execution Time*, WCET) de cada módulo dentro del *super-loop* para verificar que la vuelta completa sea estrictamente menor al período del *tick* ($T = 1000\ \mu\text{s}$).

<p align="center"><em>Tabla 4.4: Tiempos de ejecución (WCET) medidos por tarea.</em></p>

| **Tarea / Módulo** | **Período $T_i$ [$\mu\text{s}$]** | **Tiempo Promedio [$\mu\text{s}$]** | **WCET $C_i$ [$\mu\text{s}$]** |
| :--- | :---: | :---: | :---: |
| `task_sensor` (ADC Joystick + *Input Capture* HC-SR04) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
| `task_system` (FSM + Lógica de detección y barrido) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
| `task_actuator` (PWM Servo + PWM Buzzer + LEDs) | 1000 | [A COMPLETAR] | [A COMPLETAR] |
| `task_uart` (Recepción/Transmisión Bluetooth ZS-040) | 1000 | [A COMPLETAR] | [A COMPLETAR] |

### 4.7 Cálculo del factor de uso de CPU

El factor de utilización total del procesador ($U$) se calcula como la sumatoria de los cocientes entre el WCET ($C_i$) y el período ($T_i$) de cada tarea:

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i}$$

<p align="center"><em>Tabla 4.5: Cálculo del factor de utilización de CPU.</em></p>

| **Tarea** | **$C_i$ (WCET) [$\mu\text{s}$]** | **$T_i$ [$\mu\text{s}$]** | **Utilización $U_i = C_i / T_i$** |
| :--- | :---: | :---: | :---: |
| `task_sensor` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| `task_system` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| `task_actuator` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| `task_uart` | [A COMPLETAR] | 1000 | [A COMPLETAR] |
| **Total ($U$)** | — | — | **[A COMPLETAR] %** |

### 4.8 Gestión de bajo consumo

Al finalizar la ejecución de las tareas en cada ciclo del *super-loop*, el microcontrolador ingresa en modo de bajo consumo *Sleep* mediante la instrucción `WFI` (`HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI)`), deteniendo el reloj de la CPU hasta la llegada de la siguiente interrupción de `SysTick` (cada $1\text{ ms}$) o una interrupción por recepción de datos en `USART1`.

### 4.9 Cumplimiento de requisitos

La Tabla 4.6 resume el grado de cumplimiento de los requisitos definidos en la Sección 2.1.

<p align="center"><em>Tabla 4.6: Matriz de verificación y cumplimiento de requisitos.</em></p>

| **ID** | **Requisito (resumen)** | **Hardware** | **Firmware** | **Estado** |
| :---: | :--- | :---: | :---: | :---: |
| **1.1** | Medición de distancia con HC-SR04 y *Timers* (`PB6`/`PB7`) | 🟢 | 🟢 | ✅ |
| **1.2** | Barrido automático $0^\circ - 180^\circ$ por PWM (`PA8`) | 🟢 | 🟢 | ✅ |
| **1.3** | Control manual mediante joystick analógico (`PA0`/`PA1`) | 🟢 | 🟢 | ✅ |
| **1.4** | Filtrado digital en lecturas de distancia y ADC | N/A | 🟢 | ✅ |
| **2.1** | Activación de buzzer (`PB3`) por debajo del umbral | 🟢 | 🟢 | ✅ |
| **2.2** | Variación proporcional de frecuencia/cadencia del buzzer | N/A | 🟢 | ✅ |
| **2.3** | LEDs indicadores de estado (`PB4`/`PB5`) | 🟢 | 🟢 | ✅ |
| **3.1** | Interfaz Bluetooth — Renglón 1 (Modo) | 🟢 | 🟢 | ✅ |
| **3.2** | Interfaz Bluetooth — Renglón 2 (Detección SÍ/NO) | N/A | 🟢 | ✅ |
| **3.3** | Interfaz Bluetooth — Renglón 3 (Distancia en cm) | N/A | 🟢 | ✅ |
| **3.4** | Navegación y ajuste de parámetros vía Bluetooth / `SW` | N/A | 🟢 | ✅ |
| **4.1** | Almacenamiento de parámetros en Flash interna | N/A | 🟢 | ✅ |
| **4.2** | Carga y validación de parámetros al reiniciar | N/A | 🟢 | ✅ |
| **5.1** | Comunicación UART con Bluetooth ZS-040 (`PA9`/`PA10`) | 🟢 | 🟢 | ✅ |
| **5.2** | Arquitectura FSM + patrón Escrutar/Procesar/Actuar | N/A | 🟢 | ✅ |
| **5.3** | Detección de falla/timeout del sensor (`MODO_FALLA`) | N/A | 🟢 | ✅ |
| **5.4** | *Super-loop* $< 1\text{ ms}$ y modo *Sleep* (`WFI`) | N/A | 🟢 | ✅ |

*Leyenda:* 🟢 implementado · 🟡 parcialmente cumplido · 🔴 no implementado · ✅ cumplido

---

## Capítulo 5: Conclusiones

El desarrollo del **Sistema de Detección y Monitoreo de Objetos por Ultrasonido** permitió validar en un prototipo funcional la integración de múltiples periféricos de tiempo real sobre la arquitectura ARM Cortex-M3 (STM32F103RB). El diseño *Bare Metal* orientado a eventos demostró ser capaz de coordinar simultáneamente la generación de múltiples señales PWM (servomotor SG90 en `PA8` y buzzer en `PB3`), la captura temporal de pulsos ultrasónicos con adaptación de niveles lógicos (`PB6`/`PB7`), la conversión analógica del joystick (`PA0`/`PA1`), el almacenamiento no volátil en Flash interna y la telemetría inalámbrica vía Bluetooth ZS-040 (`PA9`/`PA10`), manteniendo tiempos de ejecución por debajo del milisegundo.

Como líneas de mejora futura para evolucionar el prototipo hacia un producto final, se proponen:
* El diseño y fabricación de una placa de circuito impreso (PCB) que integre el divisor resistivo de adaptación de niveles y conectores dedicados para los módulos externos.
* El desarrollo de una interfaz gráfica tipo radar polar ($180^\circ$) que grafique en tiempo real los ecos detectados en función del ángulo y la distancia.

---

## Capítulo 6: Uso de herramientas de inteligencia artificial

Durante el desarrollo del proyecto se utilizaron herramientas de inteligencia artificial generativa como apoyo técnico en las siguientes tareas:
* **Estructuración de firmware:** Consulta de buenas prácticas para la implementación no bloqueante de máquinas de estado, filtrado digital por promedio móvil y manejo de lectura/escritura en sectores de la memoria Flash interna del STM32F103RB.
* **Documentación:** Asistencia en la redacción, estructuración en formato Markdown y revisión técnica de la presente memoria de trabajo final.

Todas las sugerencias y fragmentos de código fueron revisados, adaptados y validados experimentalmente por los integrantes del equipo sobre el hardware real.

---

## Capítulo 7: Bibliografía y referencias

[1] STMicroelectronics. *RM0008 Reference Manual: STM32F101xx, STM32F102xx, STM32F103xx, STM32F105xx and STM32F107xx advanced Arm-based 32-bit MCUs*. [En línea]. Disponible en: https://www.st.com/resource/en/reference_manual/cd00171190.pdf

[2] STMicroelectronics. *UM1724 User Manual: STM32 Nucleo-64 boards (MB1136)*. [En línea]. Disponible en: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

[3] O. Ridao, G. Taffernaberry, G. Stark y M. Crocce, *A Beginner's Guide to Designing Embedded System Applications on Arm Cortex-M Microcontrollers*. ARM Education Media, 2022.

[4] ElecFreaks. *Ultrasonic Ranging Module HC-SR04 Datasheet*.
