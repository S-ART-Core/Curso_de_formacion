# Lista de comprobación CAM de 6 puntos en GerbView (`PCB06.01` y `PCB06.02`)

1. **Contorno `Edge.Cuts` cerrado y sin segmentos duplicados** (con holgura de cobre al borde $\ge 0{,}50\,\mathrm{mm}$).
2. **Alineación exacta de taladros Excellon (PTH y NPTH)** respecto a los *pads* de `F.Cu`/`B.Cu` y taladros de montaje `M1..M4`.
3. **Aberturas de máscara de soldadura (`F.Mask`/`B.Mask`)** limpias sobre cada *pad* sin puentes faltantes en paso fino (`U3`, `U4`).
4. **Legibilidad de serigrafía (`F.Silkscreen`/`B.Silkscreen`)** sin texto pisando *pads*, con marcas de pin 1 y polaridad visibles.
5. **Integridad del plano de masa `B.Cu`** (y recorte *keepout* limpio bajo `/SUM1..4` de `D1` en SolarSense).
6. **Coherencia documental de paquete:** 8 capas Gerber funcionales (`F.Cu`, `B.Cu`, `F.Mask`, `B.Mask`, `F.Silkscreen`, `B.Silkscreen`, `F.Paste`, `Edge.Cuts`; `B.Paste` vacía opcional únicamente si el fabricante lo exige) + taladros PTH/NPTH + tabla BOM/CPL (distinguiendo `DNP` en `RINJ1..4` para Variante A frente a Variante B en SolarSense).
