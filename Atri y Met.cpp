#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>
using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#endif
}
void pauseConsole() {
#ifdef _WIN32
    system("pause");
#else
    cout << "Presione ENTER para continuar...";
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
#endif
}

class Paciente {
public:
    string cedula;
    string nombre;
    string telefono;
    string direccion;
    string correo;
    bool usado;
    Paciente() : cedula(""), nombre(""), telefono(""), direccion(""), correo(""), usado(false) {}
    void mostrarLinea() const {
        cout << "Cedula: " << cedula << " | Nombre: " << nombre << "\n";
    }
};

class Medico {
public:
    int id;
    string nombre;
    string especialidad;
    bool usado;
    Medico() : id(0), nombre(""), especialidad(""), usado(false) {}
    void mostrarLinea() const {
        cout << "ID: " << id << " | Nombre: " << nombre << " | Esp: " << especialidad << "\n";
    }
};

class Cita {
public:
    int id;
    string cedulaPaciente;
    int idMedico;
    string fecha;
    string motivo;
    bool asistio;
    bool usado;
    Cita() : id(0), cedulaPaciente(""), idMedico(0), fecha(""), motivo(""), asistio(false), usado(false) {}
    void mostrarLinea() const {
        cout << "ID cita: " << id
             << " | Paciente: " << cedulaPaciente
             << " | MedicoID: " << idMedico
             << " | Fecha: " << fecha
             << " | Asistio: " << (asistio ? "Si" : "No") << "\n";
    }
};

class RegistroMedico {
public:
    int id;
    string cedulaPaciente;
    string fecha;
    string diagnostico;
    string tratamiento;
    string notas;
    bool usado;
    RegistroMedico() : id(0), cedulaPaciente(""), fecha(""), diagnostico(""), tratamiento(""), notas(""), usado(false) {}
    void mostrarResumen() const {
        cout << "ID: " << id << " | Paciente: " << cedulaPaciente << " | Fecha: " << fecha << "\n";
        cout << " Diagnostico: " << diagnostico << "\n Tratamiento: " << tratamiento << "\n Notas: " << notas << "\n";
    }
};

class Sistema {
private:
    vector<Paciente> pacientes;
    vector<Medico> medicos;
    vector<Cita> citas;
    vector<RegistroMedico> registros;
    int nextMedicoId;
    int nextCitaId;
    int nextRegistroId;

public:
    Sistema() : nextMedicoId(1), nextCitaId(1), nextRegistroId(1) {
        pacientes.reserve(100);
        medicos.reserve(100);
        citas.reserve(100);
        registros.reserve(100);
    }

    void registrarPaciente() {
        Paciente p;
        cout << "Cedula: ";
        cin >> p.cedula;
        cin.ignore();
        cout << "Nombre: ";
        getline(cin, p.nombre);
        cout << "Telefono: ";
        getline(cin, p.telefono);
        cout << "Direccion: ";
        getline(cin, p.direccion);
        cout << "Correo: ";
        getline(cin, p.correo);
        p.usado = true;
        pacientes.push_back(p);
        cout << "Paciente registrado.\n";
    }

    void listarPacientes() const {
        cout << "\n--- Lista de Pacientes ---\n";
        for (size_t i = 0; i < pacientes.size(); ++i) if (pacientes[i].usado) pacientes[i].mostrarLinea();
    }

    int buscarPacientePorCedula(const string &ced) const {
        for (size_t i = 0; i < pacientes.size(); ++i)
            if (pacientes[i].usado && pacientes[i].cedula == ced) return (int)i;
        return -1;
    }

    void registrarMedico() {
        Medico m;
        m.id = nextMedicoId++;
        cin.ignore();
        cout << "Nombre del medico: ";
        getline(cin, m.nombre);
        cout << "Especialidad: ";
        getline(cin, m.especialidad);
        m.usado = true;
        medicos.push_back(m);
        cout << "Medico registrado con ID: " << m.id << "\n";
    }

    void listarMedicos() const {
        cout << "\n--- Lista de Medicos ---\n";
        for (size_t i = 0; i < medicos.size(); ++i) if (medicos[i].usado) medicos[i].mostrarLinea();
    }

    int buscarMedicoPorId(int id) const {
        for (size_t i = 0; i < medicos.size(); ++i)
            if (medicos[i].usado && medicos[i].id == id) return (int)i;
        return -1;
    }

    void agendarCita() {
        Cita c;
        c.id = nextCitaId++;
        cout << "Cedula del paciente: ";
        cin >> c.cedulaPaciente;
        cout << "ID del medico: ";
        cin >> c.idMedico;
        cin.ignore();
        cout << "Fecha (dd-mm-aaaa): ";
        getline(cin, c.fecha);
        cout << "Motivo: ";
        getline(cin, c.motivo);
        c.usado = true;
        citas.push_back(c);
        cout << "Cita agendada con ID: " << c.id << "\n";
    }

    void listarCitas() const {
        cout << "\n--- Lista de Citas ---\n";
        for (size_t i = 0; i < citas.size(); ++i) if (citas[i].usado) citas[i].mostrarLinea();
    }

    void marcarAsistencia() {
        int id;
        cout << "ID de la cita a marcar: ";
        cin >> id;
        for (size_t i = 0; i < citas.size(); ++i) {
            if (citas[i].usado && citas[i].id == id) {
                citas[i].asistio = true;
                cout << "Asistencia marcada para la cita " << id << "\n";
                return;
            }
        }
        cout << "Cita no encontrada.\n";
    }

    void agregarRegistro() {
        RegistroMedico r;
        r.id = nextRegistroId++;
        cout << "Cedula del paciente: ";
        cin >> r.cedulaPaciente;
        cin.ignore();
        cout << "Fecha: ";
        getline(cin, r.fecha);
        cout << "Diagnostico: ";
        getline(cin, r.diagnostico);
        cout << "Tratamiento: ";
        getline(cin, r.tratamiento);
        cout << "Notas: ";
        getline(cin, r.notas);
        r.usado = true;
        registros.push_back(r);
        cout << "Registro medico añadido.\n";
    }

    void verHistorialPaciente() {
        string ced;
        cout << "Ingrese cedula del paciente: ";
        cin >> ced;
        cout << "\n--- Historial Clinico de " << ced << " ---\n";
        bool found = false;
        for (size_t i = 0; i < registros.size(); ++i) {
            if (registros[i].usado && registros[i].cedulaPaciente == ced) {
                registros[i].mostrarResumen();
                found = true;
            }
        }
        if (!found) cout << "No hay registros para ese paciente.\n";
    }

    void menuPacientes() {
        int op;
        do {
            clearScreen();
            cout << "=== MENU PACIENTES ===\n";
            cout << "1. Registrar paciente\n";
            cout << "2. Listar pacientes\n";
            cout << "3. Buscar paciente por cedula\n";
            cout << "0. Volver\n";
            cout << "Seleccione: ";
            cin >> op;
            switch (op) {
                case 1: registrarPaciente(); break;
                case 2: listarPacientes(); break;
                case 3: {
                    string ced;
                    cout << "Ingrese cedula: ";
                    cin >> ced;
                    int idx = buscarPacientePorCedula(ced);
                    if (idx != -1) {
                        cout << "Paciente encontrado: \n";
                        pacientes[idx].mostrarLinea();
                    } else cout << "Paciente no encontrado.\n";
                } break;
            }
            pauseConsole();
        } while (op != 0);
    }

    void menuMedicos() {
        int op;
        do {
            clearScreen();
            cout << "=== MENU MEDICOS ===\n";
            cout << "1. Registrar médico\n";
            cout << "2. Listar médicos\n";
            cout << "0. Volver\n";
            cout << "Seleccione: ";
            cin >> op;
            switch (op) {
                case 1: registrarMedico(); break;
                case 2: listarMedicos(); break;
            }
            pauseConsole();
        } while (op != 0);
    }

    void menuCitas() {
        int op;
        do {
            clearScreen();
            cout << "=== MENU CITAS ===\n";
            cout << "1. Agendar cita\n";
            cout << "2. Listar citas\n";
            cout << "3. Marcar asistencia\n";
            cout << "0. Volver\n";
            cout << "Seleccione: ";
            cin >> op;
            switch (op) {
                case 1: agendarCita(); break;
                case 2: listarCitas(); break;
                case 3: marcarAsistencia(); break;
            }
            pauseConsole();
        } while (op != 0);
    }

    void menuHistorial() {
        int op;
        do {
            clearScreen();
            cout << "=== MENU HISTORIAL MEDICO ===\n";
            cout << "1. Agregar registro\n";
            cout << "2. Ver historial por paciente\n";
            cout << "0. Volver\n";
            cout << "Seleccione: ";
            cin >> op;
            switch (op) {
                case 1: agregarRegistro(); break;
                case 2: verHistorialPaciente(); break;
            }
            pauseConsole();
        } while (op != 0);
    }

    void menuPrincipal() {
        int opcion;
        do {
            clearScreen();
            cout << "=========== SISTEMA MEDICO (CLASES) ===========\n";
            cout << "1. Gestión de Pacientes\n";
            cout << "2. Gestión de Medicos\n";
            cout << "3. Gestión de Citas\n";
            cout << "4. Historial Médico\n";
            cout << "0. Salir\n";
            cout << "Seleccione una opcion: ";
            cin >> opcion;
            switch (opcion) {
                case 1: menuPacientes(); break;
                case 2: menuMedicos(); break;
                case 3: menuCitas(); break;
                case 4: menuHistorial(); break;
                case 0: cout << "Saliendo...\n"; break;
                default: cout << "Opcion invalida.\n"; pauseConsole();
            }
        } while (opcion != 0);
    }
};

int main() {
    Sistema sys;
    sys.menuPrincipal();
    return 0;
}

