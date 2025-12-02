#include <iostream>
#include <cmath>
#include <vector>


using namespace std;

double f(double x, double y)
{
    return pow(x,2)*0.1 + x + 0.2*pow(y,2) - 0.3; // функция f(x)
}

double f1(double x, double y)
{
    return pow(x,2)*0.1 + y - 0.1*x*y - 0.7; // функция f(x)
}

//частные производные 

double FJx(double x, double y)
{
    return 2*x*0.1 + 1; // функция f(x)
}

double FJ1x(double x, double y)
{
    return 2*0.1*x - 0.1*y; // функция f(x)
}

double FJy(double x, double y)
{
    return 0.2*y*2; // функция f(x)
}

double FJ1y(double x, double y)
{
    return 1- 0.1*x; // функция f(x)
}

double DetJ(double x, double y){
    return FJx(x, y)*FJ1y(x, y) - FJ1x(x, y)*FJy(x, y);
}

// Метод Ньютона для решения системы нелинейных уравнений
    
void NewtonMethod(double x0, double y0, double eps) {
    double x1 = x0;
    double y1 = y0;
    double x2 = x1 - (FJ1y(x1,y1)*f(x1,y1) - FJy(x1,y1)*f1(x1,y1))/DetJ(x1,y1);
    double y2 = y1 - (FJx(x1,y1)*f1(x1,y1) - FJ1x(x1,y1)*f(x1,y1))/DetJ(x1,y1);
    int iter = 1;
    if (DetJ!=0)
    {
    while (sqrt(pow(x2-x1, 2) + pow(y2-y1, 2)) > eps)
    {
        x1 = x2;
        y1 = y2;
        x2 = x1 - (FJ1y(x1,y1)*f(x1,y1) - FJy(x1,y1)*f1(x1,y1))/DetJ(x1,y1);
        y2 = y1 - (FJx(x1,y1)*f1(x1,y1) - FJ1x(x1,y1)*f(x1,y1))/DetJ(x1,y1);
        iter ++;
    }
    cout << "Решение системы: x = " << x2 << ", y = " << y2 << endl;
    cout << "Итерации: " << iter << endl;
}
    else
    cout << "ошибка " << endl;
}

// Метод простой итерации
double phi1(double x, double y)
{
    return 0.3 - 0.1 * x*x - 0.2 * y*y;
}
double phi2(double x, double y)
{
    return 0.7 - 0.2 * x*x + 0.1 * x*y;    
}
void simpleIteration(double x0, double y0, double eps)
{
    
    double x1 = x0;
    double y1 = y0;
    double x2 = phi1(x1, y1);
    double y2 = phi2(x1, y1);
    int iter = 1;
    while (sqrt(pow(x2-x1, 2) + pow(y2-y1,2)) > eps)
    {
        x1=x2;
        y1=y2;
        x2=phi1(x1, y1);
        y2=phi2(x1,y1);
        iter ++;
    }
    
    cout << "Приближенное значение (x, y): " << "(" << x2 << ", " << y2 << ")" << endl;
    cout << "Количество итераций: " << iter << endl;
}



int main()
{
    double x0 = 0.25;
    double y0 = 0.75;
    double eps = 0.0001;
    NewtonMethod(x0, y0, eps);
    simpleIteration(x0, y0, eps);
    return 0;
}