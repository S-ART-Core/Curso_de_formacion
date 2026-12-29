#ifndef B3_FLIGHT_MEM_UTILS_H
#define B3_FLIGHT_MEM_UTILS_H

#include <stdbool.h>
#include <stdint.h>

#define B3_SIM_RAM_BASE_ADDR 0x20000000U
#define B3_SIM_RAM_WORDS 16384U /* 64 KiB de RAM simulada en anfitrión */
#define B3_SIM_RAM_BYTES (B3_SIM_RAM_WORDS * 4U)

/* Interfaz recuperada de Practica1-1 sobre ventana simulada segura. */
bool mem_fill_area(unsigned int init_address,
                   unsigned int num_words,
                   unsigned int init_word_value);

bool mem_read_word(unsigned int address, uint32_t *word_out);

#endif /* B3_FLIGHT_MEM_UTILS_H */
