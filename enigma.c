#include "enigma.h"
#include <linux/module.h>

const char* const ALPHABET        = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char* const REFLECTOR_UKW_A = "EJMZALYXVBWFCRQUONTSPIKHGD";
const char* const REFLECTOR_UKW_B = "YRUHQSLDPXNGOKMIEBFZCWVJAT";
const char* const REFLECTOR_UKW_C = "FVPJIAOYEDRZXWGCTKUQSBNMHL";
const char* const ROTOR_I         = "EKMFLGDQVZNTOWYHXUSPAIBRCJ";
const char* const ROTOR_II        = "AJDKSIRUXBLHWTMCQGZNPYFVOE";
const char* const ROTOR_III       = "BDFHJLCPRTXVZNYEIWGAKMUSQO";
const char* const ROTOR_IV        = "ESOVPZJAYQUIRHXLNFTGKDCMWB";
const char* const ROTOR_V         = "VZBRGITYUPSDNHLXAWMJQOFECK";
const char* const ROTOR_VI        = "JPGVOUMFYQBENHZRDKASXLICTW";

typedef struct {
	char* wiring;
	char* notch;
	char* ring_setting;
	char* position;;
} rotor_t;

typedef struct {
	char* wiring;
} reflector_t;

typedef struct {
	rotor_t rotors[3];
	reflector_t reflector;
} enigma_t;

void Enigma_Process(const char* input) {
	pr_info("Enigma Input: %s\n", input);
}

