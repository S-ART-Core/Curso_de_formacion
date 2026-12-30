# Comprobación de los archivos CAM en GerbView (PCB06.01 y PCB06.02)

1. Comprueba que el contorno `Edge.Cuts` está cerrado y que no hay segmentos duplicados. La separación del cobre al borde debe ser $\ge 0{,}50\,\mathrm{mm}$.
2. Superpón los taladros Excellon (PTH y NPTH) a las capas de cobre `F.Cu` y `B.Cu`. Comprueba que coinciden con los pads y los orificios de montaje `M1..M4`.
3. Revisa las aberturas de máscara de soldadura (`F.Mask` y `B.Mask`) de cada pad. Comprueba que se conservan los puentes de máscara entre los pads de paso fino (`U3`, `U4`).
4. Comprueba que se puede leer la serigrafía de ambas caras (`F.Silkscreen`, `B.Silkscreen`), que no invade los pads y que se distinguen el pin 1 y las marcas de polaridad.
5. Inspecciona el plano de masa de `B.Cu`. En SolarSense, comprueba también que se respeta el recorte de cobre (*keepout*) bajo `/SUM1..4` de `D1`.
6. Revisa el contenido del paquete: 8 capas Gerber funcionales (`F.Cu`, `B.Cu`, `F.Mask`, `B.Mask`, `F.Silkscreen`, `B.Silkscreen`, `F.Paste` y `Edge.Cuts`), taladros PTH y NPTH y tablas BOM/CPL. Incluye `B.Paste` vacía solo si la exige el fabricante. Para SolarSense, distingue los componentes `RINJ1..4` sin montar (`DNP`, variante A) de los montados (variante B).
