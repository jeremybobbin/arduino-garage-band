#include <Servo.h>

#define LENGTH(x) (sizeof(x)/sizeof(*(x)))

#define C3  131
#define CS3 139
#define D3  147
#define DS3 156
#define E3  165
#define F3  175
#define FS3 185
#define G3  196
#define GS3 208
#define A3  220
#define AS3 233
#define B3  247

#define C4  262
#define CS4 277
#define D4  294
#define DS4 311
#define E4  330
#define F4  349
#define FS4 370
#define G4  392
#define GS4 415
#define A4  440
#define AS4 466
#define B4  494

#define C5   523
#define CS5  554
#define D5   587
#define DS5  622
#define E5   659
#define F5   698
#define FS5  740
#define G5   784
#define GS5  831
#define A5   880
#define AS5  932
#define B5   988

#define C6  1047
#define CS6 1109
#define D6  1175
#define DS6 1245
#define E6  1319
#define F6  1397
#define FS6 1480
#define G6  1568
#define GS6 1661
#define A6  1760
#define AS6 1865
#define B6  1976


int major[] = {
	C3,
	D3,
	E3,
	F3,
	G3,
	A3,
	B3,
	C4,
	D4,
	E4,
	F4,
	G4,
	A4,
	B4,
	C5,
	D5,
	E5,
	F5,
	G5,
	A5,
	B5,
};


struct Note {
	int pitch;
	int len;
};

struct Note notes[] = {
	// 4
	{0,  90},
	{4,  90},
	{0,  90},
	{4,  90},

	// 5
	{2,  72},
	{1,  72},
	{3,  72},
	{5,  72},
	{4,  72},

	// 8
	{0,  45},
	{2,  45},
	{4,  45},
	{8,  45},
	{9,  45},
	{8,  45},
	{9,  45},
	{8,  45},

	// 4
	{0,  90},
	{4,  90},
	{0,  90},
	{4,  90},

	// 9
	{0,  40},
	{1,  40},
	{2,  40},

	{3,  40},
	{4,  40},
	{5,  40},

	{6,  40},
	{7,  40},
	{8,  40},


	// 6
	{0,  60},
	{1,  60},
	{2,  60},
	{3,  60},
	{4,  60},
	{5,  60},
};


/*
int strikes[] = {
	{60},
	{60},
	{60},
	{60},
	{60},
	{60},

};
*/

Servo servo;

int i = 0;

void setup() {
	servo.attach(3);
	Serial.begin(9600);
}

/*
void loop() {
	char buf[128];
	struct Note *n = &notes[i%(LENGTH(notes))];
	int j = i / LENGTH(notes);

	if (n->pitch >= 0) {
		tone(2, major[(n->pitch+(j))%LENGTH(major)], n->len*2);
	} else {
		noTone(2);
	}

	sprintf(buf, "playing %d note(%d) %d for %d\n", j, i, n->pitch, n->len);
	Serial.print(buf);

	delay(n->len*2);
	i++;
}
*/

void loop() {
	char buf[128];
	struct Note *n = &notes[i%(LENGTH(notes))];
	int j = i / LENGTH(notes);

	if (n->pitch >= 0) {
		servo.write(90);
		delay((((long)n->len)*500/180));
		servo.write(78);
	} else {
		noTone(2);
	}

	//sprintf(buf, "72*500 = %ld; 72*500/90 = %3\n", (long)72*(long)500, 72*500/90);
	//Serial.print(buf);
	//sprintf(buf, "playing %d note(%d) %d for %d\n", j, i, n->pitch, (((long)n->len)*500/180));
	//Serial.print(buf);

	delay((((long)n->len)*500/180));
	i++;
}
