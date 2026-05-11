#include <Servo.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define LENGTH(x) (sizeof(x)/sizeof(*(x)))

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


int minor[] = {
	C3,
	D3,
	DS3,
	F3,
	G3,
	GS3,
	B3,
	C4,
	D4,
	DS4,
	F4,
	G4,
	GS4,
	B4,
	C5,
	D5,
	DS5,
	F5,
	G5,
	GS5,
	B5,
};

int major[] = {
	C3,
	D3,
	DS3,
	F3,
	G3,
	GS3,
	AS3,
	C4,
	D4,
	DS4,
	F4,
	G4,
	GS4,
	AS4,
	C5,
	D5,
	DS5,
	F5,
	G5,
	GS5,
	AS5,
};


struct {
	int pitch;
	int len;
} guitar[] = {
	// 8
	{0,  45},
	{2,  45},
	{4,  45},
	{6,  45},
	{5,  45},
	{4,  45},
	{3,  45},
	{1,  45},
};

struct {
	int angle;
	int len;
} drums[] = {
	// 4
	{93, 180},
	{76, 180},
	{93, 180},
	{76, 180},

	// 6
	{93, 60},
	{76, 60},
	{93, 60},
	{76, 60},
	{93, 60},
	{76, 60},

};

Servo servo;

int i;
char buf[1024];

/* guitar index & drum index */
int gi, di;

/* guitar sleep & drum sleep */
int gs, ds;

void setup() {
	i = 0;
	gi = 0;
	di = 0;
	gs = 0;
	ds = 0;

	servo.attach(3);
	Serial.begin(9600);

}

void loop() {
	int *scale;

	/* if the guitar is awake & ready to play */
	if (gs == 0) {

		/* play major scale on even passes */
		/* and on every pass, play three whole-steps up */
		if (gi/LENGTH(guitar) % 2) {
			tone(2, RING(major, RING(guitar, gi).pitch+(gi/LENGTH(guitar)*3)));
		} else {
			tone(2, RING(minor, RING(guitar, gi).pitch+(gi/LENGTH(guitar)*3)));
		}

		gs = RING(guitar, gi).len;
		gi++;
	}

	/* if the drums are awake & ready to play */
	if (ds == 0) {
		servo.write(RING(drums, di).angle);

		ds = RING(drums, di).len;
		di++;
	}

	/* sleep minimum amount of time required until the next note */
	int t = MIN(ds, gs);

	delay(t*4);

	ds -= t;
	gs -= t;

	i++;
}
