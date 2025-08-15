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

void Enigma_Process(const char* input, char* output);
char Enigma_ProcessLetter(enigma_t* enigma, char c);
void Enigma_ProcessMesssage(enigma_t* enigma, const char* input, char* output);
int Rotor_Step(rotor_t* rotor);
char Rotor_Process(rotor_t* rotor, char l);
int Rotor_FindIndex(rotor_t* rotor, char l);
char Rotor_ProcessReverse(rotor_t* rotor, char l);
int Rotor_IsAtNotch(rotor_t* rotor);
void processMessage(const char* input, char* processedMessage);

void processMessage(const char* input, char* processedMessage) {
	int n = 0;
	for (int i = 0; i < strlen(input); i++) {
		char c = input[i];
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
			processedMessage[n++] = toupper(c);
		}
	}
}

int Rotor_Step(rotor_t* rotor) {
	int atNotch = rotor->position == (rotor->notch[0] - 'A') || rotor->position == (rotor->notch[1] - 'A');
	rotor->position = (rotor->position + 1) % 26;
	return atNotch;
}

int Rotor_FindIndex(rotor_t* rotor, char l) {
	for (int i = 0; i < 26; i++) {
		if (rotor->wiring[i] == l) {
			return i;
		}
	}
	return -1;
}

char Rotor_Process(rotor_t* rotor, char l) {
	int entryIndex = (l - 'A' + rotor->position) % 26;
	char entry = rotor->wiring[entryIndex];
	int exitIndex = entry - 'A' - rotor->position;
	if (exitIndex < 0) {
		exitIndex += 26;
	}
	char exit = ALPHABET[exitIndex];
	return exit;
}

char Rotor_ProcessReverse(rotor_t* rotor, char l) {
	int entryIndex = (l - 'A' + rotor->position) % 26;
	char entry = ALPHABET[entryIndex];
	int exitIndex = Rotor_FindIndex(rotor, entry) - rotor->position;
	if (exitIndex < 0) {
		exitIndex += 26;
	}
	char exit = ALPHABET[exitIndex];
	return exit;
}

int Rotor_IsAtNotch(rotor_t* rotor) {
	char n = ALPHABET[rotor->position];
	return n == (rotor->notch[0] - 'A') || n == (rotor->notch[1] - 'A');
}

char Enigma_ProcessLetter(enigma_t* enigma, char c) {
	char l = c;
	int step = 1;
	for (int i = 2; i >= 0; --i) {
		rotor_t* dr = &enigma->rotors[i];
		if (Rotor_IsAtNotch(dr) != 0) {
			step = 1;
		}
		if (step != 0) {
			step = Rotor_Step(dr);
		}
	}

	for (int i = 2; i >= 0; --i) {
		rotor_t* dr = &enigma->rotors[i];
		l = Rotor_Process(dr, l);
	}

	l = enigma->reflector.wiring[l - 'A'];

	for (int i = 0; i < 3; ++i) {
		rotor_t* dr = &enigma->rotors[i];
		l = Rotor_ProcessReverse(dr, l);
	}

	return l;
}

void Enigma_ProcessMesssage(enigma_t* enigma, const char* input, char* output) {
	int n = 0;
	for (int i = 0; i < strlen(input); i++) {
		char c = Enigma_ProcessLetter(enigma, input[i]);
		if (i != 0 && c != 0 && i % 5 == 0) {
			output[n++] = ' ';
		}
		output[n++] = c;
	}
}

void Enigma_Process(const char* input, char* output) {
	pr_info("Enigma Input: %s\n", input);

	enigma_t enigma = {
		.rotors = {
			{ .wiring = ROTOR_I,   .notch = { 'Q', '\0' }, .ring = 1, .position = 0 },
			{ .wiring = ROTOR_II,  .notch = { 'E', '\0' }, .ring = 1, .position = 0 },
			{ .wiring = ROTOR_III, .notch = { 'V', '\0' }, .ring = 1, .position = 0 }
		},
		.reflector = { .wiring = REFLECTOR_UKW_B }
	};

	static char processedMessage[2040] = { 0 };
	memset(processedMessage, 0, sizeof(processedMessage));
	processMessage(input, processedMessage);
	pr_info("Enigma Processed: %s\n", processedMessage);

	Enigma_ProcessMesssage(&enigma, processedMessage, output);
	pr_info("Enigma Output: %s\n", output);
}

