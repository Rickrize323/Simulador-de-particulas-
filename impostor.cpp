#include <iostream>
#include <random>


using namespace std;


int main(){

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1,5);

    random_device rd2;
    mt19937 gen2(rd2());
    uniform_int_distribution<> dist2(1,50);

    random_device rd3;
    mt19937 gen3(rd3());
    uniform_int_distribution<> dist3(1,5);

    string nombres[] = {"leo", "uriel", "zuu", "pau", "yo"};
    string impostor[] = {"Impostor", "Inocente", "Inocente", "Inocente", "Inocente"};

    string palabras[] = {
        "Pistola",
        "Piso",
        "Cuchillo",
        "Ventana",
        "Lampara",
        "Tecla",
        "Ruedas",
        "Garrafon",
        "Sol",
        "Libro",
        "SixSeven",
        "Borracho",
        "Rascacielo",
        "Funda",
        "Celular",
        "Computadora",
        "Defensa",
        "Luna",
        "Catsup",
        "Bebida",
        "Motel",
        "Tubo",
        "Bocina",
        "Mesa",
        "Armario",
        "Atropellado",
        "Carretara",
        "Mocos",
        "Libro",
        "Estampa",
        "Rata",
        "Boton",
        "Lentes",
        "Pantalla",
        "Pluma",
        "Tristeza",
        "Minecraft",
        "Fisica",
        "Control",
        "Carls_jr",
        "Naco",
        "Avena",
        "Yukadita",
        "Pizza",
        "Taza",
        "Coca_cola",
        "Jugo",
        "Jarvis",
        "Salchicha",
        "Mayonesa"
    };

    int i = 0;

    while(true){
        i++;
        cout << palabras[dist2(gen2)];
        cout << endl;

        for(int i = 0; i < 5; i ++){
            cout << nombres[dist(gen)];
            cout << endl;
            if
            cout << impostor[dist3(gen3)];
            system("pause");
            system("cls");
        }
        system("pause");

    }


}