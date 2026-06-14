// 生成[0, N-1]之间无偏均匀分布的随机整数
int unbiased_rand(int N) {
    if (N <= 0) return 0;
    if (N == 1) return 0;
    
    // 计算最大的不超过RAND_MAX的N的倍数
    int max_valid = RAND_MAX - (RAND_MAX + 1) % N;
    int r;
    
    // 拒绝采样：如果生成的数超过max_valid，重新生成
    do {
        r = rand();
    } while (r > max_valid);
    
    return r % N;
}