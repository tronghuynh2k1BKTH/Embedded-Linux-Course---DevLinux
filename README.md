# Embedded Linux Course (DevLinux)

My exercises and projects from the DevLinux Embedded Linux course: Linux system programming in C and C++, then kernel drivers.

## Highlights

| Project | What it shows |
|---|---|
| [Sensor gateway](final_assignment_gateway_sensor) | C++ threads, TCP sockets, shared data with a mutex, SQLite |
| [Peer-to-peer chat](lesson_06_socket_project) | C sockets, `select()`, a command-line interface |
| [GPIO driver](yocto_02_gpio_driver_legacy) | Kernel module that drives GPIO27 on a Raspberry Pi Zero W through mapped registers |
| [Character device driver](character_device_driver) | Kernel module with `open`, `read`, `write` and a `/dev` node |

## Lessons

| Lesson | Topic |
|---|---|
| [01](lesson_01_general_knowledge) | Makefiles, static and shared libraries |
| [02](lesson_02_linux_file_system) | File I/O, file descriptors, `O_APPEND` |
| [03](lesson_03_linux_process) | `fork`, `exec`, `wait`, environment variables |
| [04](lesson_04_thread) | POSIX threads and synchronisation |
| [05](lesson_05_signal) | Signals and timers |
| [06](lesson_06_socket_project) | Sockets: peer-to-peer chat |
| [07](lesson_07_pipe) | Pipes |

## Build

The code targets Linux. Projects with a `Makefile` build with `make` in their folder. Single-file exercises build with GCC, for example:

```sh
gcc -Wall -pthread lesson_04_thread/exercise_01/ex1.c -o ex1
```

The driver modules also need the kernel headers of the target machine. Each driver folder has its own README.
