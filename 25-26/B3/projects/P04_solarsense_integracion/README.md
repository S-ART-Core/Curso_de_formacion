# P04 · Integración de SolarSense

Reúne los módulos de `p01_core/` (P01), la capa `hal/` (P02), la arquitectura concurrente de P03 y los drivers del ICD de SolarSense. Utiliza el ADC `U3` (`ADS1115IDGS`, dirección `0x48`, PGA $\pm 2{,}048\,\mathrm{V}$) y la IMU `U4` (`LSM6DSOTR`, dirección `0x6A`).

Ejecuta las 15 pruebas oficiales: `T1`–`T9`, las pruebas adicionales `T10`–`T13` y las pruebas `T14`–`T15`, relativas a las decisiones propias. Comprueba el presupuesto de 639 pulsos de SCL (459 si utilizas `GP6`).

Las pruebas de integración incluidas se ejecutan en el ordenador. Para verificar también el funcionamiento sobre RP2040 y las prestaciones físicas de SolarSense será necesario preparar y probar el firmware para la placa.
