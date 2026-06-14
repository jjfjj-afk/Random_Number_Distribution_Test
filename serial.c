// 序列测试：检验连续两个数的联合分布，返回卡方值，自由度N^2-1
double serial_test(int *data, int n, int N) {
    int **count = (int **)malloc(N * sizeof(int *));
    for (int i = 0; i < N; i++) {
        count[i] = (int *)calloc(N, sizeof(int));
    }
    
    for (int i = 0; i < n-1; i++) {
        count[data[i]][data[i+1]]++;
    }
    
    double expected = (double)(n-1) / (N * N);
    double chi_square = 0.0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            double diff = count[i][j] - expected;
            chi_square += diff * diff / expected;
        }
    }
    
    for (int i = 0; i < N; i++) {
        free(count[i]);
    }
    free(count);
    return chi_square;
}