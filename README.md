# Lab 5: Linux Kernel Modules (`hello1.ko` & `hello2.ko`)

Проект із двох взаємодіючих модулів ядра Linux для архітектури ARMv7 (BeagleBone Black / QEMU):
* **`inc/hello1.h` (підключено через `ccflags-y := -I$(src)/inc`)**: спільний заголовковий файл з оголошенням експортованої функції `print_hello()`.
* **`hello1.ko`**: реалізує та експортує (`EXPORT_SYMBOL`) функцію `print_hello()`, фіксує час ядра `ktime_get()` до та після виклику `pr_info()`, зберігає події у двозв'язному списку (`struct list_head`, `kmalloc` / `kfree`) та при вивантаженні виводить тривалість кожного друку в наносекундах.
* **`hello2.ko`**: приймає параметр `count` (`uint`, за замовчуванням `1`, права `0444` у `/sys/module/hello2/parameters/count`), валідує його (`pr_warn` при `0` або `5..10`, `pr_err` та `-EINVAL` при `> 10`) і викликає `print_hello()` у циклі.
