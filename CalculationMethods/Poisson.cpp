#include <iostream>
#include <vector>
#include <cmath>
#include <omp.h>
#include <chrono>
#include <numeric>
#include <fstream>

auto start = std::chrono::high_resolution_clock::now();
const int N = 201;
const int MAX_ITER = 10000000;
const double epsilon = 1e-4;
const double h = 0.005;
const double h2_inv = 1.0 / (h * h);
const int n = N - 2;
const int size = (N-2)*(N-2);

void Au(const std::vector<double>& u, std::vector<double>& z) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int idx = i * n + j;
            double val = 3.8 * u[idx];
            if (i > 0)     val -= 0.9 * u[idx - n];
            if (i < n-1)  val -= 0.9 * u[idx + n];
            if (j > 0)     val -= u[idx - 1];
            if (j < n-1)   val -= u[idx + 1];
            z[idx] = val * h2_inv;
        }
    }
}

double lusternik_max() {
    std::vector<double> x_cur(size, 1.0/size);
    std::vector<double> x_new(size);
    double lambda_max = 0.0;
    double norm;
    for (int iter = 0; iter < MAX_ITER; ++iter) {
        Au(x_cur, x_new);
        
        norm = 0.0;
        #pragma omp parallel for reduction(+:norm)
        for (int i = 0; i < size; ++i) {
            norm += std::abs(x_new[i]);
        }
        
        if (std::abs((norm - lambda_max)/lambda_max) < epsilon && iter > 0) 
            break;
        
        lambda_max = norm;
        
        #pragma omp parallel for
        for (int i = 0; i < size; ++i) {
            x_cur[i] = x_new[i] / norm;
        }
    }
    return lambda_max;
}


double lusternik_min() {
    const double A1 = 7.6 * h2_inv;
    std::vector<double> x_cur(size, 1.0);
    std::vector<double> x_new(size);
    double lambda_min = 0.0;
    std::vector<double> au(size);
    // Нормализация начального вектора
    double norm = 0.0;
    #pragma omp parallel for reduction(+:norm)
    for (int i = 0; i < size; ++i) {
        norm += x_cur[i] * x_cur[i];
    }
    norm = std::sqrt(norm);
    #pragma omp parallel for
    for (int i = 0; i < size; ++i) {
        x_cur[i] /= norm;
    }

    for (int iter = 0; iter < MAX_ITER; ++iter) {
        // Вычисление A1*x_cur - Au(x_cur)
        #pragma omp parallel for
        for (int i = 0; i < size; ++i) {
            x_new[i] = A1 * x_cur[i];
        }
        
        Au(x_cur, au);
        #pragma omp parallel for
        for (int i = 0; i < size; ++i) {
            x_new[i] -= au[i];
        }
        
        // Вычисление нормы
        norm = 0.0;
        #pragma omp parallel for reduction(+:norm)
        for (int i = 0; i < size; ++i) {
            norm += x_new[i] * x_new[i];
        }
        norm = std::sqrt(norm);
        
        double lambda_new = A1 - norm;
        if (std::abs((lambda_new - lambda_min)/lambda_min) < epsilon && iter > 0)
            break;
        
        lambda_min = lambda_new;
        
        // Нормализация
        #pragma omp parallel for
        for (int i = 0; i < size; ++i) {
            x_cur[i] = x_new[i] / norm;
        }
    }
    return lambda_min;
}


// Скалярное произведение
double dot(const std::vector<double>& a, const std::vector<double>& b) {
    double result = 0.0;
    #pragma omp parallel for reduction(+:result)
    for (size_t i = 0; i < a.size(); ++i) {
        result += a[i] * b[i];
    }
    return result;
}

// Метод минимальных невязок
std::vector<double> minimal_residual(const std::vector<double> f) {
    std::vector<double> z(size, 0.0);    // Решение
    std::vector<double> r(f);            // Невязка
    std::vector<double> Ar(size, 0.0);  
    std::vector<double> Az(size, 0.0);   

    double norm_f_sq = dot(f, f);
    double residual_norm_sq = dot(r, r);
    double tau;

    for (int iter = 0; iter < MAX_ITER && std::sqrt(residual_norm_sq / norm_f_sq) > epsilon; ++iter) {
        Au(r, Ar);
        tau = dot(r, Ar) / dot(Ar, Ar);

        #pragma omp parallel for
        for (int i = 0; i < size; ++i) {
            z[i] += tau * r[i];
            Az[i] += tau * Ar[i];
            r[i] = f[i] - Az[i];
        }
        

        residual_norm_sq = dot(r, r);
    }

    std::cout << "Относительная невязка: " << std::sqrt(residual_norm_sq / norm_f_sq) << std::endl;

    return z;
}



int main() {

    
    // const double sin_max = std::sin((n) * M_PI / (2.0 * (n + 1)));
    // const double sin_min = std::sin(M_PI / (2.0 * (n + 1)));
    
    // std::cout << "Макс. собственное значение: " << lusternik_max() << std::endl;
    // std::cout << "Теоретический максимум:     " << (4.0*(1.9)*sin_max*sin_max)*h2_inv << std::endl;
    
    // std::cout << "Мин. собственное значение:  " << lusternik_min() << std::endl;
    // std::cout << "Теоретический минимум:      " << (4.0*(1.9)*sin_min*sin_min)*h2_inv << std::endl;

    

    std::vector<double> f(size, 0.0);
    for (int l = 0; l < n; ++l) {
        double y = (l+1) * h;
        double y2 = 2 * y;
        for (int k = 0; k < n; ++k) {
            int idx = l * n + k;
            double x = (k+1) * h;
            double x2 = x * x;
            double arg = y2 + x2;
            if (k == 0) {
                f[idx] = -1.8 * std::cos(y2) + 4 * std::sin(y2) + 0.9 * h2_inv * std::sin(y2);
            } else if (k == n - 1) {
                f[idx] = -1.8 * std::cos(arg) + 3.6 * x2 * std::sin(arg) + 4 * std::sin(arg) + 0.9 * h2_inv * std::sin(y2 + 1);
            } else {
                f[idx] = -1.8 * std::cos(arg) + 3.6 * x2 * std::sin(arg) + 4 * std::sin(arg);
            }
            if (l == 0)     f[idx] += h2_inv * std::sin(x2);
            if (l == n - 1) f[idx] += h2_inv * std::sin(x2 + 2);
        }
    }


    std::vector<double> u(size);
    u = minimal_residual(f);
    std::ofstream fout("u.txt");
    fout << N << '\n';
    for (double val : u) {
        fout << val << " ";
    }
    fout.close();
    
    

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Время выполнения: " << elapsed.count() << " сек" << std::endl;
    
    return 0;
}