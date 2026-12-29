# Proyecto Final P04 — Integración, diagnóstico y verificación de SolarSense

Integra `p01_core/` (`P01`), `hal/` (`P02`), arquitectura concurrente (`P03`) y los drivers ICD verificados de SolarSense (`U3` `ADS1115IDGS` en `0x48` con PGA $\pm 2{,}048\,\mathrm{V}$ y `U4` `LSM6DSOTR` en `0x6A`), ejecutando la batería oficial de 15 pruebas (`T1`--`T9` originales preservadas + `T10`--`T13` ampliadas + `T14`--`T15` de decisiones propias) y auditando el conteo exacto de `639` pulsos `SCL` (`459` con `GP6`).

La compilación y las comprobaciones en anfitrión no acreditan el funcionamiento físico en RP2040. La compilación cruzada de esta publicación queda pendiente de verificación.
