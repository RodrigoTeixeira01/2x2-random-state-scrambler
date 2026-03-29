typedef unsigned char bool;

#define true ((bool) 1)
#define false ((bool) 0)

typedef enum {
    white,
    orange,
    green,
    red,
    blue,
    yellow,
} Color;

unsigned int seed;
unsigned int random() {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    return seed ^= seed << 5;
}

// ammount of stickers in the cube
#define CUBE_SIZE 24

Color cube[24];
const char colorName [] = {'w', 'o', 'g', 'r', 'b', 'y'};

// prints the current state of the cube sticker by sticker.
void print() {
    for (int i = 0; i < CUBE_SIZE; i++) {
        printf("%c ", colorName[cube[i]]);
        if ((i & 3) == 3) {
            printf(" ");
        }
    }
    printf("\n");
}

void u() {
    Color temp = cube[0];
    cube[0] = cube[3];
    cube[3] = cube[2];
    cube[2] = cube[1];
    cube[1] = temp;

    temp = cube[4];
    cube[4] = cube[8];
    cube[8] = cube[12];
    cube[12] = cube[16];
    cube[16] = temp;

    temp = cube[5];
    cube[5] = cube[9];
    cube[9] = cube[13];
    cube[13] = cube[17];
    cube[17] = temp;
}

void f() {
    Color temp = cube[8];
    cube[8] = cube[11];
    cube[11] = cube[10];
    cube[10] = cube[9];
    cube[9] = temp;

    temp = cube[2];
    cube[2] = cube[5];
    cube[5] = cube[20];
    cube[20] = cube[15];
    cube[15] = temp;

    temp = cube[3];
    cube[3] = cube[6];
    cube[6] = cube[21];
    cube[21] = cube[12];
    cube[12] = temp;
}

void r() {
    Color temp = cube[12];
    cube[12] = cube[15];
    cube[15] = cube[14];
    cube[14] = cube[13];
    cube[13] = temp;

    temp = cube[1];
    cube[1] = cube[9];
    cube[9] = cube[21];
    cube[21] = cube[19];
    cube[19] = temp;

    temp = cube[2];
    cube[2] = cube[10];
    cube[10] = cube[22];
    cube[22] = cube[16];
    cube[16] = temp;
}

void move(int moveIdx) {
    switch (moveIdx) {
        case 0: {
            u();
        } break;
        case 1: {
            f();
        } break;
        case 2: {
            r();
        } break;
    }
}