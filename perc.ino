#include <Servo.h>

#define LENGTH(x) (sizeof(x)/sizeof(*(x)))

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define RING(b, i) ((b)[(i)%LENGTH(b)])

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


struct {
	int pitch;
	int len;
} guitar[] = {
	// 4
	{0,  90},
	{1,  90},
	{2,  90},
	{3,  90},
	{4,  90},
	{5,  90},
	{6,  90},
	{7,  90},
};

struct {
	int angle;
	int len;
} drums[] = {
	// 4
	{90, 180},
	{80, 360},
	{90, 360},
	{80, 180},

};

Servo servo;

int i = 0;

/* guitar index & drum index */
int gi, di;

int gs, ds;


void setup() {
	gi = 0;
	di = 0;
	gs = 0;
	ds = 0;

	servo.attach(3);
	Serial.begin(9600);

}

char buf[1024];
void loop() {
	/* guitar sleep & drum sleep */
	if (gs == 0) {
		if (RING(guitar, gi).pitch >= 0) {
			tone(2, major[(RING(guitar, gi).pitch)%LENGTH(major)]);

			gs = RING(guitar, gi).len;
			sprintf(buf, "setting gs: %d\n", gs);
			Serial.print(buf);
		} else {
			noTone(2);
		}
		gi++;
	}

	if (ds == 0) {
		servo.write(RING(drums, di).angle);

		ds = RING(drums, di).len;
		sprintf(buf, "setting ds: %d\n", ds);
		Serial.print(buf);
		di++;
	}

	/* sleep minimum amount of time required until the next note */
	int t = MIN(ds, gs);
	delay(t*4);

	sprintf(buf, "sleeping %d\n", t);
	Serial.print(buf);

	ds -= t;
	gs -= t;

	sprintf(buf, "ds: %d, gs: %d\n", ds, gs);
	Serial.print(buf);
	sprintf(buf, "di: %d, gi: %d\n", di, gi);
	Serial.print(buf);
	gi = gi % LENGTH(guitar);
	di = di % LENGTH(drums);

	i++;
}
