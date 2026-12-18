#include<iostream>
#include<cmath>
#include<iomanip>
#include<vector>

using namespace std;

int main(){

    int n;
    cout << "Introduce el tamaño de la matriz: ";
    cin >> n;

    vector<vector<double>> matriz(n, vector<double>(2*n));

    cout << "Introduce los valores de la matriz:" << endl;

    // Introducir matriz original y matriz identidad
    for(int i = 0; i < n; i++){
        for(int j = 0; j < 2*n; j++){

            if(j < n){
                cin >> matriz[i][j];
            }else if(j-n == i){
                matriz[i][j] = 1;
            }else{
                matriz[i][j] = 0;
            }

        }
    }

    // GAUSS-JORDAN
    double piv;

    for(int i = 0; i < n; i++){

        // Pivoteo parcial
        int mayor = i;

        for(int k = i+1; k < n; k++){
            if(fabs(matriz[k][i]) > fabs(matriz[mayor][i])){
                mayor = k;
            }
        }

        // Intercambio de filas
        for(int j = 0; j < 2*n; j++){
            double t = matriz[i][j];
            matriz[i][j] = matriz[mayor][j];
            matriz[mayor][j] = t;
        }

        piv = matriz[i][i];

        // Normalización del pivote
        if(fabs(piv) > 1e-12){

            for(int j = 0; j < 2*n; j++){
                matriz[i][j] = matriz[i][j] / piv;
            }

        }else{
            cout << "Error: la matriz no tiene inversa" << endl;
            return 1;
        }

        // Eliminación hacia abajo
        for(int j = i+1; j < n; j++){

            double factor = matriz[j][i];

            for(int k = 0; k < 2*n; k++){
                matriz[j][k] = matriz[j][k] - factor * matriz[i][k];
            }
        }

        // Eliminación hacia arriba
        for(int j = 0; j < i; j++){

            double factor = matriz[j][i];

            for(int k = 0; k < 2*n; k++){
                matriz[j][k] = matriz[j][k] - factor * matriz[i][k];
            }
        }
    }

    // Mostrar matriz inversa
    cout << "\nMatriz inversa:" << endl;


    for(int i = 0; i < n; i++){
        for(int j = n; j < 2*n; j++){
            cout << matriz[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
