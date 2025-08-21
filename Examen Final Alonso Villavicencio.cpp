#include <iostream>
#include <string>
#include <vector>
#include <limits> // para limpiar cin

using namespace std;

// ===================== clase para el empleado =====================
class Empleado {
private:
    string carnet;
    string nombre;
    string fechaNacimiento;
    string categoria;
    double salario;
    string direccion;
    string telefono;
    string correo;

public:
    Empleado() {}
    Empleado(string c, string n, string f, string cat, double s,
             string dir, string tel, string mail)
        : carnet(c), nombre(n), fechaNacimiento(f),
          categoria(cat), salario(s),
          direccion(dir), telefono(tel), correo(mail) {}

    string getCarnet() const { return carnet; }
    void mostrar() const {
        cout << "Carnet: " << carnet << "\n"
             << "Nombre: " << nombre << "\n"
             << "Fecha Nacimiento: " << fechaNacimiento << "\n"
             << "Categoria: " << categoria << "\n"
             << "Salario: " << salario << "\n"
             << "Direccion: " << direccion << "\n"
             << "Telefono: " << telefono << "\n"
             << "Correo: " << correo << "\n";
    }
};

// ===================== calse para el protecto =====================
class Proyecto {
private:
    string codigo;
    string nombre;
    string fechaInicio;
    string fechaFin;

public:
    Proyecto() {}
    Proyecto(string c, string n, string fi, string ff)
        : codigo(c), nombre(n), fechaInicio(fi), fechaFin(ff) {}

    string getCodigo() const { return codigo; }
    void mostrar() const {
        cout << "Codigo: " << codigo << "\n"
             << "Nombre: " << nombre << "\n"
             << "Fecha inicio: " << fechaInicio << "\n"
             << "Fecha fin: " << fechaFin << "\n";
    }
};

// ===================== calse gestor para asignaciones entre empleados y proyectos =====================
class Gestor {
private:
    vector<pair<string, string> > asignaciones; // carnet - codigo proyecto

public:
    void asignar(const Empleado &e, const Proyecto &p) {
        asignaciones.push_back(make_pair(e.getCarnet(), p.getCodigo()));
        cout << "Asignacion realizada.\n";
    }

    void mostrar() const {
        cout << "\n=== Asignaciones ===\n";
        for (size_t i = 0; i < asignaciones.size(); i++) {
            cout << "Empleado: " << asignaciones[i].first
                 << " -> Proyecto: " << asignaciones[i].second << "\n";
        }
        if (asignaciones.empty()) cout << "No hay asignaciones.\n";
    }
};

// ===================== FUnciones axus =====================
Empleado crearEmpleado() {
    string c, n, f, cat, dir, tel, mail;
    double sal;

    cout << "Carnet: "; getline(cin, c);
    cout << "Nombre: "; getline(cin, n);
    cout << "Fecha nacimiento (YYYY-MM-DD): "; getline(cin, f);
    cout << "Categoria: "; getline(cin, cat);

    do {
        cout << "Salario: ";
        cin >> sal;
        if (cin.fail() || sal < 0) {
            cout << "Error: salario invalido. Intente de nuevo.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            sal = -1;
        }
    } while (sal < 0);

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpiar buffer

    cout << "Direccion: "; getline(cin, dir);
    cout << "Telefono: "; getline(cin, tel);
    cout << "Correo: "; getline(cin, mail);

    return Empleado(c, n, f, cat, sal, dir, tel, mail);
}

Proyecto crearProyecto() {
    string c, n, fi, ff;
    cout << "Codigo: "; getline(cin, c);
    cout << "Nombre: "; getline(cin, n);
    cout << "Fecha inicio: "; getline(cin, fi);
    cout << "Fecha fin: "; getline(cin, ff);
    return Proyecto(c, n, fi, ff);
}

Empleado* buscarEmpleado(vector<Empleado> &empleados, const string &carnet) {
    for (size_t i = 0; i < empleados.size(); i++) {
        if (empleados[i].getCarnet() == carnet) return &empleados[i];
    }
    return 0;
}

Proyecto* buscarProyecto(vector<Proyecto> &proyectos, const string &codigo) {
    for (size_t i = 0; i < proyectos.size(); i++) {
        if (proyectos[i].getCodigo() == codigo) return &proyectos[i];
    }
    return 0;
}

// ===================== Principal =====================
int main() {
    vector<Empleado> empleados;
    vector<Proyecto> proyectos;
    Gestor gestor;

    int opcion;
    do {
        cout << "\n===== MENU =====\n"
             << "1. Registrar empleado\n"
             << "2. Registrar proyecto\n"
             << "3. Asignar empleado a proyecto\n"
             << "4. Mostrar empleados\n"
             << "5. Mostrar proyectos\n"
             << "6. Mostrar asignaciones\n"
             << "0. Salir\n"
             << "Opcion: ";
        cin >> opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (opcion == 1) {
            empleados.push_back(crearEmpleado());
        } else if (opcion == 2) {
            proyectos.push_back(crearProyecto());
        } else if (opcion == 3) {
            string carnet, codigo;	
            cout << "Carnet empleado: "; getline(cin, carnet);
            cout << "Codigo proyecto: "; getline(cin, codigo);

            Empleado* e = buscarEmpleado(empleados, carnet);
            Proyecto* p = buscarProyecto(proyectos, codigo);

            if (e && p) gestor.asignar(*e, *p);
            else cout << "Empleado o proyecto no encontrado.\n";
        } else if (opcion == 4) {
            cout << "\n=== Empleados ===\n";
            for (size_t i = 0; i < empleados.size(); i++) {
                empleados[i].mostrar();
                cout << "----------------\n";
            }
            if (empleados.empty()) cout << "No hay empleados registrados.\n";
        } else if (opcion == 5) {
            cout << "\n=== Proyectos ===\n";
            for (size_t i = 0; i < proyectos.size(); i++) {
                proyectos[i].mostrar();
                cout << "----------------\n";
            }
            if (proyectos.empty()) cout << "No hay proyectos registrados.\n";
        } else if (opcion == 6) {
            gestor.mostrar();
        }
    } while (opcion != 0);

    return 0;
}

