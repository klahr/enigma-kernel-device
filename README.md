# Enigma Kernel Device

## Table of Contents
- [Description](#description)
- [Installation](#installation)
- [Usage](#usage)
- [Maintainers](#maintainers)
- [Contributing](#contributing)

## Description
This is a Kernel Character Device driver that performs text encryption and decryption using the principles of the historic Enigma machine. The Enigma was an electromechanical cipher device famously used during World War II to secure military communications, providing a complex yet fascinating method of encryption that baffled adversaries for years.

## Installation
```yaml
$ git clone https://git.sr.ht:~/klahr/enigma-kernel-device
$ cd enigma-kernel-device
$ make
$ ./install.sh # You will get a error (ignore) if the module is not already loaded.
```

## Usage
### Encrypt
```bash
$ echo "Hello, World!" > /dev/enigma
$ cat /dev/enigma
ILBDA AMTAZ
```
### Decrypt
```bash
$ echo "ILBDA AMTAZ" > /dev/enigma
$ cat /dev/enigma
HELLO WORLD
```

## Maintainers
[~klahr](https://sr.ht/~klahr)

## Contributing
We enthusiastically encourage and welcome contributions.
