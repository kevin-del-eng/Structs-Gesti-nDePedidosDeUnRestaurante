#include <iostream>
#include <iomanip>
using namespace std;

struct Producto {
    char nombre[20];
    double precio;
};

struct Categoria {
    int id;
    char nombre[20];
    int stock;
    Producto destacado;
};

const int MAX = 10;

Categoria categorias[MAX] = {
    {1, "Lacteos", 120, {"Leche Gloria", 4.50}},
    {2, "Bebidas", 300, {"Gaseosa 1L", 6.00}},
    {3, "Panaderia", 80, {"Pan Frances", 0.30}},
    {4, "Limpieza", 150, {"Detergente", 12.90}},
    {5, "Abarrotes", 500, {"Arroz 1kg", 4.20}}
};

int cantidad = 5;

void encabezado() {
    cout << left << setw(5) << "ID" << setw(12) << "Categoria"
         << setw(8) << "Stock" << setw(16) << "Destacado" << "Precio\n";
    cout << "------------------------------------------------\n";
}

void mostrar(const Categoria &c) {
    cout << left << setw(5) << c.id << setw(12) << c.nombre
         << setw(8) << c.stock << setw(16) << c.destacado.nombre
         << fixed << setprecision(2) << c.destacado.precio << "\n";
}

void listar() {
    encabezado();
    for (int i = 0; i < cantidad; i++) mostrar(categorias[i]);
}

int buscar(int id) {
    for (int i = 0; i < cantidad; i++)
        if (categorias[i].id == id) return i;
    return -1;
}

int agregar(const Categoria &c) {
    if (cantidad == MAX) return 0;
    if (buscar(c.id) != -1) return -1;
    categorias[cantidad] = c;
    cantidad++;
    return 1;
}

bool modificarStock(int id, int nuevoStock) {
    int pos = buscar(id);
    if (pos == -1) return false;
    categorias[pos].stock = nuevoStock;
    return true;
}

bool eliminar(int id) {
    int pos = buscar(id);
    if (pos == -1) return false;
    for (int i = pos; i < cantidad - 1; i++) categorias[i] = categorias[i + 1];
    cantidad--;
    return true;
}

void ordenarPorStock() {
    for (int i = 0; i < cantidad - 1; i++)
        for (int j = 0; j < cantidad - 1 - i; j++)
            if (categorias[j].stock < categorias[j + 1].stock) {
                Categoria temp = categorias[j];
                categorias[j] = categorias[j + 1];
                categorias[j + 1] = temp;
            }
}

Categoria leerCategoria() {
    Categoria c;
    cout << "ID: ";
    cin >> c.id;
    cout << "Nombre de la categoria: ";
    cin >> ws;
    cin.getline(c.nombre, 20);
    cout << "Stock: ";
    cin >> c.stock;
    cout << "Producto destacado: ";
    cin >> ws;
    cin.getline(c.destacado.nombre, 20);
    cout << "Precio: ";
    cin >> c.destacado.precio;
    return c;
}

int main() {
    int opcion;
    do {
        cout << "\n1. Listar\n2. Agregar\n3. Buscar\n4. Modificar stock\n"
             << "5. Eliminar\n6. Ordenar por stock\n0. Salir\nOpcion: ";
        cin >> opcion;
        if (opcion == 1) {
            listar();
        } else if (opcion == 2) {
            int r = agregar(leerCategoria());
            if (r == 1) cout << "Categoria agregada.\n";
            else if (r == 0) cout << "No hay espacio disponible.\n";
            else cout << "El ID ya existe.\n";
        } else if (opcion == 3) {
            int id;
            cout << "ID a buscar: ";
            cin >> id;
            int pos = buscar(id);
            if (pos == -1) cout << "No encontrada.\n";
            else { encabezado(); mostrar(categorias[pos]); }
        } else if (opcion == 4) {
            int id, s;
            cout << "ID y nuevo stock: ";
            cin >> id >> s;
            cout << (modificarStock(id, s) ? "Stock actualizado.\n" : "No encontrada.\n");
        } else if (opcion == 5) {
            int id;
            cout << "ID a eliminar: ";
            cin >> id;
            cout << (eliminar(id) ? "Categoria eliminada.\n" : "No encontrada.\n");
        } else if (opcion == 6) {
            ordenarPorStock();
            cout << "Ordenado de mayor a menor stock.\n";
        }
    } while (opcion != 0 && cin);
    return 0;
}
