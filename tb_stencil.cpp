
#include <stdio.h>
#include <stdlib.h>

const int N = 64;

void stencil_baseline(int in[N][N], int out[N][N], int a, int b);
void stencil_opt1   (int in[N][N], int out[N][N], int a, int b);
void stencil_opt2   (int in[N][N], int out[N][N], int a, int b);

int main() {
    int in[N][N];
    int out_base[N][N];
    int out_opt1[N][N];
    int out_opt2[N][N];

    int a = 2;
    int b = 1;

InputInit:
    for (int i = 0; i < N; ++i) {
    ColInit:
        for (int j = 0; j < N; ++j) {
            in[i][j] = (i * 17 + j * 7) & 0xFF;
        }
    }

    stencil_baseline(in, out_base, a, b);
    stencil_opt1   (in, out_opt1, a, b);
    stencil_opt2   (in, out_opt2, a, b);

    int errors_opt1 = 0;
    int errors_opt2 = 0;

Compare:
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (out_opt1[i][j] != out_base[i][j]) {
                ++errors_opt1;
            }
            if (out_opt2[i][j] != out_base[i][j]) {
                ++errors_opt2;
            }
        }
    }

    printf("Stencil test finished.\n");
    printf("  Opt1 vs baseline mismatches: %d\n", errors_opt1);
    printf("  Opt2 vs baseline mismatches: %d\n", errors_opt2);

    if (errors_opt1 == 0 && errors_opt2 == 0) {
        printf("RESULT: PASS (opt1 and opt2 match baseline)\n");
        return 0;
    } else {
        printf("RESULT: FAIL\n");
        return 1;
    }
}
