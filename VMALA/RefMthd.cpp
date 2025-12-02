#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
using namespace std;  // унитарная на верхнетреуг
int sign(double a) {
	if (a < 0) return -1;
	if (a >= 0) return 1;
}
int main() {
	setlocale(0, "rus");
	ofstream ofile("output.txt");
	//if (file.is_open()) {
	// //cout « "Файл открыт!\n";
	//}
	int n;
	cin >> n;
	double** A = new double* [n];
	double** H = new double* [n];

	double** A_k = new double* [n];
	double* w = new double[n];
	double* a_k = new double[n];
	double* x = new double[n];

	for (int i = 0; i < n; i++) {
		A[i] = new double[n + 1];
		A_k[i] = new double[n + 1];
		H[i] = new double[n];

		for (int j = 0; j < n; j++) {
			cin >> A[i][j];
			A_k[i][j] = 0;
			if (j != n) H[i][j] = 0;
		}
	}
	for (int j = 0; j < n; j++) {
		cin >> A[j][n];
	}


	double Modul = 0; double ModulModul = 0;
	double p = 0;

	for (int k = 0; k < (n - 1); k++) {

		Modul = 0;
		for (int i = 0; i < k; i++) {
			a_k[i] = 0;
		}

		for (int i = k; i < n; i++) {
			a_k[i] = A[i][k];
			Modul += A[i][k] * A[i][k];
		}

		Modul = sqrt(Modul);

		p = sqrt(2 * Modul * Modul + 2 * Modul * A[k][k]);

		for (int i = 0; i < n; i++) {
			if (i < k) {
				w[i] = 0;
			}
			else {
				if (i == k) {
					w[i] = (A[k][k] + Modul) / p;

				}
				else {
					w[i] = A[i][k] / p; 
				}
			}
		}


		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++)
				H[i][j] = -2 * w[i] * w[j] + (i == j);
		}

		for (int i = 0; i < n; i++) {

			for (int j = 0; j < n + 1; j++) {

				A_k[i][j] = 0;

				for (int l = 0; l < n; l++) {

					A_k[i][j] += H[i][l] * A[l][j];
				}

			}
		}

		for (int i = 0; i < n; i++) {
			for (int j = 0; j < (n + 1); j++) {
				A[i][j] = A_k[i][j];
			}
		}
	}

	for (int i = (n - 1); i >= 0; i--) { 

		x[i] = A[i][n];
		for (int j = (i + 1); j < n; j++) {
			x[i] = x[i] - x[j] * A[i][j];
		}
		x[i] = x[i] / A[i][i];
	}

	for (int i = 0; i < n; i++) {
		cout << fixed << setprecision(8) << " X("<< i <<") = " << x[i] << endl;
	}
}