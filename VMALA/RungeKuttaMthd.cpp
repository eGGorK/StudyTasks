#include<iostream>
#include<cmath>
double f(double x, double y) {
    return y; 
}
void rungeKutta(double x0, double y0, double interval, int n) {
    double h = interval / n;
    
    double x = x0;
    double y = y0;
    
    std::cout << "Точки (x, y1) и (x, y2):" << std::endl;
    std::cout << "(" << x << ", " << y << "), ";
    
    for (int i = 1; i <= n; i++) {
        double k1 = h * f(x, y);
        double k2 = h * f(x + h/2, y + k1/2);
        double k3 = h * f(x + h/2, y + k2/2);
        double k4 = h * f(x + h, y + k3);
        
        y = y + (k1 + 2*k2 + 2*k3 + k4) / 6;
        x = x + h;
        
        std::cout << "(" << x << ", " << y << "), ";
        std::cout << "(" << x << ", " << std::exp(x) << ")" << std::endl;
    }
}
int main() {
    double x0 = 0; 
    double y0 = 1; 
    
    double interval = 1; 
    int n = 10;
    
    rungeKutta(x0, y0, interval, n);
    
    return 0;
}