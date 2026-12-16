# Enigma Kernel Device

![Example](data/animation.gif "Example")

## Table of Contents
- [Description](#description)
- [Installation](#installation)
- [Usage](#usage)
- [Send encrypted E-mail](#send-encrypted-e-mail)
- [Maintainers](#maintainers)
- [Contributing](#contributing)

## Description
This is a Kernel Character Device driver that performs text encryption and decryption using the principles of the historic Enigma machine. The Enigma was an electromechanical cipher device famously used during World War II to secure military communications, providing a complex yet fascinating method of encryption that baffled adversaries for years.

## Installation
```yaml
$ git clone https://git.sr.ht:~/klahr/enigma-kernel-device
$ cd enigma-kernel-device
$ make
$ sudo make install
```

## Usage
### Encrypt
```bash
$ echo "hello, world" > /dev/enigma
$ cat /dev/enigma
ILBDA AMTAZ
```
### Decrypt
```bash
$ echo "ILBDA AMTAZ" > /dev/enigma
$ cat /dev/enigma
HELLO WORLD
```

## Send encrypted E-mail
```bash
echo "Secret message" | tee /dev/enigma >/dev/null && mutt -s "Encrypted E-mail" john.doe@example.com < /dev/enigma
```

## Maintainers
[~klahr](https://github.com/klahr)

## Contributing
We enthusiastically encourage and welcome contributions.
