#include "enigma.h"
#include <linux/module.h>
#include <linux/ctype.h>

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
	const char* wiring;
	char notch[2];
	int ring;
	int position;
} rotor_t;

typedef struct {
	const char* wiring;
} reflector_t;

typedef struct {
	rotor_t rotors[3];
	reflector_t reflector;
} enigma_t;

void processMessage(const char* input, char* processedMessage) {
	int n = 0;
	for (int i = 0; i < strlen(input); i++) {
		char c = input[i];
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
			processedMessage[n++] = toupper(c);
		}
	}
}

void Enigma_Process(const char* input) {
	pr_info("Enigma Input: %s\n", input);

	enigma_t enigma = {
		.rotors = {
			{ .wiring = ROTOR_I,   .notch = { 'Q', '\0' }, .ring = 0, .position = 0 },
			{ .wiring = ROTOR_II,  .notch = { 'E', '\0' }, .ring = 0, .position = 0 },
			{ .wiring = ROTOR_III, .notch = { 'V', '\0' }, .ring = 0, .position = 0 }
		},
		.reflector = { .wiring = REFLECTOR_UKW_B }
	};

	char processedMessage[2040] = { 0 };
	processMessage(input, processedMessage);
	pr_info("Processed Message: %s\n", processedMessage);
}

