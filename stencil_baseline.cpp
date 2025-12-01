// Simple 2-D 5-point stencil, baseline version (no special optimizations)

const int N = 64;

void stencil_baseline(int in[N][N], int out[N][N], int a, int b) {
#pragma HLS INTERFACE ap_memory port=in
#pragma HLS INTERFACE ap_memory port=out
#pragma HLS INTERFACE ap_ctrl_hs port=return

RowLoop:
    for (int i = 0; i < N; ++i) {
    ColLoop:
        for (int j = 0; j < N; ++j) {
            if (i == 0 || i == N-1 || j == 0 || j == N-1) {
                out[i][j] = 0;
            } else {
                int c = in[i][j];
                int n = in[i-1][j];
                int s = in[i+1][j];
                int w = in[i][j-1];
                int e = in[i][j+1];
                out[i][j] = a * c + b * (n + s + w + e);
            }
        }
    }
}
