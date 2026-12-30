# Diagnóstico durante la puesta en marcha (INT02.02)

Los siguientes casos utilizan datos hipotéticos para practicar el diagnóstico de SolarSense. No proceden de medidas de laboratorio.

| Escenario | Prueba | Observación del caso | Tensión `TP_3V3` / `TP_VM_BUF1` | Consumo fuente | Enumeración `I2C0` |
|---|---|---|---|---|---|
| Caso 1 | PM-01 | Resistencia en frío `TP_3V3`--`TP_GND1` $= 1{,}2\,\Omega$ | Sin alimentar (`STOP`) | — | — |
| Caso 2 | PM-02/03 | Consumo en reposo $48\,\mathrm{mA}$ (límite $50\,\mathrm{mA}$ alcanzado) | $2{,}15\,\mathrm{V}$ / $1{,}07\,\mathrm{V}$ | $48\,\mathrm{mA}$ | No procede (`STOP`) |
| Caso 3 | PM-03/04 | Consumo $3{,}2\,\mathrm{mA}$, `TP_3V3` $= 3{,}30\,\mathrm{V}$, `TP_VM_BUF1` $= 1{,}65\,\mathrm{V}$ | Normal | $3{,}2\,\mathrm{mA}$ | Solo `0x48` responde; `0x6A` devuelve `NACK` |
| Caso 4 | PM-06 | `0x48` y `0x6A` responden (`0x6C`), oscuridad estable en 3 canales | Normal | $3{,}3\,\mathrm{mA}$ | `AIN2` fijo en $3{,}28\,\mathrm{V}$ (sin respuesta a luz) |
