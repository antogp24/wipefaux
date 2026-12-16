set substitute-path /project .

file wipefaux.elf
target remote localhost:3333

monitor reset shellhalt
load
