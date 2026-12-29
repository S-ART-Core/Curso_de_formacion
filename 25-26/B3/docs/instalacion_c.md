# Guía rápida de instalación: compilador C (`gcc`), depurador (`gdb`) y `cmake`

## Linux (Debian / Ubuntu / Fedora / Arch)

```bash
# Debian / Ubuntu
sudo apt update && sudo apt install -y build-essential gdb cmake ninja-build

# Fedora
sudo dnf install -y gcc gdb cmake ninja-build make

# Arch Linux
sudo pacman -S --needed base-devel gdb cmake ninja
```

## Comprobación inicial

```bash
gcc --version
gdb --version
cmake --version
```

Todos los ejercicios en anfitrión de los capítulos 3 a 11 se compilan en C11 con avisos estrictos y sanitizadores de memoria:

```bash
gcc -std=c11 -Wall -Wextra -Werror -O0 -g -fsanitize=address,undefined archivo.c -o programa
```
