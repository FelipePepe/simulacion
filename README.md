# Tres Pueblos - Simulación de Sistemas Complejos

Simulación interactiva 2D de sistemas complejos con tres pueblos (A, B, C) y relaciones dinámicas que pueden volverse **irreversibles**. El sistema evoluciona por turnos con eventos aleatorios y mecánicas de embargo, escaramuzas y guerra.

## Características

- **3 pueblos autónomos** con gestión de recursos (agua, comida, energía)
- **Relaciones dinámicas** que evolucionan según confianza, tensión y comercio
- **Mecánica de irreversibilidad**: Las relaciones pueden entrar en estados difíciles de revertir
- **Eventos aleatorios**: Sequías, crisis energéticas, rumores, ayuda externa
- **Renderizado 2D con OpenGL ES 2.0**: Optimizado para Raspberry Pi
- **Sistema de turnos**: Control paso a paso de la simulación

## Plataforma Objetivo

- **Hardware**: Raspberry Pi (uConsole, Linux ARM)
- **Lenguaje**: C (estándar C99)
- **Gráficos**: SDL2 + OpenGL ES 2.0 (shaders)

## Dependencias

### Raspberry Pi / Linux ARM

```bash
sudo apt-get update
sudo apt-get install libsdl2-dev libgles2-mesa-dev build-essential
```

### Otras distribuciones Linux

```bash
# Debian/Ubuntu
sudo apt-get install libsdl2-dev libgles2-mesa-dev

# Fedora
sudo dnf install SDL2-devel mesa-libGLES-devel

# Arch Linux
sudo pacman -S sdl2 mesa
```

## Compilación

```bash
make
```

Esto generará el ejecutable `tres_pueblos`.

Para limpiar los archivos compilados:

```bash
make clean
```

## Ejecución

```bash
./tres_pueblos
```

La ventana se abrirá con la simulación en pausa (turno 0). Presiona `N` para avanzar turnos.

## Controles

### Navegación
- **N**: Avanzar al siguiente turno
- **1/2/3**: Seleccionar pueblo A, B o C (activo para acciones)
- **TAB**: Ciclar entre relaciones (AB → BC → CA)
- **R**: Reiniciar el mundo (reset completo)
- **ESC** o **Q**: Salir del programa

### Acciones Diplomáticas

#### H - Ayuda Humanitaria
Enviar recursos desde el pueblo seleccionado a otro pueblo:
1. Presiona **H** (entras en modo ayuda)
2. Presiona **W** (agua), **F** (comida) o **E** (energía) para elegir recurso
3. Presiona **1/2/3** para elegir pueblo destino
4. Se transfieren 10 unidades del recurso seleccionado

**Efecto**: Mejora la confianza y reduce tensión con el pueblo ayudado.

#### P - Pacto Diplomático
Crear un acuerdo de paz (requiere confianza > 40):
- Presiona **P** con un pueblo seleccionado
- **Costo**: -3 energía para ambos pueblos involucrados
- **Efecto**: -10 tensión, +5 confianza con vecinos

#### C - Cerrar Fronteras
Medida proteccionista (aumenta estabilidad pero daña relaciones):
- Presiona **C** con un pueblo seleccionado
- **Efecto**: +4 estabilidad al pueblo activo
- **Costo**: -8 confianza y +6 tensión con todos los vecinos

## Mecánicas del Juego

### Recursos
Cada pueblo gestiona tres recursos que se consumen y producen cada turno:

- **Agua**: Consumo base -2.0, producción base +1.5
- **Comida**: Consumo base -2.0, producción base +1.5
- **Energía**: Consumo base -2.0, producción base +1.0

**Umbral crítico**: Cuando un recurso cae por debajo de 20, el pueblo entra en crisis.

### Atributos de los Pueblos

- **Estabilidad** (0-100): Afecta la probabilidad de conflictos internos
- **Prosperidad** (0-100): Bonifica la producción de recursos
- **Agresividad** (0-100): Aumenta con escasez, facilita escaladas a guerra

### Estados de Relaciones

Las relaciones entre pueblos pueden estar en 5 estados:

1. **NEUTRAL** (gris): Estado inicial equilibrado
2. **ALIANZA** (azul): Alta confianza, comercio activo
3. **EMBARGO** (naranja): Confianza colapsada, sin comercio
4. **ESCARAMUZA** (rojo): Tensión crítica, conflicto armado menor
5. **GUERRA** (rojo intenso): Conflicto total, producción colapsada

### Comercio Automático

El comercio se activa automáticamente cuando:
- Confianza > 55
- Tensión < 50
- Estado no es EMBARGO ni GUERRA

El comercio transfiere 2 unidades del recurso más abundante al más escaso del socio.

## Irreversibilidad (Mecánica Central)

**Esta es la mecánica clave del juego**: Las relaciones pueden entrar en espirales negativas difíciles de revertir.

### EMBARGO (Lock-in)

```
Condición de entrada: confianza < 20
```

Una vez en EMBARGO, el estado queda **bloqueado** (`embargo_locked = 1`).

**Para salir del embargo** se requieren **10 turnos consecutivos estables** donde:
- Tensión < 35
- Ningún pueblo tiene recursos críticos (< 20)

**Dificultad**: Es muy difícil mantener 10 turnos estables una vez que la confianza colapsó.

### ESCARAMUZA (Escalada Automática)

```
Condición: tensión > 80 durante 2 turnos consecutivos → ESCARAMUZA
```

**Efectos**:
- Comercio interrumpido completamente
- Producción reducida
- Tensión continúa aumentando

### GUERRA (Punto de No Retorno)

```
Condiciones:
  - ESCARAMUZA durante 3+ turnos, O
  - Agresividad > 85 Y recursos críticos
```

**Efectos devastadores**:
- Confianza → 0
- Tensión → 100
- Producción -70%
- Estabilidad decae cada turno
- Prácticamente imposible recuperarse sin intervención externa masiva

### Estrategia

El jugador debe **intervenir temprano** con:
- Ayuda humanitaria (H) para evitar caídas de confianza
- Pactos (P) cuando la tensión empieza a subir
- Evitar cerrar fronteras (C) excepto en emergencias

**Una vez en GUERRA**, la única opción realista es reiniciar (R).

## Eventos Aleatorios

Cada turno hay **8% de probabilidad** de un evento aleatorio:

- **Sequía**: -10 agua en un pueblo aleatorio
- **Crisis Energética**: -10 energía en un pueblo aleatorio
- **Rumor/Fake News**: -8 confianza, +8 tensión en una relación
- **Ayuda Externa** (raro): +8 estabilidad, +5 comida

Estos eventos pueden actuar como catalizadores que llevan relaciones estables al colapso.

## Interfaz Visual

### Nodos (Pueblos)
- **Color verde**: Estabilidad alta (> 60)
- **Color amarillo**: Estabilidad media (30-60)
- **Color rojo**: Estabilidad baja (< 30)

### Líneas (Relaciones)
- **Grosor**: Proporcional al coeficiente de comercio
- **Color según estado**:
  - Gris: NEUTRAL
  - Azul: ALIANZA
  - Naranja: EMBARGO
  - Rojo: ESCARAMUZA
  - Rojo intenso: GUERRA

### HUD
- Barras de recursos (agua, comida, energía) para cada pueblo
- Barra de estabilidad
- Log circular con últimos 10 eventos

## Arquitectura del Código

```
src/
├── main.c              # Entry point, main loop
├── world.h/.c          # World state container
├── town.h/.c           # Town entity: recursos, estabilidad
├── relation.h/.c       # Relation: trust, trade, tension, state machine
├── simulation.h/.c     # Logic engine: consumo, producción, irreversibilidad
├── events.h/.c         # Random events + RNG determinista
├── input.h/.c          # Keyboard handling
├── renderer.h/.c       # OpenGL ES 2.0 rendering
└── gl_utils.h/.c       # Shader compilation, primitives
```

**Separación clara**:
- `world.*`: Contenedor de datos puro, sin lógica
- `simulation.*`: Toda la lógica de turnos y checks de irreversibilidad
- `events.*`: RNG determinista (xorshift32), eventos con 8% probabilidad
- `renderer.*`: Estado OpenGL, sin lógica de juego

## Desarrollo

### Añadir nuevos eventos
Editar [src/events.c](src/events.c) y añadir casos en `events_process_random()`.

### Modificar umbrales
Los umbrales están definidos como constantes en los archivos `.c`:
```c
#define RESOURCE_CRITICAL 20.0f
#define TRUST_EMBARGO_THRESHOLD 20.0f
#define TENSION_SKIRMISH_THRESHOLD 80.0f
```

### Debugging
El log circular muestra los últimos 10 eventos. Para debug más profundo, añade printfs en `simulation_step()`.

## Créditos

Proyecto creado como demostración de sistemas complejos con mecánicas de irreversibilidad.

Optimizado para Raspberry Pi y dispositivos ARM de bajo consumo.

## Licencia

Este proyecto está disponible bajo los términos que el autor especifique.
