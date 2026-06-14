// 蒙特卡罗法求π
double monte_carlo_pi(int iterations) {
    int inside_circle = 0;
    
    for (int i = 0; i < iterations; i++) {
        // 生成[0, 10)之间的浮点数
        double x = (rand() % 10000) / 1000.0;
        double y = (rand() % 10000) / 1000.0;
        
        // 计算到原点的距离平方
        double distance_sq = x*x + y*y;
        
        if (distance_sq <= 100.0) { // 半径为10的圆
            inside_circle++;
        }
    }
    
    // π = 4 * (圆内点数 / 总点数)
    return 4.0 * inside_circle / iterations;
}