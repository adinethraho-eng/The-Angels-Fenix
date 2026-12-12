#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <fstream>
#include <limits>
#include <ctime>
using namespace std;

const int MAX = 100;
const string ARCHIVO_DATOS = "datos.txt";

struct Producto {
    string codigo;
    string nombre;
    double precioCompra;
    double precioVenta;
    int stock;
};

struct Item {
    string nombre;
    int cant;
    double precio;
};

Producto productos[MAX];
int cantidad = 0;
int numeroVentas = 0;
double totalVendido = 0;
double totalGanancia = 0;

int leerEntero(string mensaje) {
    int n;
    cout << mensaje;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Dato invalido. " << mensaje;
    }
    return n;
}

double leerDecimal(string mensaje) {
    double n;
    cout << mensaje;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Dato invalido. " << mensaje;
    }
    return n;
}

string aMayusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++) {
        texto[i] = static_cast<char>(toupper(static_cast<unsigned char>(texto[i])));
    }
    return texto;
}

int buscarPosicion(string codigo) {
    codigo = aMayusculas(codigo);
    for (int i = 0; i < cantidad; i++) {
        if (aMayusculas(productos[i].codigo) == codigo) {
            return i;
        }
    }
    return -1;
}

void cargarDatosIniciales() {
    productos[0] = {"P001", "Velas #0", 2.00, 3.50, 40};
    productos[1] = {"P002", "Velas Chatas #1", 2.50, 4.00, 35};
    productos[2] = {"P003", "Velas Laidy #2", 3.00, 5.00, 30};
    productos[3] = {"P004", "Velas Kerito #3", 3.50, 5.50, 25};
    productos[4] = {"P005", "Velas Kero #4", 4.00, 6.00, 30};
    productos[5] = {"P006", "Velas Velon B #5", 5.00, 8.00, 20};
    productos[6] = {"P007", "Velas Velon A #6", 5.50, 9.00, 20};
    cantidad = 7;
}

// Guarda el inventario y los acumulados de ventas en un archivo de texto.
bool guardarDatos() {
    ofstream archivo(ARCHIVO_DATOS.c_str());
    if (!archivo) {
        cout << "ERROR: No se pudo abrir datos.txt para guardar.\n";
        return false;
    }
    archivo << fixed << setprecision(2);
    archivo << cantidad << '\n';
    archivo << numeroVentas << ' ' << totalVendido << ' ' << totalGanancia << '\n';
    for (int i = 0; i < cantidad; i++) {
        archivo << productos[i].codigo << '\n';
        archivo << productos[i].nombre << '\n';
        archivo << productos[i].precioCompra << ' '
                << productos[i].precioVenta << ' '
                << productos[i].stock << '\n';
    }
    archivo.close();
    if (!archivo) {
        cout << "ERROR: No se pudo completar el guardado.\n";
        return false;
    }
    return true;
}

// Recupera el inventario anterior. 1 = cargado, 0 = no se pudo abrir,
// -1 = archivo con formato invalido.
int cargarDatos() {
    ifstream archivo(ARCHIVO_DATOS.c_str());
    if (!archivo) return 0;
    int cantidadLeida, ventasLeidas;
    double vendidoLeido, gananciaLeida;
    Producto leidos[MAX];
    if (!(archivo >> cantidadLeida) || cantidadLeida < 0 || cantidadLeida > MAX ||
        !(archivo >> ventasLeidas >> vendidoLeido >> gananciaLeida) || ventasLeidas < 0) {
        return -1;
    }
    archivo.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < cantidadLeida; i++) {
        if (!getline(archivo, leidos[i].codigo) ||
            !getline(archivo, leidos[i].nombre) ||
            !(archivo >> leidos[i].precioCompra >> leidos[i].precioVenta >> leidos[i].stock) ||
            leidos[i].stock < 0 || leidos[i].precioCompra < 0 || leidos[i].precioVenta < 0 ||
            leidos[i].codigo.empty() || leidos[i].nombre.empty()) {
            return -1;
        }
        archivo.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cantidad = cantidadLeida;
    numeroVentas = ventasLeidas;
    totalVendido = vendidoLeido;
    totalGanancia = gananciaLeida;
    for (int i = 0; i < cantidad; i++) productos[i] = leidos[i];
    return 1;
}

void agregarProducto() {
    if (cantidad >= MAX) {
        cout << "El inventario esta lleno.\n";
        return;
    }
    Producto p;
    cout << "Codigo: ";
    cin >> p.codigo;
    if (buscarPosicion(p.codigo) != -1 || p.codigo == "0") {
        cout << "Codigo existente o no permitido.\n";
        return;
    }
    cout << "Nombre: ";
    getline(cin >> ws, p.nombre);
    p.precioCompra = leerDecimal("Precio de compra: ");
    p.precioVenta = leerDecimal("Precio de venta: ");
    p.stock = leerEntero("Stock inicial: ");
    if (p.precioCompra < 0 || p.precioVenta <= 0 || p.stock < 0) {
        cout << "Precios o stock no validos.\n";
        return;
    }
    productos[cantidad] = p;
    cantidad++;
    if (guardarDatos()) cout << "Producto agregado y guardado.\n";
}

void listarProductos() {
    for (int i = 0; i < cantidad; i++) {
        cout << productos[i].codigo << " | "
             << productos[i].nombre << " | S/ "
             << productos[i].precioVenta << " | Stock: "
             << productos[i].stock;
        if (productos[i].stock <= 5) cout << "  <- STOCK BAJO";
        cout << "\n";
    }
}

void buscarProducto() {
    string codigo;
    cout << "Codigo: ";
    cin >> codigo;
    int pos = buscarPosicion(codigo);
    if (pos == -1) {
        cout << "Producto no encontrado.\n";
    } else {
        cout << "Nombre: " << productos[pos].nombre << "\n";
        cout << "Precio de venta: S/ " << productos[pos].precioVenta << "\n";
        cout << "Stock: " << productos[pos].stock << "\n";
    }
}

void registrarEntrada() {
    string codigo;
    cout << "Codigo: ";
    cin >> codigo;
    int pos = buscarPosicion(codigo);
    if (pos == -1) {
        cout << "Producto no encontrado.\n";
        return;
    }
    int cant = leerEntero("Cantidad que ingresa: ");
    if (cant <= 0 || cant > numeric_limits<int>::max() - productos[pos].stock) {
        cout << "Cantidad no valida.\n";
        return;
    }
    productos[pos].stock = productos[pos].stock + cant;
    if (guardarDatos()) cout << "Entrada guardada. Stock actual: " << productos[pos].stock << "\n";
}

void crearBoleta(int numero, Item items[], int n, double total, double pago) {
    string nombreArchivo = "boleta" + to_string(numero) + ".doc";
    ofstream archivo(nombreArchivo.c_str());
    if (!archivo) {
        cout << "No se pudo crear la boleta.\n";
        return;
    }

    time_t ahora = time(0);
    tm* f = localtime(&ahora);
    char fecha[20], hora[20];
    strftime(fecha, sizeof(fecha), "%d/%m/%Y", f);
    strftime(hora, sizeof(hora), "%H:%M:%S", f);

    double opGravada = total / 1.18;
    double igv = total - opGravada;

    archivo << fixed << setprecision(2);
    archivo << "<html><head><meta charset='UTF-8'></head>";
    archivo << "<body style='font-family:Courier New, monospace; font-size:11pt;'>";

    archivo << "<table align='center' width='420' border='1' cellpadding='10' cellspacing='0'>";
    archivo << "<tr><td>";

    archivo << "<p align='center' style='margin:0'><b style='font-size:16pt'>THE ANGELS FENIX</b></p>";
    archivo << "<p align='center' style='margin:0'>RUC: 20000000001</p>";
    archivo << "<p align='center' style='margin:0'>Av. Principal 123 - Callao, Lima</p>";
    archivo << "<p align='center' style='margin:0'>Telf: 999 999 999</p>";
    archivo << "<p align='center' style='margin:6px 0 0 0'>--------------------------------------</p>";
    archivo << "<p align='center' style='margin:0'><b style='font-size:13pt'>BOLETA DE VENTA</b></p>";
    archivo << "<p align='center' style='margin:0'><b>B001-" << setw(8) << setfill('0') << numero << setfill(' ') << "</b></p>";
    archivo << "<p align='center' style='margin:0 0 6px 0'>--------------------------------------</p>";

    archivo << "<p style='margin:0'>FECHA : " << fecha << "</p>";
    archivo << "<p style='margin:0'>HORA  : " << hora << "</p>";
    archivo << "<p style='margin:0'>CLIENTE: Publico en general</p>";
    archivo << "<p style='margin:0 0 6px 0'>MONEDA: Soles (S/)</p>";

    archivo << "<table width='100%' border='1' cellpadding='4' cellspacing='0'>";
    archivo << "<tr style='background:#D9D9D9'>"
            << "<th align='left'>Descripcion</th>"
            << "<th>Cant.</th>"
            << "<th align='right'>P.Unit</th>"
            << "<th align='right'>Importe</th></tr>";
    for (int i = 0; i < n; i++) {
        archivo << "<tr>"
                << "<td>" << items[i].nombre << "</td>"
                << "<td align='center'>" << items[i].cant << "</td>"
                << "<td align='right'>" << items[i].precio << "</td>"
                << "<td align='right'>" << items[i].cant * items[i].precio << "</td>"
                << "</tr>";
    }
    archivo << "</table>";

    archivo << "<table width='100%' border='0' cellpadding='2' cellspacing='0' style='margin-top:8px'>";
    archivo << "<tr><td align='right'>OP. GRAVADA:</td><td align='right' width='100'>S/ " << opGravada << "</td></tr>";
    archivo << "<tr><td align='right'>IGV (18%):</td><td align='right'>S/ " << igv << "</td></tr>";
    archivo << "<tr><td align='right'><b style='font-size:13pt'>TOTAL A PAGAR:</b></td>"
            << "<td align='right'><b style='font-size:13pt'>S/ " << total << "</b></td></tr>";
    archivo << "<tr><td align='right'>EFECTIVO:</td><td align='right'>S/ " << pago << "</td></tr>";
    archivo << "<tr><td align='right'>VUELTO:</td><td align='right'>S/ " << pago - total << "</td></tr>";
    archivo << "</table>";

    archivo << "<p align='center' style='margin:10px 0 0 0'>--------------------------------------</p>";
    archivo << "<p align='center' style='margin:0'><b>GRACIAS POR SU COMPRA</b></p>";
    archivo << "<p align='center' style='margin:0'>Conserve su boleta</p>";
    archivo << "<p align='center' style='margin:0'>No se aceptan devoluciones sin boleta</p>";

    archivo << "</td></tr></table>";
    archivo << "</body></html>";
    archivo.close();

    if (archivo) cout << "Boleta creada: " << nombreArchivo << "\n";
    else cout << "No se pudo completar la boleta.\n";
}

void registrarVenta() {
    double totalBoleta = 0;
    double gananciaBoleta = 0;
    string codigo;
    Item items[MAX];
    int nItems = 0;
    cout << "Escriba el codigo del producto (0 para terminar)\n";
    while (true) {
        cout << "\nCodigo: ";
        cin >> codigo;
        if (codigo == "0") break;
        if (nItems == MAX) {
            cout << "La boleta esta llena.\n";
            break;
        }
        int pos = buscarPosicion(codigo);
        if (pos == -1) {
            cout << "Producto no encontrado.\n";
            continue;
        }
        if (productos[pos].stock == 0) {
            cout << "Sin stock.\n";
            continue;
        }
        cout << productos[pos].nombre << " - S/ " << productos[pos].precioVenta
             << " (disponible: " << productos[pos].stock << ")\n";
        int cant = leerEntero("Cantidad: ");
        if (cant <= 0 || cant > productos[pos].stock) {
            cout << "Cantidad no valida.\n";
            continue;
        }
        productos[pos].stock = productos[pos].stock - cant;
        totalBoleta = totalBoleta + cant * productos[pos].precioVenta;
        gananciaBoleta = gananciaBoleta + cant *
            (productos[pos].precioVenta - productos[pos].precioCompra);
        items[nItems].nombre = productos[pos].nombre;
        items[nItems].cant = cant;
        items[nItems].precio = productos[pos].precioVenta;
        nItems++;
        cout << "Agregado. Total parcial: S/ " << totalBoleta << "\n";
    }
    if (nItems == 0) {
        cout << "No se vendio nada.\n";
        return;
    }
    cout << "\nTOTAL A PAGAR: S/ " << totalBoleta << "\n";
    double pago = leerDecimal("Monto recibido: S/ ");
    while (pago < totalBoleta) {
        cout << "El monto no alcanza.\n";
        pago = leerDecimal("Monto recibido: S/ ");
    }
    cout << "Vuelto: S/ " << pago - totalBoleta << "\n";
    numeroVentas++;
    totalVendido = totalVendido + totalBoleta;
    totalGanancia = totalGanancia + gananciaBoleta;
    // Guardar inmediatamente despues de confirmar el pago.
    if (guardarDatos()) cout << "Venta N. " << numeroVentas << " registrada y guardada.\n";
    else cout << "Venta registrada en memoria; no se pudo guardar en disco.\n";
    crearBoleta(numeroVentas, items, nItems, totalBoleta, pago);
}

void mostrarReporte(bool esAdmin) {
    cout << "Numero de ventas: " << numeroVentas << "\n";
    cout << "Total vendido: S/ " << totalVendido << "\n";
    if (esAdmin) cout << "Ganancia: S/ " << totalGanancia << "\n";
    else cout << "(Solo el administrador ve las ganancias)\n";
}

int iniciarSesion() {
    string usuario, clave;
    for (int intento = 1; intento <= 3; intento++) {
        cout << "Usuario: ";
        cin >> usuario;
        cout << "Contrasena: ";
        cin >> clave;
        if (usuario == "admin" && clave == "admin123") return 1;
        if (usuario == "vendedor" && clave == "venta123") return 2;
        cout << "Usuario o contrasena incorrectos.\n";
    }
    return 0;
}

void mostrarMenu(bool esAdmin) {
    cout << "\nSISTEMA DE VENTAS E INVENTARIO\n";
    cout << "1. Registrar venta\n";
    cout << "2. Ver inventario\n";
    cout << "3. Buscar producto\n";
    cout << "4. Registrar entrada de mercaderia\n";
    if (esAdmin) cout << "5. Agregar producto\n";
    cout << "6. Reporte de ventas\n";
    cout << "0. Salir\n";
}

int main() {
    cout << fixed << setprecision(2);
    // Solo utilizar los valores iniciales si no hay un archivo para cargar.
    int estado = cargarDatos();
    if (estado == 0) {
        cargarDatosIniciales();
        if (!guardarDatos()) return 1;
        cout << "Inventario inicial creado.\n";
    } else if (estado == 1) {
        cout << "Inventario anterior recuperado.\n";
    } else {
        cout << "ERROR: datos.txt tiene un formato invalido. No se sobrescribira.\n";
        return 1;
    }
    int rol = iniciarSesion();
    if (rol == 0) {
        cout << "Demasiados intentos. Programa terminado.\n";
        return 0;
    }
    bool esAdmin = (rol == 1);
    int opcion;
    do {
        mostrarMenu(esAdmin);
        opcion = leerEntero("Elija una opcion: ");
        switch (opcion) {
            case 1: registrarVenta(); break;
            case 2: listarProductos(); break;
            case 3: buscarProducto(); break;
            case 4: registrarEntrada(); break;
            case 5:
                if (esAdmin) agregarProducto();
                else cout << "Solo el administrador puede agregar productos.\n";
                break;
            case 6: mostrarReporte(esAdmin); break;
            case 0:
                if (guardarDatos()) cout << "Datos guardados. Hasta pronto!\n";
                else cout << "ATENCION: No se pudieron guardar los datos al salir.\n";
                break;
            default: cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);
    return 0;
}
