# Registro de puesta en marcha de SolarSense (INT02.03)

Rellena este registro si realizas la actividad de Ampliación en el laboratorio. Anota los valores que midas y el resultado de cada prueba; marca como `NO EJECUTADA` cualquier prueba que no hayas realizado.

- **Número de serie de la PCB:**
- **Variante de ensamblado:** Variante A (`RINJ1..4` `DNP`) / Variante B (`RINJ1..4` pobladas)
- **Instrumentos calibrados utilizados:** (fuente con límite de corriente, multímetro, osciloscopio)

| Prueba | Criterio de aceptación | Valor medido | Resultado (`PASA`/`DETENER`/`NO EJECUTADA`) |
|---|---|---|---|
| PM-01 | $R(\texttt{TP\_3V3},\,\texttt{TP\_GND1}) > 10\,\mathrm{k\Omega}$ | | |
| PM-02 | Consumo en reposo sin Pico $< 5{,}0\,\mathrm{mA}$ (presupuesto calculado $3{,}18\,\mathrm{mA}$) | | |
| PM-03 | `TP_3V3` $3{,}30\pm 0{,}05\,\mathrm{V}$, `TP_VM_BUF1` $1{,}650\pm 0{,}020\,\mathrm{V}$ | | |
| PM-04 | Enumeración `I2C0`: `0x48`, `0x6A`, `WHO_AM_I = 0x6C` | | |
| PM-05 | Reposo IMU $[0,0,+1\,g]$, giro $+Z$ con $\omega_z > 0$ CCW | | |
| PM-06 | Ruido RMS en oscuridad ($128$/$860\,\mathrm{SPS}$) | | |
| PM-07 | Calibración angular en banco óptico $\pm 30^\circ$ | | |
