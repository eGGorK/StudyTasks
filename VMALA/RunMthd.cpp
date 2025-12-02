#include <iostream>
#include <math.h>

using namespace std;

int main() {
	int n;
	cin >> n;
	double** matA;
	matA = (double**)new double[n];
	for (int i = 0; i < n; i++) {
		matA[i] = new double[n];
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cin >> matA[i][j];
		}
	}
	double* matB;
	matB = new double[n];
	for (int i = 0; i < n; i++) {
		cin >> matB[i];
	}
	double y;
	double* a;
	double* B;
	B = new double[n];
	a = new double[n];
	int N1 = n - 1;
	y = matA[0][0];
	double* matRes;
	matRes = new double[n];
	a[0] = -matA[0][1] / y;
	B[0] = matB[0] / y;
	for (int i = 1; i < N1; i++) {
		y = matA[i][i] + matA[i][i - 1] * a[i - 1];
		a[i] = -matA[i][i + 1] / y;
		B[i] = (matB[i] - matA[i][i - 1] * B[i - 1]) / y;
	}
	matRes[N1] = (matB[N1] - matA[N1][N1 - 1] * B[N1 - 1]) / (matA[N1][N1] + matA[N1][N1 - 1] * a[N1 - 1]);
	for (int i = N1 - 1; i >= 0; i--) {
		matRes[i] = a[i] * matRes[i + 1] + B[i];
	}
	cout << endl;
	for (int i = 0; i < n; i++) {
		cout << matRes[i] << endl;
	}
}