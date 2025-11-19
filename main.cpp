#include <iostream>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
using namespace std;

// Funcion gotoxy para centrar menu
void gotoxy(int x, int y){
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Tamaño de los vectores
const int MAX = 10;

// Vectores
int numPago[MAX];
string fecha[MAX];
string horaV[MAX];
string cedula[MAX];
string nombre[MAX];
string apellido1[MAX];
string apellido2[MAX];
int numCaja[MAX];
int tipoServicio[MAX];
string numFactura[MAX];
float montoPagar[MAX];
float montoComision[MAX];
float montoDeducido[MAX];
float montoPagaCliente[MAX];
float vuelto[MAX];

// Contador de pagos
int cont = 0;

// ------------------------------------------------------------
// Inicializar vectores
// ------------------------------------------------------------
void inicializarVectores(){
    for(int i=0;i<MAX;i++){
        numPago[i] = 0;
        fecha[i] = "";
        horaV[i] = "";
        cedula[i] = "";
        nombre[i] = "";
        apellido1[i] = "";
        apellido2[i] = "";
        numCaja[i] = 0;
        tipoServicio[i] = 0;
        numFactura[i] = "";
        montoPagar[i] = 0;
        montoComision[i] = 0;
        montoDeducido[i] = 0;
        montoPagaCliente[i] = 0;
        vuelto[i] = 0;
    }

    cont = 0;
    cout << "\nVectores inicializados...\n\n";
    system("pause");
}

// ------------------------------------------------------------
// Realizar pagos
// ------------------------------------------------------------
void realizarPagos(){
    if(cont == MAX){
        cout << "\nVectores llenos, no se pueden agregar mas pagos.\n";
        system("pause");
        return;
    }

    char seguir = 's';

    while(seguir == 's' || seguir == 'S'){
        if(cont == MAX){
            cout << "\nVectores llenos.\n";
            break;
        }

        numPago[cont] = cont + 1;

        cout << "\nIngrese la fecha: ";
        cin >> fecha[cont];

        cout << "Ingrese la hora: ";
        cin >> horaV[cont];

        cout << "Ingrese la cedula: ";
        cin >> cedula[cont];

        cout << "Ingrese el nombre: ";
        cin >> nombre[cont];

        cout << "Ingrese el primer apellido: ";
        cin >> apellido1[cont];

        cout << "Ingrese el segundo apellido: ";
        cin >> apellido2[cont];

        numCaja[cont] = rand() % 3 + 1;

        cout << "Tipo de servicio (1 Luz, 2 Telefono, 3 Agua): ";
        cin >> tipoServicio[cont];

        cout << "Ingrese numero de factura: ";
        cin >> numFactura[cont];

        cout << "Ingrese monto a pagar: ";
        cin >> montoPagar[cont];

        // Cálculo de comisiones
        if(tipoServicio[cont] == 1) montoComision[cont] = montoPagar[cont] * 0.04;
        if(tipoServicio[cont] == 2) montoComision[cont] = montoPagar[cont] * 0.055;
        if(tipoServicio[cont] == 3) montoComision[cont] = montoPagar[cont] * 0.065;

        montoDeducido[cont] = montoPagar[cont] - montoComision[cont];

        do{
            cout << "Monto paga el cliente: ";
            cin >> montoPagaCliente[cont];

            if(montoPagaCliente[cont] < montoPagar[cont])
                cout << "ERROR: No puede pagar menos que el monto a pagar.\n";

        }while(montoPagaCliente[cont] < montoPagar[cont]);

        vuelto[cont] = montoPagaCliente[cont] - montoPagar[cont];

        cont++;

        cout << "\nDesea ingresar otro pago? (s/n): ";
        cin >> seguir;
    }

    system("pause");
}

// ------------------------------------------------------------
// Consultar pagos
// ------------------------------------------------------------
void consultarPago(){
    int buscar;
    cout << "\nIngrese el numero de pago a consultar: ";
    cin >> buscar;

    bool encontrado = false;

    for(int i=0; i<cont; i++){
        if(numPago[i] == buscar){
            cout << "\n=== Datos del pago ===\n";
            cout << "Fecha: " << fecha[i] << endl;
            cout << "Hora: " << horaV[i] << endl;
            cout << "Cedula: " << cedula[i] << endl;
            cout << "Nombre: " << nombre[i] << " " << apellido1[i] << " " << apellido2[i] << endl;
            cout << "Caja: " << numCaja[i] << endl;
            cout << "Tipo servicio: " << tipoServicio[i] << endl;
            cout << "Factura: " << numFactura[i] << endl;
            cout << "Monto pagar: " << montoPagar[i] << endl;
            cout << "Comision: " << montoComision[i] << endl;
            cout << "Monto deducido: " << montoDeducido[i] << endl;
            cout << "Monto pago cliente: " << montoPagaCliente[i] << endl;
            cout << "Vuelto: " << vuelto[i] << endl;
            encontrado = true;
        }
    }

    if(!encontrado) cout << "\nPago NO encontrado.\n";

    system("pause");
}

// ------------------------------------------------------------
// Modificar pagos
// ------------------------------------------------------------
void modificarPagos(){
    int buscar;
    cout << "\nIngrese el numero de pago a modificar: ";
    cin >> buscar;

    int pos = -1;

    for(int i=0;i<cont;i++){
        if(numPago[i] == buscar){
            pos = i;
            break;
        }
    }

    if(pos == -1){
        cout << "\nPago no encontrado.\n";
        system("pause");
        return;
    }

    int op;
    do{
        system("cls");
        cout << "=== Modificar Pago ===\n";
        cout << "1. Fecha\n2. Hora\n3. Cedula\n4. Nombre\n5. Apellidos\n6. Factura\n7. Monto a pagar\n8. Salir\n";
        cout << "Elija una opcion: ";
        cin >> op;

        switch(op){
        case 1: cout << "Nueva fecha: "; cin >> fecha[pos]; break;
        case 2: cout << "Nueva hora: "; cin >> horaV[pos]; break;
        case 3: cout << "Nueva cedula: "; cin >> cedula[pos]; break;
        case 4: cout << "Nuevo nombre: "; cin >> nombre[pos]; break;
        case 5: cout << "Apellido1: "; cin >> apellido1[pos]; cout << "Apellido2: "; cin >> apellido2[pos]; break;
        case 6: cout << "Nueva factura: "; cin >> numFactura[pos]; break;

        case 7:
            cout << "Nuevo monto pagar: ";
            cin >> montoPagar[pos];

            if(tipoServicio[pos] == 1) montoComision[pos] = montoPagar[pos] * 0.04;
            if(tipoServicio[pos] == 2) montoComision[pos] = montoPagar[pos] * 0.055;
            if(tipoServicio[pos] == 3) montoComision[pos] = montoPagar[pos] * 0.065;

            montoDeducido[pos] = montoPagar[pos] - montoComision[pos];
            break;
        }

    }while(op != 8);

    cout << "\nModificacion finalizada.\n";
    system("pause");
}

// ------------------------------------------------------------
// Eliminar pagos
// ------------------------------------------------------------
void eliminarPagos(){
    int buscar;
    cout << "\nIngrese el numero de pago a eliminar: ";
    cin >> buscar;

    int pos = -1;

    for(int i=0;i<cont;i++){
        if(numPago[i] == buscar){
            pos = i;
            break;
        }
    }

    if(pos == -1){
        cout << "\nPago no encontrado.\n";
        system("pause");
        return;
    }

    char conf;
    cout << "Seguro desea eliminar? (s/n): ";
    cin >> conf;

    if(conf == 's' || conf == 'S'){
        for(int i=pos; i<cont-1; i++){
            numPago[i] = numPago[i+1];
            fecha[i] = fecha[i+1];
            horaV[i] = horaV[i+1];
            cedula[i] = cedula[i+1];
            nombre[i] = nombre[i+1];
            apellido1[i] = apellido1[i+1];
            apellido2[i] = apellido2[i+1];
            numCaja[i] = numCaja[i+1];
            tipoServicio[i] = tipoServicio[i+1];
            numFactura[i] = numFactura[i+1];
            montoPagar[i] = montoPagar[i+1];
            montoComision[i] = montoComision[i+1];
            montoDeducido[i] = montoDeducido[i+1];
            montoPagaCliente[i] = montoPagaCliente[i+1];
            vuelto[i] = vuelto[i+1];
        }
        cont--;
        cout << "\nPago eliminado correctamente.\n";
    } else {
        cout << "\nEl pago NO fue eliminado.\n";
    }

    system("pause");
}

// ------------------------------------------------------------
// Reporte todos los pagos
// ------------------------------------------------------------
void reporteTodos(){
    cout << "\n=== TODOS LOS PAGOS ===\n";

    for(int i=0;i<cont;i++){
        cout << "Pago #" << numPago[i] << " - Monto: " << montoPagar[i] << " - Servicio: " << tipoServicio[i] << endl;
    }

    system("pause");
}

// ------------------------------------------------------------
// Reporte pagos por servicio
// ------------------------------------------------------------
void reportePorServicio(){
    int ts;
    cout << "\nServicio a filtrar (1 Luz, 2 Tel, 3 Agua): ";
    cin >> ts;

    cout << "\n=== PAGOS FILTRADOS ===\n";

    for(int i=0;i<cont;i++){
        if(tipoServicio[i] == ts){
            cout << "Pago #" << numPago[i] << " - Monto: " << montoPagar[i] << endl;
        }
    }

    system("pause");
}

// ------------------------------------------------------------
// Reporte por codigo de caja
// ------------------------------------------------------------
void reporteCaja(){
    int cx;
    cout << "\nCodigo de caja (1-3): ";
    cin >> cx;

    cout << "\n=== PAGOS CAJA " << cx << " ===\n";

    for(int i=0;i<cont;i++){
        if(numCaja[i] == cx){
            cout << "Pago #" << numPago[i] << " - Monto: " << montoPagar[i] << endl;
        }
    }

    system("pause");
}

// ------------------------------------------------------------
// Reporte dinero comisionado
// ------------------------------------------------------------
void reporteComisiones(){
    float c1 = 0, c2 = 0, c3 = 0;
    int n1 = 0, n2 = 0, n3 = 0;

    for(int i=0;i<cont;i++){
        if(tipoServicio[i] == 1){ c1 += montoComision[i]; n1++; }
        if(tipoServicio[i] == 2){ c2 += montoComision[i]; n2++; }
        if(tipoServicio[i] == 3){ c3 += montoComision[i]; n3++; }
    }

    cout << "\n=== DINERO COMISIONADO ===\n";
    cout << "Electricidad: " << c1 << " (" << n1 << " pagos)\n";
    cout << "Telefono: " << c2 << " (" << n2 << " pagos)\n";
    cout << "Agua: " << c3 << " (" << n3 << " pagos)\n";

    system("pause");
}

// ------------------------------------------------------------
// Submenu reportes
// ------------------------------------------------------------
void submenuReportes(){
    int op;

    do{
        system("cls");
        gotoxy(40,3); cout << "=== SUBMENU REPORTES ===";
        gotoxy(40,5); cout << "1. Todos los pagos";
        gotoxy(40,6); cout << "2. Pagos por servicio";
        gotoxy(40,7); cout << "3. Pagos por caja";
        gotoxy(40,8); cout << "4. Dinero comisionado";
        gotoxy(40,9); cout << "5. Regresar";
        gotoxy(40,11); cout << "Elija una opcion: ";
        cin >> op;

        switch(op){
            case 1: reporteTodos(); break;
            case 2: reportePorServicio(); break;
            case 3: reporteCaja(); break;
            case 4: reporteComisiones(); break;
        }

    }while(op != 5);
}


// ------------------------------------------------------------
// MENÚ PRINCIPAL
// ------------------------------------------------------------
int main(){
    int op;

    do{
        system("cls");

        gotoxy(40,3); cout << "=== MENU PRINCIPAL ===";
        gotoxy(40,5); cout << "1. Inicializar Vectores";
        gotoxy(40,6); cout << "2. Realizar Pagos";
        gotoxy(40,7); cout << "3. Consultar Pagos";
        gotoxy(40,8); cout << "4. Modificar Pagos";
        gotoxy(40,9); cout << "5. Eliminar Pagos";
        gotoxy(40,10); cout << "6. Submenu Reportes";
        gotoxy(40,11); cout << "7. Salir";
        gotoxy(40,13); cout << "Elija una opcion: ";
        cin >> op;

        switch(op){
            case 1: inicializarVectores(); break;
            case 2: realizarPagos(); break;
            case 3: consultarPago(); break;
            case 4: modificarPagos(); break;
            case 5: eliminarPagos(); break;
            case 6: submenuReportes(); break;
        }

    }while(op != 7);

    return 0;
}

