// Optimization 1: line buffers + pipelined inner loop

const int N = 64;

void stencil_opt1(int in[N][N], int out[N][N], int a, int b) {
#pragma HLS INTERFACE ap_memory port=in
#pragma HLS INTERFACE ap_memory port=out
#pragma HLS INTERFACE ap_ctrl_hs port=return

BorderRows:
    for (int j = 0; j < N; ++j) {
#pragma HLS PIPELINE II=1
        out[0][j]     = 0;
        out[N-1][j]   = 0;
    }

BorderCols:
    for (int i = 1; i < N-1; ++i) {
#pragma HLS PIPELINE II=1
        out[i][0]     = 0;
        out[i][N-1]   = 0;
    }

    int row_above[N];
    int row_below[N];

Row:
    for (int i = 1; i < N-1; ++i) {

    Preload:
        for (int j = 0; j < N; ++j) {
#pragma HLS PIPELINE II=1
            row_above[j] = in[i-1][j];
            row_below[j] = in[i+1][j];
        }

        int w = in[i][0];
        int c = in[i][1];

    Col:
        for (int j = 1; j < N-1; ++j) {
#pragma HLS PIPELINE II=1
            int e = in[i][j+1];
            int n = row_above[j];
            int s = row_below[j];

            int result = a * c + b * (n + s + w + e);
            out[i][j] = result;

            w = c;
            c = e;
        }
    }
}
