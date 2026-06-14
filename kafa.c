double frequency_test(int *data, int n, int N) {
    int *count = (int *)calloc(N, sizeof(int));
    for (int i = 0; i < n; i++) {
        count[data[i]]++;
    }
    
    double expected = (double)n / N;
    double chi_square = 0.0;
    for (int i = 0; i < N; i++) {
        double diff = count[i] - expected;
        chi_square += diff * diff / expected;
    }
    
    free(count);
    return chi_square;
}