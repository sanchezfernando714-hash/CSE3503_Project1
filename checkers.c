#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

typedef uint64_t U64;

typedef struct {
    U64 p1;   // Player 1 pieces
    U64 p2;   // Player 2 piece
    int turn; // 1 or 2
} GameState;

static inline bool occ_at(const GameState* g, int sq) {
    return ((g->p1 | g->p2) >> sq) & 1ULL;
}

static inline bool own_at(const GameState* g, int sq) {
    U64 own = (g->turn == 1) ? g->p1 : g->p2;
    return (own >> sq) & 1ULL;
}

static inline bool inside(int sq) {
    return sq >= 0 && sq < 64;
}

static int square_index(char file, char rank) {
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') return -1;
    int f = file - 'a';
    int r = rank - '1';
    return r * 8 + f;
}

static bool parse_move(const char* s, int* from, int* to) {
    char a=0,b=0,c=0,d=0; int n=0;
    for (int i=0; s[i]; ++i) if (!isspace((unsigned char)s[i])) {
        if (n==0) a = tolower(s[i]);
        else if (n==1) b = s[i];
        else if (n==2) c = tolower(s[i]);
        else if (n==3) d = s[i];
        ++n;
    }
    if (n != 4) return false;
    int f = square_index(a,b), t = square_index(c,d);
    if (f < 0 || t < 0) return false;
    *from = f; *to = t; return true;
}

static void print_board(const GameState* g) {
    printf("\n    a   b   c   d   e   f   g   h\n");
    printf("  +---+---+---+---+---+---+---+---+\n");
    for (int r = 7; r >= 0; --r) {
        printf("%d |", r + 1);
        for (int f = 0; f < 8; ++f) {
            int i = r * 8 + f;
            char c = ' ';
            if ((g->p1 >> i) & 1ULL) c = 'r';
            else if ((g->p2 >> i) & 1ULL) c = 'b';
            printf(" %c |", c);
        }
        printf(" %d\n", r + 1);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }
    printf("    a   b   c   d   e   f   g   h\n");
    printf("Turn: Player %d\n", g->turn);
}

static GameState start_position(void) {
    GameState g = {0};
    for (int i = 0; i < 64; ++i) {
        int f = i % 8, r = i / 8;
        if (((f + r) % 2) == 0) {
            if (r <= 2) g.p1 |= (1ULL << i);
            if (r >= 5) g.p2 |= (1ULL << i);
        }
    }
    g.turn = 1;
    return g;
}

static bool apply_simple_move(GameState* g, int from, int to) {
    if (!inside(from) || !inside(to)) return false;
    if (!own_at(g, from)) return false;
    if (occ_at(g, to)) return false;

    int df = (to % 8) - (from % 8);
    int dr = (to / 8) - (from / 8);
    if (!(df == 1 || df == -1)) return false;

    if (g->turn == 1) {
        if (dr != 1) return false;
        g->p1 &= ~(1ULL << from);
        g->p1 |=  (1ULL << to);
    } else {
        if (dr != -1) return false;
        g->p2 &= ~(1ULL << from);
        g->p2 |=  (1ULL << to);
    }
    g->turn = 3 - g->turn;
    return true;
}

static int winner(const GameState* g) {
    bool p1_alive = g->p1 != 0ULL;
    bool p2_alive = g->p2 != 0ULL;
    if (p1_alive && p2_alive) return 0;
    if (p1_alive) return 1;
    if (p2_alive) return 2;
    return -1;
}

int main(void) {
    GameState g = start_position();
    char line[64];

    printf("Bitboard Checkers\n");
    printf("Input: e3 f4   (from to). No captures, no kings. 'quit' to exit.\n");

    while (1) {
        print_board(&g);
        int w = winner(&g);
        if (w == 1 || w == 2) { printf("Player %d wins.\n", w); break; }

        printf("Player %d > ", g.turn);
        if (!fgets(line, sizeof line, stdin)) break;
        if (strncmp(line, "quit", 4) == 0) break;

        int from, to;
        if (!parse_move(line, &from, &to)) {
            printf("Format: e3 f4\n");
            continue;
        }
        if (!apply_simple_move(&g, from, to)) {
            printf("Illegal move.\n");
        }
    }
    return 0;
}
