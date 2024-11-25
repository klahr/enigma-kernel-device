# Enigma Kernel Driver

## Usage
### Encrypt
```bash
$ echo "Hello, World!" > /dev/enigma
$ cat /dev/enigma
ILBDA AMTAZ
$ echo "ILBDA AMTAZ" > /dev/enigma
$ cat /dev/enigma
HELLO WORLD
```
### Decrypt
```bash
$ echo "ILBDA AMTAZ" > /dev/enigma
$ cat /dev/enigma
HELLO WORLD
```
