/* The library of the Starling-16 for C. Made by `starling new`. */
#ifndef STARLING_H
#define STARLING_H

/* A number with 16 bits behind the point */
typedef int fixed;
#define FIXED(number) ((fixed)((number) * 65536))

/* A value that is not given, such as the color behind a text */
#define NONE ((int)0x80000000)

/* A map of art.s16 */
struct map;

/* An image of art.s16 */
struct image;

/* A layer of art.s16 */
struct layer;

/* x * y and x / y for numbers with a point */
fixed fixed_mul(fixed x, fixed y);
fixed fixed_div(fixed x, fixed y);

/* Buttons */
enum {
    BUTTON_B = 15,
    BUTTON_Y = 14,
    SELECT = 13,
    START = 12,
    UP = 11,
    DOWN = 10,
    LEFT = 9,
    RIGHT = 8,
    BUTTON_A = 7,
    BUTTON_X = 6,
    BUTTON_L = 5,
    BUTTON_R = 4,
};

/* Sounds */
enum {
    SOUND_JUMP = 0,
    SOUND_COIN = 1,
    SOUND_SHOOT = 2,
    SOUND_LASER = 3,
    SOUND_BOOM = 4,
    SOUND_HIT = 5,
    SOUND_BLIP = 6,
    SOUND_SELECT = 7,
    SOUND_POWERUP = 8,
    SOUND_DIE = 9,
    SOUND_BOUNCE = 10,
};

/* Waves. Those of @wave follow. */
enum {
    SQUARE = 0,
    PULSE = 1,
    TRIANGLE = 2,
    SAW = 3,
    SINE = 4,
    NOISE = 5,
};

/* The library, as in the Lua guide. All values have to be given. */
void cls(int color);
void pset(int x, int y, int color);
int pget(int x, int y);
void line(int x1, int y1, int x2, int y2, int color);
void rect(int x, int y, int width, int height, int color);
void rectfill(int x, int y, int width, int height, int color);
void circ(int x, int y, int radius, int color);
void circfill(int x, int y, int radius, int color);
void print(const char *text, int x, int y, int color, int size, int back);
void image(const struct image *image, int x, int y);
void layer(const struct layer *layer, int x, int y, int row);
int textwidth(const char *text, int size);
void spr(int picture, int x, int y, int flipx, int flipy, int row, int width, int height);
void map(int x, int y);
int mget(int x, int y);
void mset(int x, int y, int picture);
void loadmap(const struct map *map);
void camera(int x, int y);
void behind(int yes);
void strip(int line, int x, int y);
void pal(int color, int rgb);
int btn(int button, int player);
int btnp(int button, int player);
int hit(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2);
void sfx(int sound, int voice);
void tone(int voice, int note, int frames, int wave, fixed volume);
void music(int voice, const char *notes, int speed, int wave, fixed volume, int again);
void stop(int voice);
int playing(int voice);
fixed rnd(fixed limit);
fixed sin(fixed angle);
fixed cos(fixed angle);
fixed atan2(fixed y, fixed x);
fixed sqrt(fixed number);
const char *sub(const char *text, int first, int last);
void save(int slot, int number);
int load(int slot);
int frame(void);
fixed time(void);
void fail(const char *text);
void play(int game);

#endif
