// Optimization 2: dataflow + partitioning + unrolling

const int N = 64;

// Stage 1:
static void emit_borders(int in[N][N], int border_out[N][N]) {
#pragma HLS INLINE off

InitBorder:
    for (int i = 0; i < N; ++i) {
    #pragma HLS PIPELINE II=1
        for (int j = 0; j < N; ++j) {
        #pragma HLS UNROLL factor=2
            if (i == 0 || i == N-1 || j == 0 || j == N-1)
                border_out[i][j] = 0;
            else
                border_out[i][j] = 0;
        }
    }
}

// Stage 2:
static void compute_core(int in[N][N], int core_out[N][N], int a, int b) {
#pragma HLS INLINE off

RowCore:
    for (int i = 1; i < N-1; ++i) {
    ColCore:
        for (int j = 1; j < N-1; ++j) {
#pragma HLS PIPELINE II=1
#pragma HLS UNROLL factor=2
            int c = in[i][j];
            int n = in[i-1][j];
            int s = in[i+1][j];
            int w = in[i][j-1];
            int e = in[i][j+1];
            core_out[i][j] = a * c + b * (n + s + w + e);
        }
    }
}

// Stage 3:
static void sink_write(int core_out[N][N], int border_out[N][N], int out[N][N]) {
#pragma HLS INLINE off

RowSink:
    for (int i = 0; i < N; ++i) {
    ColSink:
        for (int j = 0; j < N; ++j) {
#pragma HLS PIPELINE II=1
            if (i == 0 || i == N-1 || j == 0 || j == N-1)
                out[i][j] = border_out[i][j];
            else
                out[i][j] = core_out[i][j];
        }
    }
}

void stencil_opt2(int in[N][N], int out[N][N], int a, int b) {
#pragma HLS INTERFACE ap_memory port=in
#pragma HLS INTERFACE ap_memory port=out
#pragma HLS INTERFACE ap_ctrl_hs port=return

#pragma HLS DATAFLOW

    static int border_out[N][N];
    static int core_out[N][N];

#pragma HLS ARRAY_PARTITION variable=border_out dim=2 factor=2 cyclic
#pragma HLS ARRAY_PARTITION variable=core_out   dim=2 factor=2 cyclic

    emit_borders(in, border_out);
    compute_core(in, core_out, a, b);
    sink_write(core_out, border_out, out);
}
