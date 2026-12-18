
#include<iostream>
#include<cmath>
#include<iomanip>
#include<vector>

using namespace std;

int main(){

    int n;
    cout << "Introduce el tamaño de la matriz: ";
    cin >> n;

    vector<vector<double>> matriz(n, vector<double>(n+1));

    cout << "Introduce los valores de la matriz aumentada:" << endl;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n+1; j++){
            cin >> matriz[i][j];
        }
    }

    for(int i = 0; i < n ; i++){

        for(int j = 0; j < n+1; j++){
            cout << matriz[i][j] <<" ";
        }
        cout<<endl;
    }

    double piv;

    // GAUSS-JORDAN
    for(int i = 0; i < n; i++){

        // Pivoteo parcial
        int mayor = i;

        for(int k = i+1; k < n; k++){
            if(fabs(matriz[k][i]) > fabs(matriz[mayor][i])){
                mayor = k;
            }
        }

        // Intercambio de filas
        for(int j = 0; j < n+1; j++){
            double t = matriz[i][j];
            matriz[i][j] = matriz[mayor][j];
            matriz[mayor][j] = t;
        }

        piv = matriz[i][i];

        // Normalización del pivote
        if(fabs(piv) > 1e-12){

            for(int j = i; j < n+1; j++){
                matriz[i][j] = matriz[i][j] / piv;
            }

        }else{
            cout << "Error: el sistema no tiene solucion unica" << endl;
            return 1;
        }

        // Eliminación hacia abajo
        for(int j = i+1; j < n; j++){

            double factor = matriz[j][i];

            for(int k = i; k < n+1; k++){
                matriz[j][k] = matriz[j][k] - factor * matriz[i][k];
            }
        }

        // Eliminación hacia arriba
        for(int j = 0; j < i; j++){

            double factor = matriz[j][i];

            for(int k = i; k < n+1; k++){
                matriz[j][k] = matriz[j][k] - factor * matriz[i][k];
            }
        }
    }

    // Mostrar matriz resuelta
    cout << "\nMatriz resuelta:" << endl;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n+1; j++){
            cout << setw(12) << setprecision(6)
                 << matriz[i][j] << " ";
        }
        cout << endl;
    }

    // Mostrar soluciones
    cout << "\nSoluciones:" << endl;

    for(int i = 0; i < n; i++){
        cout << "x" << i+1 << " = " << matriz[i][n] << endl;
    }

    return 0;
}
