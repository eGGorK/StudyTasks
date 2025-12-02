#include <iostream>
using namespace std;

double* gauss(double** a, double* y, int n) {

	int k = 0, indx;
	const double eps = 0.00001;
	double* x;
	double max;
	x = new double[n];

	while (k < n) {
		max = abs(a[k][k]);
		indx = k;
		for (int i = k + 1; i < n; i++) {
			if (abs(a[i][k]) > max) {
				max = abs(a[i][k]);
				indx = i;
			}
		}
		if (max < eps) {
			cout << "нулевой столбец " << indx;
			return 0;
		}
		
		
		for (int j = 0; j < n; j++) {
			double temp = a[k][j];
			a[k][j] = a[indx][j];
			a[indx][j] = temp;
		}
		double temp = y[k];
		y[k] = y[indx];
		y[indx] = temp;

		for (int i = k; i < n; i++) {
			double temp = a[i][k];
			if (abs(temp) < eps) continue;
			for (int j = 0; j < n; j++) {
				a[i][j] = a[i][j] / temp;
			}
			y[i] = y[i] / temp;
			if (i == k) continue;
			for (int j = 0; j < n; j++)
				a[i][j] = a[i][j] - a[k][j];
			y[i] = y[i] - y[k];
		}
		k++;
	}
	for (k = n - 1; k >= 0; k--)
	{
		x[k] = y[k];
		for (int i = 0; i < k; i++)	
			y[i] = y[i] - a[i][k] * x[k];
	}
	return x;
}

void sysout(double** a, double* y, int n)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			cout << a[i][j] << "*x" << j;
			if (j < n - 1)
				cout << " + ";
		}
		cout << " = " << y[i] << endl;
	}
	return;
}

double det(double** a, int n) { 
	int d = 0;
	if (n == 1) return a[0][0];
	int k = 0; 
	double** b;
	b = new double* [n - 1];
	while (k < n) {
		for (int i = 1; i < n; i++) {
			for (int j = 0; j < n; j++) {
				if (j != k)b[j][i] = a[j][i]; 
			}
		}
		d += a[k][0] * det(b, n - 1);
	}
	return d;
}

int main() {
	double** a, * y, * x;
	int n;
	system("chcp 1251");
	system("cls");
	cin >> n;
	a = new double* [n];
	y = new double[n];
	for (int i = 0; i < n; i++)
	{
		a[i] = new double[n];
		for (int j = 0; j < n; j++)
		{
			cin >> a[i][j];
		}
	}
	for (int i = 0; i < n; i++)
	{
		cin >> y[i];
	}
	sysout(a, y, n);
	x = gauss(a, y, n);
	for (int i = 0; i < n; i++)
		cout << "x[" << i << "]=" << x[i] << endl;
	cin.get(); cin.get();
	return 0;
}