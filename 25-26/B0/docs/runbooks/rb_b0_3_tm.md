# B0.3 · Análisis de telemetría

Ejecuta estos comandos desde la raíz de tu copia del repositorio.

## 1. Preparar el entorno

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

## 2. Obtener la gráfica

En los comandos siguientes sustituye `tu_usuario` por tu identificador.

```bash
mkdir -p 25-26/B0/submissions/tu_usuario/B0.3
python3 25-26/B0/src/telemetry/tm_plot.py --in 25-26/B0/data/tm_case_01.csv --out 25-26/B0/submissions/tu_usuario/B0.3/tm_plot.png
```

## 3. Detectar eventos

```bash
python3 25-26/B0/src/telemetry/tm_analyze.py --in 25-26/B0/data/tm_case_01.csv
```

Anota los resultados iniciales y los valores que aparecen en la sección **PARÁMETROS DEL ALUMNO** del script.

## 4. Cambiar un parámetro

Crea una copia del programa en tu carpeta de entrega:

```bash
cp 25-26/B0/src/telemetry/tm_analyze.py 25-26/B0/submissions/tu_usuario/B0.3/tm_analyze.py
```

Modifica únicamente un parámetro de esa sección, por ejemplo el umbral `EPS_LOW_VOLTAGE_V` o `COMMS_DROP_RSSI_DBM`. Registra el valor inicial y el nuevo. Ejecuta tu copia y compara los eventos obtenidos con los resultados iniciales.

```bash
python3 25-26/B0/submissions/tu_usuario/B0.3/tm_analyze.py --in 25-26/B0/data/tm_case_01.csv
```

## 5. Informe y entrega

Crea un informe Markdown en tu carpeta B0.3 con los eventos detectados (incluye los tiempos aproximados), los subsistemas implicados, una acción concreta como operador y el efecto del cambio de parámetro. Añade la gráfica y la copia modificada del script. Presenta la carpeta mediante una PR.
