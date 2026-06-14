// 游程测试：返回z统计量，服从标准正态分布
double runs_test(int *data, int n) {
    int runs = 1;
    for (int i = 1; i < n; i++) {
        if (data[i] != data[i-1]) {
            runs++;
        }
    }
    
    double expected_runs = (2.0 * n - 1.0) / 3.0;
    double variance = (16.0 * n - 29.0) / 90.0;
    double z = (runs - expected_runs) / sqrt(variance);
    
    return z;
}