// 间隔测试：返回卡方值，自由度max_gap
double gap_test(int *data, int n, int N, int max_gap) {
    int *last_pos = (int *)malloc(N * sizeof(int));
    int *gap_count = (int *)calloc(max_gap + 1, sizeof(int));
    
    for (int i = 0; i < N; i++) {
        last_pos[i] = -1;
    }
    
    for (int i = 0; i < n; i++) {
        int num = data[i];
        if (last_pos[num] != -1) {
            int gap = i - last_pos[num] - 1;
            if (gap < max_gap) {
                gap_count[gap]++;
            } else {
                gap_count[max_gap]++;
            }
        }
        last_pos[num] = i;
    }
    
    // 计算期望：对于均匀分布，间隔长度为k的概率为(1/N)*(1-1/N)^k
    double total_gaps = n - N; // 总间隔数
    double chi_square = 0.0;
    double p = 1.0 / N;
    
    for (int k = 0; k < max_gap; k++) {
        double expected = total_gaps * p * pow(1 - p, k);
        double diff = gap_count[k] - expected;
        chi_square += diff * diff / expected;
    }
    
    // 处理大于等于max_gap的间隔
    double expected_ge_max = total_gaps * pow(1 - p, max_gap);
    double diff_ge_max = gap_count[max_gap] - expected_ge_max;
    chi_square += diff_ge_max * diff_ge_max / expected_ge_max;
    
    free(last_pos);
    free(gap_count);
    return chi_square;
}