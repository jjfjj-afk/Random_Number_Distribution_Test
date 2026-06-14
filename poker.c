// 扑克测试：m为每组元素个数，返回卡方值，自由度N^m-1
double poker_test(int *data, int n, int N, int m) {
    int num_groups = n / m;
    int *count = (int *)calloc(pow(N, m), sizeof(int));
    
    for (int i = 0; i < num_groups; i++) {
        int group_value = 0;
        for (int j = 0; j < m; j++) {
            group_value = group_value * N + data[i*m + j];
        }
        count[group_value]++;
    }
    
    double expected = (double)num_groups / pow(N, m);
    double chi_square = 0.0;
    for (int i = 0; i < pow(N, m); i++) {
        double diff = count[i] - expected;
        chi_square += diff * diff / expected;
    }
    
    free(count);
    return chi_square;
}