#include <iostream>
#include <math.h>
#include <stdlib.h>
#include <fstream>

using namespace std;

double summ(double** L, int i, int j) {
	double s = 0;
	for (int p = 0; p < j; p++) {
		s = s + (L[j][p] * L[i][p]);
	}
	return s;
}

double sum(double** L, int i) {
	double s = 0;
	for (int p = 0; p < i; p++) {
		s += L[i][p]* L[i][p];
	}
	return s;
}

void Holexki(double** a, int n, double** L) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			L[i][j] = 0;
		}
	}
	L[0][0] = sqrt(a[0][0]);
	for (int j = 1; j < n; j++) {
		L[j][0] = a[j][0] / L[0][0];
	}

	for (int j = 1; j < n; j++) {
		L[j][j] = sqrt(a[j][j] - sum(L, j));
			for (int i = j + 1; i < n; i++) {
				L[i][j] = (a[i][j] - summ(L, i, j)) / L[j][j];
			}
	}
}

void reverst(double** L , int n , double** LT) {
	double c = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			LT[i][j] = L[j][i];
		}
	}
}

int main() {
	int n;
	cin >> n;
	double** a;
	double* b;
	
	b = new double[n];

	a = (double**)new double[n];
	for (int i = 0; i < n; i++) {
		
		a[i] = new double[n];
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			a[i][j] = pow(2, -abs(i - j));
		}

	}
	for (int i = 0; i < n; i++) {
		b[i] = 1;
	}
	double** l;
	l = (double**)new double[n];
	for (int i = 0; i < n; i++) {

		l[i] = new double[n];
	}
	double** lt;
	lt = (double**)new double[n];
	for (int i = 0; i < n; i++) {

		lt[i] = new double[n];
	}
	Holexki(a, n, l);
	reverst(l, n, lt);
	cout << endl; 
	double* y;
	y = new double[n];
	y[0] = b[0] / l[0][0];
	for (int i = 1; i < n; i++) {
		double s = 0;
		for (int p = 0; p < i; p++) {
			s += l[i][p] * y[p];
		}
		y[i] = (b[i] - s)/l[i][i];
		s = 0;
	}
	double* x;
	x = new double[n];
	x[n - 1] = y[n - 1] / lt[n - 1][n - 1];
	for (int i = n - 2; i >= 0; i--) {
		double s = 0;
		for (int p = n - 1; p > i; p--) {
			s += lt[i][p] * x[p];
		}
		x[i] = (y[i] - s) / lt[i][i];
	}
	cout << endl;
	for (int i = 0; i < n; i++) {
		cout << x[i] << endl;
	}
	double* z;
	z = new double[n];
	for (int i = 0; i < n; i++) {
		double s = 0;
		for (int j = 0; j < n; j++) {
			s += a[i][j] * x[j];
		}
		z[i] = s;
	}
	cout << endl;

	for (int i = 0; i < n; i++) {
		cout << z[i] << endl;;
	}
	for (int i = 0; i < n; i++) {
		delete[] a[i];  
		delete[] l[i];
		delete[] lt[i];
	}
	delete[] a;
	delete[] l;
	delete[] lt;

	delete[] b;
	delete[] y;
	delete[] x;
	delete[] z;
}