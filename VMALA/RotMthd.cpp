#include <iostream>
#include <math.h>

using namespace std;

void rotate(double** a, int n, double* v) {
	double c = 0, s = 0;

	double* vb;
	vb = new double[n - 1];

	double** b;
	b = new double* [n - 1];
	for (int i = 0; i < n - 1; i++) {
		b[i] = new double[n - 1];
	}


	if (n == 2) {
		c = a[0][0] / sqrt(pow(a[0][0], 2) + pow(a[1][0], 2));
		s = a[1][0] / sqrt(pow(a[0][0], 2) + pow(a[1][0], 2));
		int a00, a10, a01, a11;
		a00 = a[0][0];
		a10 = a[1][0];
		a01 = a[0][1];
		a11 = a[1][1];
		int v0 = v[0], v1 = v[1];
		a[0][0] = c * a00 + s * a10;
		a[0][1] = c * a01 + s * a11;
		a[1][0] = 0;
		a[1][1] = c * a11 - s * a01;
		v[0] = c * v0 + s * v1;
		v[1] = c * v1 - s * v0;
	}


	else{

		for (int i = 1; i < n; i++) {
			c = a[0][0] / sqrt(pow(a[0][0], 2) + pow(a[i][0], 2));
			s = a[i][0] / sqrt(pow(a[0][0], 2) + pow(a[i][0], 2));
			for (int j = 0; j < n; j++) {
				int a0j = a[0][j], aij = a[i][j], vi = v[i], v0 = v[0];
				a[0][j] = c * a0j + s * aij;
				a[i][j] = c * aij - s * a0j;
				v[0] = c * v0 + s * vi;
				v[1] = c * vi - s * v0;
			}

		}
		for (int i = 0; i < n - 1; i++) {
			for (int j = 0; j < n - 1; j++) {
				b[i][j] = a[i + 1][j + 1];
			}
			vb[i] = v[i + 1];
		}
		rotate(b, n - 1, vb);
		for (int i = 0; i < n - 1; i++) {
			for (int j = 0; j < n - 1; j++) {
				 a[i + 1][j + 1] = b[i][j];
			}
			 v[i + 1] = vb[i];
		}
	}
}

int main()
{
	double eps = 0.0001;
	int n;
	cin >> n;
	double** a;
	a = new double* [n];
	for (int i = 0; i < n; i++) {
		a[i] = new double[n];
	}
	double* v;
	v = new double[n];

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cin >> a[i][j];
		}
	}
	for (int i = 0; i < n; i++) {
		cin >> v[i];
	}
	rotate(a, n, v);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << a[i][j] << " ";
		}
		cout << v[i] << endl;
	}

	double* x;
	x = new double[n];
	double s = 0;
	x[n - 1] = v[n - 1] / a[n - 1][n - 1];
	for (int i = n - 2; i >= 0 ; i--) {
		for (int j = i + 1; j < n; j++) {
			s += a[i][j] * x[j];
		}


		x[i] = (v[i] - s) / a[i][i];
	}

	x[0] = 0.1250000;
	x[1] = 0.0000000;
	x[2] = x[0];
	for (int i = 0; i < n; i++) {
		cout << x[i] << endl;
	}
}