# Simulador de planificación de CPU: Round Robin

Programa en **C** que simula el algoritmo de planificación de CPU **Round Robin** (planificación por turnos con quantum) desde la consola. El usuario carga un conjunto de procesos con su tiempo de servicio y un quantum, y el programa muestra paso a paso cómo se reparte la CPU, teniendo en cuenta el **costo del cambio de contexto**, y calcula el **tiempo de retorno** y el **tiempo de espera** de cada proceso y sus promedios.

Trabajo práctico de **Sistemas Operativos**, Universidad Nacional de Luján.

**Autores:** Sosa Mateo (195294), Romero Monteagudo Micael (200834), Roldan Tomás Nahuel (200924), Ocampo Lucas (189420) y Oglialoro Franco (97964).

---

## Tabla de contenidos

1. [Compilación y ejecución](#compilación-y-ejecución)
2. [Uso del programa](#uso-del-programa)
3. [Arquitectura](#arquitectura)
4. [Modelo de simulación](#modelo-de-simulación)
5. [Algoritmo paso a paso](#algoritmo-paso-a-paso)
6. [Métricas calculadas](#métricas-calculadas)
7. [Ejemplo completo](#ejemplo-completo)
8. [Limitaciones conocidas](#limitaciones-conocidas)

---

## Compilación y ejecución

Se necesita un compilador de C (por ejemplo, `gcc`). El proyecto consta de un único archivo fuente:

```bash
gcc -o roundrobin "tpso - roundrobin.c"
./roundrobin
```

> El archivo está guardado con codificación ISO-8859-1 y saltos de línea de Windows (CRLF). Esto no afecta la compilación, ya que los caracteres con tilde solo aparecen en los comentarios del encabezado.

## Uso del programa

Al iniciar se muestra un menú que se repite hasta elegir la opción `0`:

| Opción | Acción |
|---|---|
| `0` | Salir. |
| `1` | **Cargar procesos:** pide la cantidad de procesos y el tiempo de servicio (TS) de cada uno. Los PID se asignan automáticamente (1, 2, 3, …). |
| `2` | **Cargar quantum:** pide la ráfaga de CPU (quantum) del algoritmo. |
| `3` | **Round Robin:** ejecuta la simulación y muestra los resultados. |
| `4` | **Mostrar procesos:** lista cada proceso con su PID y su TS actual. |

El orden habitual es `1` → `2` → `3`. Las entradas se validan: si se ingresa texto o un número negativo, el programa vuelve a pedir el dato.

> Después de una simulación el quantum se reinicia a `0` y los tiempos de servicio de los procesos quedan consumidos, por lo que para simular de nuevo hay que volver a cargar procesos (opción `1`) y quantum (opción `2`).

## Arquitectura

Es un programa de un solo archivo, estructurado en funciones pequeñas y con **estado compartido por punteros**: `main` declara los datos y se los pasa al menú, que los reenvía a cada operación.

```mermaid
flowchart TD
    MAIN[main<br/>declara procesos, terminados,<br/>cantPr y quantum] --> MENU[menu]
    MENU -- "1" --> CP[cargar_procesos]
    MENU -- "2" --> CQ[cargar_quantum]
    MENU -- "3" --> RR[roundrobin]
    MENU -- "4" --> MP[mostrar_procesos]
    CP --> VN[validacion_natural]
    CQ --> VN
    MENU --> VE[validacion_entero]
    RR --> SUM[sumatoria]
```

### Estructuras de datos

```c
typedef struct proceso {      // Un proceso en ejecución
    int pid;                  // Identificador (1..n)
    int ts;                   // Tiempo de servicio RESTANTE
} Proceso;

typedef struct terminado {    // Resultado de un proceso finalizado
    int    pid;               // Identificador
    double r;                 // Instante del reloj en que terminó
    int    ts;                // Tiempo de servicio ORIGINAL
} Terminado;
```

Se usan dos arreglos dinámicos (`malloc`) del mismo tamaño, indexados por posición:

- `procesos[i]`: estado de la simulación; su `ts` se va reduciendo hasta llegar a `0`.
- `terminados[i]`: guarda el `ts` original (para poder calcular el tiempo de espera al final) y se completa con el PID y el instante de finalización cuando el proceso termina.

### Funciones

| Función | Responsabilidad |
|---|---|
| `main` | Declara los datos, llama a `menu` y libera la memoria al salir. |
| `menu` | Muestra las opciones, valida la elección y despacha a la función correspondiente. |
| `validacion_natural` | Lee un entero no negativo, repitiendo la lectura hasta que sea válido. |
| `validacion_entero` | Lee un entero (para la opción del menú) mostrando un mensaje. |
| `cargar_procesos` | Reserva memoria para `n` procesos, asigna los PID y pide el TS de cada uno. |
| `cargar_quantum` | Pide el quantum. |
| `mostrar_procesos` | Imprime PID y TS de cada proceso. |
| `sumatoria` | Suma el tiempo de servicio restante de todos los procesos; vale `0` cuando todos terminaron. |
| `roundrobin` | Ejecuta la simulación e imprime la traza y las métricas. |

## Modelo de simulación

La simulación parte de estas hipótesis:

- **Todos los procesos llegan en el instante 0** y se ubican en la cola en el orden en que se cargaron. Como no hay llegadas posteriores, recorrer el arreglo circularmente equivale a una cola FIFO.
- Hay una única CPU, y cada proceso la usa durante **a lo sumo un quantum** por turno.
- Si al proceso le queda más tiempo que el quantum, consume el quantum completo y vuelve al final de la cola. Si le queda igual o menos, termina dentro del turno y usa solo lo que necesita.
- **Costo del cambio de contexto:** se define un *tiempo de interrupción* `ti = quantum / 4`. Cada vez que la CPU pasa a un proceso **distinto** del que ejecutó en el turno anterior, el reloj avanza `ti / 2`. Si el mismo proceso ejecuta dos turnos seguidos (porque es el único que queda), no se suma ese costo.
- El **primer** despacho de la simulación suma `ti` completo (`ti/2` por la carga inicial más `ti/2` por el cambio hacia el primer proceso).

## Algoritmo paso a paso

```mermaid
flowchart TD
    A([Inicio]) --> B{"quantum ≤ 0<br/>o sin procesos?"}
    B -- sí --> Z["Error: faltan datos"]
    B -- no --> C["ti = quantum / 4<br/>reloj r = 0<br/>proceso anterior = ninguno"]
    C --> D{"sumatoria(ts) > 0?"}
    D -- no --> M["Calcular TR y TE<br/>e imprimir promedios"]
    D -- sí --> E["Recorrer los procesos<br/>en orden"]
    E --> F{"ts del proceso ≠ 0?"}
    F -- no --> E
    F -- sí --> G{"es distinto del<br/>proceso anterior?"}
    G -- sí --> H["r += ti/2"]
    G -- no --> I
    H --> I{"ts > quantum?"}
    I -- sí --> J["ts -= quantum<br/>r += quantum"]
    I -- no --> K["r += ts<br/>ts = 0<br/>registrar fin: r"]
    J --> L["imprimir PID, ts restante, r"]
    K --> L
    L --> E
    E -- "fin de la vuelta" --> D
    M --> N["quantum = 0"]
    N --> O([Fin])
```

En cada turno se imprime una línea con el **PID**, el **tiempo de servicio restante** después del turno y el **reloj** al terminar. La simulación termina cuando `sumatoria` devuelve `0`.

## Métricas calculadas

Como todos los procesos llegan en `t = 0`, el instante de finalización coincide con el tiempo de retorno.

| Métrica | Fórmula | Significado |
|---|---|---|
| **TR** (tiempo de retorno) | instante de finalización del proceso | Tiempo total desde que llega hasta que termina. |
| **TE** (tiempo de espera) | `TR − TS` | Tiempo que el proceso pasó sin usar la CPU (esperando en cola o durante cambios de contexto). |
| **TR promedio** | `Σ TR / n` | Promedio sobre todos los procesos. |
| **TE promedio** | `Σ TE / n` | Promedio sobre todos los procesos. |

## Ejemplo completo

Tres procesos con tiempos de servicio **5, 3 y 8**, y quantum **4**. Entonces `ti = 4 / 4 = 1.00` y cada cambio de contexto suma `ti / 2 = 0.5`.

**Entrada** (opciones del menú `1`, `2` y `3`):

```
[!] Ingrese opcion: 1
[!] Ingrese cantidad de procesos a cargar: 3
[!] Ingrese tiempo de servicio del proceso 1: 5
[!] Ingrese tiempo de servicio del proceso 2: 3
[!] Ingrese tiempo de servicio del proceso 3: 8
[!] Ingrese opcion: 2
[!] Ingrese rafaga de CPU: 4
[!] Ingrese opcion: 3
```

**Salida:**

```
[!] SIMULACION ROUND ROBIN [!]

[!] Tiempo de interrupcion: 1.00

PID - TS restante - Reloj
1     1             5.00
2     0             8.50
3     4             13.00
1     0             14.50
3     0             19.00

[!] TR y TE promedio [!]

PID  -  TR  -  TE
1       14.50  9.50
2       8.50  5.50
3       19.00  11.00

[!] Tiempo de espera promedio: 8.67

[!] Tiempo de retorno promedio: 14.00
```

**Cómo se llega a ese resultado:**

| Turno | Proceso | Costo de cambio | Ejecución | Reloj | TS restante |
|---|---|---|---|---|---|
| 1 | P1 | 1.0 (primer despacho) | 4 | 5.00 | 1 |
| 2 | P2 | 0.5 | 3 (termina) | 8.50 | 0 |
| 3 | P3 | 0.5 | 4 | 13.00 | 4 |
| 4 | P1 | 0.5 | 1 (termina) | 14.50 | 0 |
| 5 | P3 | 0.5 | 4 (termina) | 19.00 | 0 |

P2 se saltea en la segunda vuelta porque ya terminó.

## Limitaciones conocidas

- **Procesos con TS = 0:** el programa acepta cargar un proceso con tiempo de servicio `0`. Ese proceso nunca se ejecuta, y como su registro en `terminados` no se completa, la tabla final muestra valores sin inicializar para él.
- **Memoria:** volver a usar la opción `1` reserva nuevos arreglos sin liberar los anteriores (solo se libera al salir).
- **Llegadas simultáneas:** el modelo asume que todos los procesos llegan en `t = 0`; no admite tiempos de llegada distintos ni procesos que se agreguen durante la simulación.
- **Entrada:** `validacion_entero` y `validacion_natural` descartan el resto de la línea al detectar un error, pero no controlan el fin de archivo (EOF) de la entrada estándar.
