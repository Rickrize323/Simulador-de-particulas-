#include<iostream>
#include<vector>
#include<mdspan>

using namespace std;

int main(){

    vector<int> matriz;
    matriz.resize(100);

    for(int i = 0; i < 100; i ++){

        matriz[i] = i;

    }

    for(int i = 0; i < 100; i ++){
        cout << matriz[i] << " ";

    }

    cout << endl <<endl;

    int f, c;
    cin >> f >> c;

    mdspan<int, dextents<size_t, 2>> A(matriz.data(), f, c);
for(size_t i = 0; i < f; i ++){
    for(size_t j = 0; j < c; j++){
        cout << A[i,j] << " ";
    }
    cout << endl;
}

}