# Instalación del compilador, GDB y CMake

## Linux

Ejecuta los comandos de tu distribución para instalar las herramientas.

```bash
# Debian / Ubuntu
sudo apt update && sudo apt install -y build-essential gdb cmake ninja-build

# Fedora
sudo dnf install -y gcc gdb cmake ninja-build make

# Arch Linux
sudo pacman -S --needed base-devel gdb cmake ninja
```

## Comprobación de la instalación

Comprueba que tienes acceso al compilador, al depurador y a CMake desde la terminal.

```bash
gcc --version
gdb --version
cmake --version
```

Para compilar un archivo C11 en el ordenador puedes utilizar esta orden. Las opciones de advertencia nos ayudan a detectar errores y los sanitizadores permiten encontrar problemas de memoria y comportamiento indefinido durante la ejecución:

```bash
gcc -std=c11 -Wall -Wextra -Werror -O0 -g -fsanitize=address,undefined archivo.c -o programa
```
