#include <cmath>
 #include <iostream>
using namespace std;
 
int sign(double arg)
{
    if(arg > 0) return 1;
    if(arg == 0) return 0;
    if(arg < 0) return -1;
}
 
const int n = 5;
 
int main()
{
  
    double A[3][3] = {0}; // Матрица, для которой будет определён спектр
    double B[3][3] = {0}; // Вспомогательная матрица
    double H[3][3] = {0}; // Матрица Хаусхолдера
    double Q[3][3] = {0}; // Матрица Q разложения
    double V[3]    = {0}; // Вектор V
    double Num     =   0; // Скалярное произведение вектора самого на себя
    // Заполнение матриц
    for(int i = 0; i < 3; i++)
    {
        Q[i][i] = 1;
        H[i][i] = 1;
    }
    cout << "Введите матрицу A 3x3:" << endl;
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            cout << "a[" << i+1 << "][" << j+1 << "] = "; cin >> A[i][j]; 
        }
    }
    cout << "A 3x3:" << endl;
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            cout << A[i][j];
            if(j != 2) cout << " ";
            else cout << endl;
        }
    }
    double eps;
    double a, b;
    cout << "Введите точность:"; cin >> eps;
    bool ex = true;
    // Вход в цикл
    while(ex)
    {
        // первая итерация разложения
        // нахождение вектора V
        V[0] = A[0][0]+sign(A[0][0])*pow(A[0][0]*A[0][0]+A[1][0]*A[1][0]+A[2][0]*A[2][0],0.5);
        V[1] = A[1][0];
        V[2] = A[2][0];
        // квадрат евклидовой нормы V
        Num = V[0]*V[0] + V[1]*V[1] + V[2]*V[2];
        // получение матрицы Хаусхолдера
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                H[i][j] -= 2*V[i]*V[j]/Num;
                Q[i][j] = H[i][j];
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                for(int k = 0; k < 3; k++)
                {
                    B[i][j] += H[i][k]*A[k][j];
                }
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                A[i][j] = B[i][j];
                B[i][j] = 0;
                if(i != j) H[i][j] = 0;
                else H[i][j] = 1;
            }
        }
        // вторая итерация разложения
        V[1] = A[1][1]+sign(A[1][1])*pow(A[1][1]*A[1][1]+A[2][1]*A[2][1], 0.5);
        V[0] = 0;
        V[2] = A[2][1];
        Num = V[1]*V[1] + V[2]*V[2];
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                H[i][j] -= 2*V[i]*V[j]/Num;
                B[i][j] = Q[i][j]; // сохраняем в B первоначальное значение Q
                Q[i][j] = 0;
            }
        }
        // получение Q (завершающий этап)
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                for(int k = 0; k < 3; k++)
                {
                    Q[i][j] += B[i][k]*H[k][j];
                }
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                B[i][j] = 0;
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                for(int k = 0; k < 3; k++)
                {
                    B[i][j] += H[i][k]*A[k][j];
                }
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                A[i][j] = B[i][j];
                B[i][j] = 0;
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                for(int k = 0; k < 3; k++)
                {
                    B[i][j] += A[i][k]*Q[k][j];
                }
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                A[i][j] = B[i][j];
                B[i][j] = 0;
            }
        }
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                if(i != j) H[i][j] = 0;
                else H[i][j] = 1;
            }
        }
        a = pow(A[1][0]*A[1][0]+A[2][0]*A[2][0], 0.5);
        b = fabs(A[2][1]);
        if(a < eps && b < eps) ex = false;
        else ex = true;
    }
    cout << "Собственные значения:";
    cout << " L[1] = " << A[0][0] << "; L[2] = " << A[1][1] << "; L[3] = " << A[2][2] << endl;
    cout << "a = " << a << endl; cout << "b = " << b << endl;
    system("pause");
    return 0;
}