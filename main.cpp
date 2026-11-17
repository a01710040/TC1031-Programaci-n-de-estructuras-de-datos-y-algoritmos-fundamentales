#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Pedido.h"
#include "Sorts.h"
#include "dlist.h"
#include "avl.h"

bool aEntero(const std::string &texto, int &valor) {
    std::stringstream aux(texto);
    char resto;
    return ((aux >> valor) && !(aux >> resto));
}

bool aDecimal(const std::string &texto, double &valor) {
    std::stringstream aux(texto);
    char resto;
    return ((aux >> valor) && !(aux >> resto));
}

bool leerPedido(const std::string &linea, Pedido &pedido) {
    std::stringstream aux(linea);
    std::string campoId, cliente, fecha, tipoCafe, campoKg, campoTotal;
    int id;
    double kg, total;

    if (!std::getline(aux, campoId, ',')) return false;
    if (!std::getline(aux, cliente, ',')) return false;
    if (!std::getline(aux, fecha, ',')) return false;
    if (!std::getline(aux, tipoCafe, ',')) return false;
    if (!std::getline(aux, campoKg, ',')) return false;
    if (!std::getline(aux, campoTotal)) return false;

    if (!aEntero(campoId, id)) return false;
    if (!aDecimal(campoKg, kg)) return false;
    if (!aDecimal(campoTotal, total)) return false;
    if (id <= 0 || kg <= 0 || total < 0) return false;

    pedido = Pedido(id, cliente, fecha, tipoCafe, kg, total);
    return true;
}

IndicePedido claveDeId(int id) {
    return IndicePedido(id, Pedido());
}

int cargarPedidos(const std::string &archivo, DList<Pedido> &lista, AVL<IndicePedido> &indice, int &omitidas) {
    std::ifstream entrada(archivo.c_str());
    std::string linea;
    int cargados = 0;

    omitidas = 0;
    if (!entrada.is_open()) {
        return -1;
    }

    std::getline(entrada, linea);
    while (std::getline(entrada, linea)) {
        if (!linea.empty() && linea[linea.size() - 1] == '\r') {
            linea.erase(linea.size() - 1);
        }
        if (linea.empty()) {
            continue;
        }

        Pedido pedido;
        if (leerPedido(linea, pedido) && !indice.find(claveDeId(pedido.getId()))) {
            lista.add(pedido);
            indice.add(IndicePedido(pedido.getId(), pedido));
            cargados++;
        } else {
            omitidas++;
        }
    }
    return cargados;
}

void imprimirLista(DList<Pedido> &lista) {
    DListIterator<Pedido> it(&lista);

    it.begin();
    while (!it.end()) {
        std::cout << it().toString() << std::endl;
        ++it;
    }
}

std::vector<Pedido> aVector(DList<Pedido> &lista) {
    std::vector<Pedido> resultado;
    DListIterator<Pedido> it(&lista);

    it.begin();
    while (!it.end()) {
        resultado.push_back(it());
        ++it;
    }
    return resultado;
}

void imprimirOrdenados(DList<Pedido> &lista) {
    Sorts<Pedido> ordenador;
    std::vector<Pedido> pedidos = aVector(lista);
    std::vector<Pedido> ordenados = ordenador.mergeSort(pedidos);

    int n = ordenados.size();
    for (int i = 0; i < n; i++) {
        std::cout << ordenados[i].toString() << std::endl;
    }
}

bool buscarPorId(AVL<IndicePedido> &indice, int id, Pedido &encontrado) {
    IndicePedido resultado;

    if (indice.find(claveDeId(id), resultado)) {
        encontrado = resultado.getPedido();
        return true;
    }
    return false;
}

int pedidosDeCliente(DList<Pedido> &lista, const std::string &texto) {
    DListIterator<Pedido> it(&lista);
    int encontrados = 0;

    it.begin();
    while (!it.end()) {
        if (it().getCliente().find(texto) != std::string::npos) {
            std::cout << it().toString() << std::endl;
            encontrados++;
        }
        ++it;
    }
    return encontrados;
}

bool fechaValida(const std::string &fecha) {
    if (fecha.size() != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (fecha[i] != '-') return false;
        } else if (fecha[i] < '0' || fecha[i] > '9') {
            return false;
        }
    }
    return true;
}

bool textoValido(const std::string &texto) {
    return !texto.empty() && texto.find(',') == std::string::npos;
}

int posicionDeId(DList<Pedido> &lista, int id) {
    DListIterator<Pedido> it(&lista);
    int posicion = 0;

    it.begin();
    while (!it.end()) {
        if (it().getId() == id) {
            return posicion;
        }
        posicion++;
        ++it;
    }
    return -1;
}

bool leerNuevoPedido(AVL<IndicePedido> &indice, Pedido &nuevo) {
    std::string campoId, cliente, fecha, tipoCafe, campoKg, campoTotal;
    int id;
    double kg, total;

    std::cout << "ID: ";
    if (!std::getline(std::cin, campoId) || !aEntero(campoId, id) || id <= 0) {
        std::cout << "\nEl ID debe ser un entero mayor a 0." << std::endl;
        return false;
    }
    if (indice.find(claveDeId(id))) {
        std::cout << "\nYa existe un pedido con el ID " << id << "." << std::endl;
        return false;
    }
    std::cout << "Cliente: ";
    if (!std::getline(std::cin, cliente) || !textoValido(cliente)) {
        std::cout << "\nEl cliente no puede estar vacio ni tener comas." << std::endl;
        return false;
    }
    std::cout << "Fecha (AAAA-MM-DD): ";
    if (!std::getline(std::cin, fecha) || !fechaValida(fecha)) {
        std::cout << "\nLa fecha debe tener el formato AAAA-MM-DD." << std::endl;
        return false;
    }
    std::cout << "Tipo de cafe (Grano o Molido): ";
    if (!std::getline(std::cin, tipoCafe) || !textoValido(tipoCafe)) {
        std::cout << "\nEl tipo de cafe no puede estar vacio ni tener comas." << std::endl;
        return false;
    }
    std::cout << "Cantidad en kg: ";
    if (!std::getline(std::cin, campoKg) || !aDecimal(campoKg, kg) || kg <= 0) {
        std::cout << "\nLos kg deben ser un numero mayor a 0." << std::endl;
        return false;
    }
    std::cout << "Total: ";
    if (!std::getline(std::cin, campoTotal) || !aDecimal(campoTotal, total) || total < 0) {
        std::cout << "\nEl total debe ser un numero mayor o igual a 0." << std::endl;
        return false;
    }

    nuevo = Pedido(id, cliente, fecha, tipoCafe, kg, total);
    return true;
}

bool escribirPedido(std::ofstream &salida, const Pedido &p) {
    salida << p.getId() << "," << p.getCliente() << "," << p.getFecha() << ","
           << p.getTipoCafe() << "," << p.getCantidadKg() << "," << p.getTotal() << "\n";
    return !salida.fail();
}

int guardarPedidos(const std::string &archivo, DList<Pedido> &lista) {
    std::ofstream salida(archivo.c_str());
    int guardados = 0;

    if (!salida.is_open()) {
        return -1;
    }

    salida << "id,cliente,fecha,tipoCafe,cantidadKg,total\n";
    DListIterator<Pedido> it(&lista);
    it.begin();
    while (!it.end()) {
        if (!escribirPedido(salida, it())) {
            return -1;
        }
        guardados++;
        ++it;
    }
    salida.close();
    return guardados;
}

int exportarOrdenados(const std::string &archivo, DList<Pedido> &lista) {
    std::ofstream salida(archivo.c_str());
    Sorts<Pedido> ordenador;
    std::vector<Pedido> pedidos = aVector(lista);
    std::vector<Pedido> ordenados = ordenador.mergeSort(pedidos);

    if (!salida.is_open()) {
        return -1;
    }

    salida << "id,cliente,fecha,tipoCafe,cantidadKg,total\n";
    int n = ordenados.size();
    for (int i = 0; i < n; i++) {
        if (!escribirPedido(salida, ordenados[i])) {
            return -1;
        }
    }
    salida.close();
    return n;
}

void mostrarMenu() {
    std::cout << "\n===== Cafe Don Virginio: pedidos =====" << std::endl;
    std::cout << "1. Mostrar pedidos (en orden de registro)" << std::endl;
    std::cout << "2. Mostrar pedidos ordenados por total (Merge Sort)" << std::endl;
    std::cout << "3. Buscar pedido por ID" << std::endl;
    std::cout << "4. Ver pedidos de un cliente" << std::endl;
    std::cout << "5. Ver primer y ultimo pedido registrados" << std::endl;
    std::cout << "6. Agregar un pedido" << std::endl;
    std::cout << "7. Eliminar un pedido por ID" << std::endl;
    std::cout << "8. Guardar pedidos en pedidos.csv" << std::endl;
    std::cout << "9. Exportar reporte ordenado por total (reporte_ordenado.csv)" << std::endl;
    std::cout << "0. Salir" << std::endl;
    std::cout << "Opcion: ";
}

int leerOpcion() {
    std::string linea;
    int opcion;

    if (!std::getline(std::cin, linea)) {
        return 0;
    }
    if (!aEntero(linea, opcion)) {
        return -1;
    }
    return opcion;
}

int main() {
    std::string archivo = "pedidos.csv";
    DList<Pedido> pedidos;
    AVL<IndicePedido> indice;
    int omitidas;
    int cargados;
    int opcion;
    bool sinGuardar = false;

    cargados = cargarPedidos(archivo, pedidos, indice, omitidas);
    if (cargados < 0) {
        std::cout << "No se pudo abrir el archivo: " << archivo << std::endl;
        return 1;
    }
    std::cout << "Se cargaron " << cargados << " pedidos de " << archivo;
    if (omitidas > 0) {
        std::cout << " (" << omitidas << " lineas omitidas por formato invalido)";
    }
    std::cout << std::endl;

    do {
        mostrarMenu();
        opcion = leerOpcion();
        std::cout << std::endl;

        if (opcion == 1) {
            if (pedidos.empty()) {
                std::cout << "No hay pedidos registrados." << std::endl;
            } else {
                imprimirLista(pedidos);
            }
        } else if (opcion == 2) {
            if (pedidos.empty()) {
                std::cout << "No hay pedidos registrados." << std::endl;
            } else {
                std::cout << "[OK] Pedidos ordenados por monto total:\n" << std::endl;
                imprimirOrdenados(pedidos);
            }
        } else if (opcion == 3) {
            std::string linea;
            int id;
            Pedido encontrado;

            std::cout << "ID del pedido: ";
            if (!std::getline(std::cin, linea) || !aEntero(linea, id)) {
                std::cout << "\nEl ID debe ser un numero entero." << std::endl;
            } else if (buscarPorId(indice, id, encontrado)) {
                std::cout << "\n" << encontrado.toString() << std::endl;
            } else {
                std::cout << "\nNo existe un pedido con el ID " << id << "." << std::endl;
            }
        } else if (opcion == 4) {
            std::string texto;

            std::cout << "Nombre del cliente (o parte del nombre): ";
            if (!std::getline(std::cin, texto) || texto.empty()) {
                std::cout << "\nDebes escribir un nombre." << std::endl;
            } else {
                std::cout << std::endl;
                if (pedidosDeCliente(pedidos, texto) == 0) {
                    std::cout << "No se encontraron pedidos para ese cliente." << std::endl;
                }
            }
        } else if (opcion == 5) {
            if (pedidos.empty()) {
                std::cout << "No hay pedidos registrados." << std::endl;
            } else {
                std::cout << "Primero: " << pedidos.getFirst().toString() << std::endl;
                std::cout << "Ultimo:  " << pedidos.getLast().toString() << std::endl;
            }
        } else if (opcion == 6) {
            Pedido nuevo;

            if (leerNuevoPedido(indice, nuevo)) {
                pedidos.add(nuevo);
                indice.add(IndicePedido(nuevo.getId(), nuevo));
                sinGuardar = true;
                std::cout << "\nPedido agregado. Recuerda guardar con la opcion 8." << std::endl;
            }
        } else if (opcion == 7) {
            std::string linea;
            int id;

            std::cout << "ID del pedido a eliminar: ";
            if (!std::getline(std::cin, linea) || !aEntero(linea, id)) {
                std::cout << "\nEl ID debe ser un numero entero." << std::endl;
            } else {
                if (!indice.find(claveDeId(id))) {
                    std::cout << "\nNo existe un pedido con el ID " << id << "." << std::endl;
                } else {
                    pedidos.remove(posicionDeId(pedidos, id));
                    indice.remove(claveDeId(id));
                    sinGuardar = true;
                    std::cout << "\nPedido " << id << " eliminado. Recuerda guardar con la opcion 8." << std::endl;
                }
            }
        } else if (opcion == 8) {
            int guardados = guardarPedidos(archivo, pedidos);
            if (guardados < 0) {
                std::cout << "No se pudo escribir el archivo: " << archivo << std::endl;
            } else {
                sinGuardar = false;
                std::cout << "Se guardaron " << guardados << " pedidos en " << archivo << "." << std::endl;
            }
        } else if (opcion == 9) {
            int exportados = exportarOrdenados("reporte_ordenado.csv", pedidos);
            if (exportados < 0) {
                std::cout << "No se pudo escribir el archivo: reporte_ordenado.csv" << std::endl;
            } else {
                std::cout << "Se exportaron " << exportados << " pedidos a reporte_ordenado.csv." << std::endl;
            }
        } else if (opcion != 0) {
            std::cout << "Opcion invalida." << std::endl;
        }
    } while (opcion != 0);

    if (sinGuardar) {
        std::cout << "Aviso: hay cambios que no se guardaron en " << archivo << "." << std::endl;
    }

    return 0;
}
