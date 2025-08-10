// mastermind.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define N 4
#define DMIN 1
#define DMAX 6
#define MAX_TRIES 12

static void gen_secret(int a[N]) {
    for (int i = 0; i < N; ++i) a[i] = (rand() % (DMAX - DMIN + 1)) + DMIN;
}

static int parse_guess(const char *s, int out[N]) {
    int tmp[N], k = 0;
    // allow "1234" or "1 2 3 4"
    for (int i = 0; s[i] && k < N; ++i) {
        if (isdigit((unsigned char)s[i])) {
            int d = s[i] - '0';
            if (d < DMIN || d > DMAX) return 0;
            tmp[k++] = d;
        }
    }
    if (k != N) return 0;
    for (int i = 0; i < N; ++i) out[i] = tmp[i];
    return 1;
}

static void score(const int secret[N], const int guess[N], int *bulls, int *cows) {
    int usedS[N] = {0}, usedG[N] = {0};
    *bulls = 0; *cows = 0;

    // exact matches
    for (int i = 0; i < N; ++i) {
        if (guess[i] == secret[i]) {
            (*bulls)++;
            usedS[i] = usedG[i] = 1;
        }
    }
    // counts for unmatched
    int cntS[DMAX + 1] = {0}, cntG[DMAX + 1] = {0};
    for (int i = 0; i < N; ++i) {
        if (!usedS[i]) cntS[secret[i]]++;
        if (!usedG[i]) cntG[guess[i]]++;
    }
    for (int d = DMIN; d <= DMAX; ++d) {
        *cows += (cntS[d] < cntG[d]) ? cntS[d] : cntG[d];
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    int secret[N]; gen_secret(secret);

    printf("Mastermind (digits %d-%d). Guess %d digits. %d tries.\n",
           DMIN, DMAX, N, MAX_TRIES);

    char buf[128];
    for (int t = 1; t <= MAX_TRIES; ++t) {
        printf("[%2d/%2d] Enter guess: ", t, MAX_TRIES);
        if (!fgets(buf, sizeof buf, stdin)) return 0;

        int g[N];
        if (!parse_guess(buf, g)) {
            puts("Invalid guess. Use digits 1-6.");
            t--; // don't count invalid input
            continue;
        }

        int bulls, cows; score(secret, g, &bulls, &cows);
        printf("  -> bulls: %d, cows: %d\n", bulls, cows);

        if (bulls == N) {
            puts("You cracked it!");
            return 0;
        }
    }

    printf("Out of tries. Secret was: ");
    for (int i = 0; i < N; ++i) printf("%d", secret[i]);
    puts("");
    return 0;
}
