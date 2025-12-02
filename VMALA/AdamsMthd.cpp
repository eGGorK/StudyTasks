#include <iostream>
#include <cmath>
#include <vector>

double f(double x, double y) {
    return x * y;
}

std::vector<double> adamsMethod(double x0, double y0, double interval, int n) {
    std::vector<double> x(n+1);
    std::vector<double> y(n+1);
    
    double h = interval / n;
    
    x[0] = x0;
    y[0] = y0;
    
    for (int i = 0; i < n; i++) {
        double k1 = f(x[i], y[i]);
        double k2 = f(x[i] + h/2, y[i] + h/2 * k1);
        double k3 = f(x[i] + h/2, y[i] + h/2 * k2);
        double k4 = f(x[i] + h, y[i] + h * k3);
        
        y[i+1] = y[i] + h/6 * (k1 + 2*k2 + 2*k3 + k4);
        x[i+1] = x[i] + h;
    }
    
    for (int i = 3; i <= n; i++) {
        y[i] = y[i-1] + h/24 * (55*f(x[i-1], y[i-1]) - 59*f(x[i-2], y[i-2]) + 37*f(x[i-3], y[i-3]) - 9*f(x[i-4], y[i-4]));
    }
    
    return y;
}


int main() {
    double x0 = 0;
    double y0 = 1;
    double interval = 1; 
    int n = 10;
    
    std::vector<double> yValues = adamsMethod(x0, y0, interval, n);
    
    for (int i = 0; i <= n; i++) {
        std::cout << "y(" << x0 + i*(interval/n) << ") = " << yValues[i] << std::endl;
    }
    
    return 0;
}