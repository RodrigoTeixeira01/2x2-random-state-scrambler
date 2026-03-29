#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "helper.h"

void printMove(int move, int ammount) {
    printf("%c", "UFR"[move]);
    switch (ammount) {
        case 0: {
            printf("0");
        } break;
        case 2: {
            printf("2");
        } break;
        case 3: {
            printf("\'");
            break;
        }
    }
    printf(" ");
}

// initializes the cube (sets it to solved)
void init() {
    for (int i = 0; i < CUBE_SIZE; i++) {
        // 4 stickers per face; divide sticker idx by 4 to get the color of the face
        cube[i] = i >> 2;
    }
}

// 25 random moves to scramble the cube while printing the moves (does not check for repeated moves, scramble into solve is prefered)
void shuffle() {
    for (int i = 0; i < 25; i++) {
        int move = random() % 3;
        int ammount = random() % 3 + 1;
        printMove(move, ammount);
        while(ammount--)
        switch (move) {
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
    printf("\n");
}

void setup_moves(int idx) {
    switch (idx) {
        case 0: {
            // already set up
        } break;
        case 1: {
            f();
            f();
            u();
            f();
            f();
            u();
            u();
            u();
            f();
            f();
        } break;
        case 2: {
            f();
            f();
            r();
            r();
            f();
            f();
        } break;
        case 3: {
            u();
            f();
            f();
            u();
            u();
            u();
        } break;
        case 4: {
            r();
            r();
        } break;
        case 5: {
            r();
            r();
            u();
            f();
            f();
            u();
            u();
            u();
            r();
            r();
        } break;
    }
}

void swap(int idx) {
    setup_moves(idx);
    // U2 R' F R' F2 R U' R' F2 R2 U
    u();
    u();
    r();
    r();
    r();
    f();
    r();
    r();
    r();
    f();
    f();
    r();
    u();
    u();
    u();
    r();
    r();
    r();
    f();
    f();
    r();
    r();
    u();
    setup_moves(idx);
}

void scramble() {
    for (int i = 6; i; i--) {
        setup_moves(i);
        int ammount = random() % 3;
        while (ammount--) {
            // U R U2 F2 R' F' U F' U R'
            u();
            r();
            u();
            u();
            f();
            f();
            r();
            r();
            r();
            f();
            f();
            f();
            u();
            f();
            f();
            f();
            u();
            r();
            r();
            r();
        }
        setup_moves(i);
    }
    // print();
    for (int i = 6; i; i--) {
        swap(random() % i);
        swap(i);
    }
    // print();
}

// Should be a buffer big enough to fit the whole solution (+ null byte in the end) in clockwise quarter turn metric.
char solution[100];
int solutionSize = 0;

bool search_dr(int max_depth, char prev_move) {
    if (max_depth == 0) {
        return
        (cube[0] == white || cube[0] == yellow) &&
        (cube[1] == white || cube[1] == yellow) &&
        (cube[2] == white || cube[2] == yellow) &&
        (cube[3] == white || cube[3] == yellow) &&
        (cube[20] == white || cube[20] == yellow) &&
        (cube[21] == white || cube[21] == yellow) &&
        (cube[22] == white || cube[22] == yellow);
    }
    for (int moveIdx = 0; moveIdx < 3; moveIdx++) {
        // the compiler probabilly will loop unroll this anyway so performance shouldn't be an issue.
        
        if (moveIdx == prev_move) {
            continue;
        }
        for (int ammount = 0; ammount < 3; ammount++) {
            solution[solutionSize++] = moveIdx;
            move(moveIdx);
            if (search_dr(max_depth - 1, moveIdx)) {
                return true;
            }
        }
        move(moveIdx);
        solutionSize -= 3;
    }

    return false;
}

bool search(int max_depth, char prev_move) {
    if (max_depth == 0) {
        for (int i = 0; i < CUBE_SIZE; i++) {
            if (cube[i] != i >> 2) {
                return false;
            }
        }
        return true;
    }
    for (int moveIdx = 0; moveIdx < 3; moveIdx++) {
        // the compiler probabilly will loop unroll this anyway so performance shouldn't be an issue.
        
        if (moveIdx == prev_move) {
            continue;
        }
        for (int ammount = 0; ammount < 3; ammount++) {
            solution[solutionSize++] = moveIdx;
            move(moveIdx);
#ifdef TWO_PHASE
            if (ammount == 1 || moveIdx == 0) // only search double turns on F and R
#endif
            if (search(max_depth - 1, moveIdx)) {
                return true;
            }
        }
        move(moveIdx);
        solutionSize -= 3;
    }

    return false;
}

void solve() {
    // 2-phase algorithm (orientation -> permuation) for now.
    bool done = false;
#ifdef TWO_PHASE
    for (int depth = 0; !done; depth++) {
        done = search_dr(depth, -1);
    }

    done = false;
#endif
    for (int depth = 0; !done; depth++) {
        done = search(depth, -1);
    }

    int runType = -1;
    int runLength = 0;
    for (int i = 0; i < solutionSize; i++) {
        if (solution[i] == runType) {
            runLength++;
        } else {
            printMove(runType, runLength & 3);
            runLength = 1;
            runType = solution[i];
        }
    }
    printMove(runType, runLength & 3);
    printf("\n");
}

int main(int argc, char **argv) {

    seed = time(NULL);

    init();
    scramble();

    solve();

    return 0;
}