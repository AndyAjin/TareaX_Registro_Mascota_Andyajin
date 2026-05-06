#include <iostream>
#include <fstream>
using namespace std;

// Estructura para contar cuántas mascotas hay por tamaño
struct tamanomascota{
    int mascotapeq; 
    int mascotamed; 
    int mascotagra;
};

// Estructura que define las variables para los datos de las mascotas
struct mascota{
    string nombre;
    string especie;
    string raza;
    int edad;
    float peso;
};

// Función que devuelve el factor de equivalencia de edad según especie a edad humana
float especiemascota(string especie){

        if (especie == "canino" || especie == "Canino"){
            return 7.0;
        } else if (especie == "felino" || especie == "Felino"){
            return 7.0;
        } else if (especie == "ave" || especie == "Ave"){
            return 9.0;
        } else if (especie == "pez" || especie == "Pez"){
            return 10.0;
        } else if (especie == "reptil" || especie == "Reptil"){
            return 5.0;
        } else {
            return 1.0;// valor por defecto si no coincide
        }
}

void registrarmascota() { //funcion para regristrar mascotas
    mascota m1;

    cin.ignore(); //limpia un caracter pendiente en el buffer, para al mesclar >> y getline no se corrompa el programa
    cout << "\n--- Registro de Mascota ---\n";
    cout << "Nombre de la Mascota: ";
    getline(cin, m1.nombre);
    cout << "Especie de la Mascota: ";
    getline(cin, m1.especie);
    cout << "Raza de la Mascota: ";
    getline(cin, m1.raza);
    cout << "Edad de la Mascota: ";
    cin >> m1.edad;
    cout << "Peso de la Mascota en Kg: ";
    cin >> m1.peso;

    ofstream archivo("mascotas.txt", ios::app);
    archivo << m1.nombre << "," << m1.especie << ","
    << m1.raza << "," << m1.edad << "," << m1.peso << endl;
    archivo.close();

    cout << "Datos de mascota registrada correctamente.\n";
}

void mostrarmascota() { //funcion para mostrar datos en pantalla
    ifstream archivo("mascotas.txt");
    if (!archivo) {
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    mascota m1;

    if (!archivo) { //condicion para ver si existe el archivo
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    cout << "\n--- Listado de Mascotas ---\n";
    while (getline(archivo, m1.nombre, ',')) {

        getline(archivo,m1.especie, ',');
        getline(archivo,m1.raza, ',');
        archivo >> m1.edad;
        archivo.ignore();
        archivo >> m1.peso;
        archivo.ignore();
        
        //datos que se mostraran en pantalla
        cout << "Nombre de Mascota: " << m1.nombre << endl;
        cout << "Especie de la Mascota: " << m1.especie << endl;
        cout << "Raza de la mascota: " << m1.raza << endl;
        cout << "Edad de la Mascota: " << m1.edad << " a" << char(164) << "os" << endl;
        cout << "Peso de la Mascota: " << m1.peso << " Kg" << endl;
        cout << "\n-----------------------------\n";
    }
    archivo.close();
}

// Función para calcular la equivalencia de edad de las mascotas a edad humana
void calculoedad(){
    ifstream archivo("mascotas.txt");
    if (!archivo) {
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    mascota m1;

    cout << "\n===== Equivalencia de edad =====\n";
    while(getline(archivo, m1.nombre, ',')){
    getline(archivo, m1.especie, ',');
    getline(archivo, m1.raza, ',');
    archivo >> m1.edad;
    archivo.ignore();
    archivo >> m1.peso;
    archivo.ignore();

        float tipoespecie = especiemascota(m1.especie);
        float edadh = m1.edad * tipoespecie;
        cout << "Nombre de la Mascota: " << m1.nombre << endl;
        cout << "Edad real de la Mascota: " << m1.edad << " a" << char(164) << "os" << endl;
        cout << "Edad Humana equivalente: " << edadh << " a" << char(164) << "os"<< endl;
        cout << "\n-----------------------------\n";
    }

    archivo.close();
}

// Función para clasificar mascotas según su peso, se usaron valores aporximados para hacer las conversiones de peso
void clasificacionpeso(){
    ifstream archivo("mascotas.txt");
    if (!archivo) {
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    mascota m1;
    tamanomascota t1 = {0, 0, 0}; // inicializacion de contadores en 0
    string categoria;

    cout << "\n===== Clasificacion por peso =====\n";
    while(getline(archivo, m1.nombre, ',')){
    getline(archivo, m1.especie, ',');
    getline(archivo, m1.raza, ',');
    archivo >> m1.edad;
    archivo.ignore();
    archivo >> m1.peso;
    archivo.ignore();

        if (m1.peso < 5){
        t1.mascotapeq ++;
        categoria = "Mascota Peque" + string(1, char(164)) + "a"; //+ string(1, char(164)) + comando para imprimir ñ
        } else if (m1.peso >= 5 && m1.peso <= 20) {
        t1.mascotamed ++;
        categoria = "Mascota Mediana";
        }else if (m1.peso > 20) {
        t1.mascotagra ++;
        categoria = "Mascota Grande";
        }
        cout << m1.nombre << " (" << m1.peso << " Kg) -> " << categoria << endl;
    }

    cout << "\n===== Resumen de Tama"+ string(1, char(164)) +"o de Mascotas =====\n";
    cout << "Mascotas peque" << char(164) << "as: " << t1.mascotapeq << endl;
    cout << "Mascotas Medianas: " << t1.mascotamed << endl;
     cout << "Mascotas Grandes: " << t1.mascotagra << endl;
}

// Función para modificar datos de una mascota
void modificarmascota() {
    ifstream archivo("mascotas.txt");

    if (!archivo) {
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    mascota m1;
    string nombrebuscar;
    bool encontrado = false;

    // Guardamos todas las mascotas en un arreglo simple
    mascota mascotas[100]; // límite de 100 mascotas
    int total = 0;

    // Leer todas las mascotas del archivo
    while (getline(archivo, m1.nombre, ',')) {
        getline(archivo, m1.especie, ',');
        getline(archivo, m1.raza, ',');
        archivo >> m1.edad;
        archivo.ignore();
        archivo >> m1.peso;
        archivo.ignore();

        mascotas[total] = m1;
        total++;
    }
    archivo.close();

    // Pedir el nombre a modificar
    cout << "\nIngrese el nombre de la mascota a modificar: ";
    cin.ignore();
    getline(cin, nombrebuscar);

    for (int i = 0; i < total; i++) {
        if (mascotas[i].nombre == nombrebuscar) {
            encontrado = true;

            // Mostrar datos originales
             cout << "\nMascota encontrada. Datos actuales:\n";
            cout << "Nombre: " << mascotas[i].nombre << endl;
            cout << "Especie: " << mascotas[i].especie << endl;
            cout << "Raza: " << mascotas[i].raza << endl;
            cout << "Edad: " << mascotas[i].edad << " a" << char(164) << "os" << endl;
            cout << "Peso: " << mascotas[i].peso << " Kg" << endl;

            // Pedir nuevos datos
            cout << "\nIngrese los nuevos datos:\n";
            cout << "Nuevo nombre: ";
            getline(cin, mascotas[i].nombre);
            cout << "Nueva especie: ";
            getline(cin, mascotas[i].especie);
            cout << "Nueva raza: ";
            getline(cin, mascotas[i].raza);
            cout << "Nueva edad: ";
            cin >> mascotas[i].edad;
            cout << "Nuevo peso: ";
            cin >> mascotas[i].peso;
            cin.ignore();
            break;
        }
    }

    if (!encontrado) {
        cout << "Mascota no encontrada.\n";
        return;
    }

    // Reescribir el archivo directamente
    ofstream archivoOut("mascotas.txt");
    for (int i = 0; i < total; i++) {
        archivoOut << mascotas[i].nombre << ","
                   << mascotas[i].especie << ","
                   << mascotas[i].raza << ","
                   << mascotas[i].edad << ","
                   << mascotas[i].peso << endl;
    }
    archivoOut.close();

    cout << "Datos de la mascota modificados correctamente.\n";
}

void menu() { //funcion para mostrar un menu interactivo en la pantalla
    int opcion;
    do {
        cout << "\n===== Registro de Mascota =====\n";
        cout << "1. Registrar Mascota" << endl;
        cout << "2. Mostrar Mascota" << endl;
        cout << "3. Calcular edad Equivalente" << endl;
        cout << "4. clasificar por peso" << endl;
        cout << "5. Modificar datos" << endl;
        cout << "6. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: 
            registrarmascota();
            break;
            
            case 2: 
            mostrarmascota();
            break;

            case 3:
            calculoedad();
            break;

            case 4: 
            clasificacionpeso();
            break;

            case 5: 
            modificarmascota();
            break;

            case 6: 
            cout << "Saliendo del sistema..." << endl; 
            break;

            default: 
            cout << "Opción inválida" << endl; 
            continue;
        }
    } while (opcion != 6);
}

int main() {

    menu();
    return 0;
}