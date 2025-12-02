#include <iostream>
#include <cmath>
double f(double x, double y) {
    return x + y;
}
void eulerMethod(double x0, double y0, double interval, int n) {
    double h = interval / n;
    
    double x = x0;
    double y = y0;
    
    double y_exact = y0;
    
    double max_relative_error = 0;
    
    std::cout << "x\ty (numerical)\ty (exact)\trelative error\n";
    
    for (int i = 0; i <= n; i++) {
        double y_numerical = y;
        
        double relative_error = std::abs((y_exact - y_numerical) / y_exact);
        max_relative_error = std::max(max_relative_error, relative_error);
        
        std::cout << x << "\t" << y_numerical << "\t" << y_exact << "\t" << relative_error << "\n";
        
        y = y + h * f(x, y);
        
        x = x + h;
        y_exact = y0 * std::exp(x - x0) - x - 1;
    }
    
    std::cout << "Max relative error: " << max_relative_error << "\n";
}
int main() {
    double x0 = 0;
    double y0 = 1;
    double interval = 1; 
    int n = 10;
    
    eulerMethod(x0, y0, interval, n);
    
    return 0;
}