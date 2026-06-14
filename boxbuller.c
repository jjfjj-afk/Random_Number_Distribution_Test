// 生成标准正态分布N(0,1)的随机数
double box_muller() {
    static double spare;
    static int has_spare = 0;
    
    if (has_spare) {
        has_spare = 0;
        return spare;
    }
    
    double u1, u2;
    do {
        u1 = (double)rand() / RAND_MAX;
        u2 = (double)rand() / RAND_MAX;
    } while (u1 <= 1e-10); // 避免u1为0导致log(0)
    
    double r = sqrt(-2.0 * log(u1));
    double theta = 2.0 * M_PI * u2;
    
    spare = r * sin(theta);
    has_spare = 1;
    
    return r * cos(theta);
}

// 生成均值为mu，标准差为sigma的正态分布随机数
double normal_rand(double mu, double sigma) {
    return mu + sigma * box_muller();
}

// 生成[0, N-1]之间近似正态分布的随机整数
int normal_int_rand(int N, double mu, double sigma) {
    double r;
    do {
        r = normal_rand(mu, sigma);
    } while (r < 0 || r >= N);
    
    return (int)round(r);
}