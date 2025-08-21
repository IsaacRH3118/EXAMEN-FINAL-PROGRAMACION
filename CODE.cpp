#include <iostream>
using namespace std;

class Asignacion {
private:
    int idEmpleado;
    int idProyecto;
    string fechaAsignacion;

public:
    Asignacion(int idEmp, int idProy, string fecha) {
        idEmpleado = idEmp;
        idProyecto = idProy;
        fechaAsignacion = fecha;
    }

    int getIdEmpleado() const { return idEmpleado; }
    int getIdProyecto() const { return idProyecto; }
    string getFechaAsignacion() const { return fechaAsignacion; }

    void mostrarInfo() const {
        cout << "Empleado ID: " << idEmpleado << " | Proyecto ID: " << idProyecto 
             << " | Fecha: " << fechaAsignacion << endl;
    }
};

class SistemaGestion {
private:
    static Asignacion* asignaciones[1000];
    static int totalAsignaciones;

public:
    static bool asignarEmpleadoAProyecto(int idEmpleado, int idProyecto, string fechaActual) {
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignaciones[i]->getIdEmpleado() == idEmpleado && 
                asignaciones[i]->getIdProyecto() == idProyecto) {
                cout << "Error. Este empleado ya esta asignado a este proyecto" << endl;
                return false;
            }
        }
        
        asignaciones[totalAsignaciones] = new Asignacion(idEmpleado, idProyecto, fechaActual);
        totalAsignaciones++;
        
        cout << "Asignacion exitosa: Empleado " << idEmpleado << " al Proyecto " << idProyecto << endl;
        return true;
    }

    static void listarEmpleadosDelProyecto(int idProyecto) {
        cout << "\n=== Empleados Asignados al Proyecto " << idProyecto << " ===" << endl;
        bool encontrado = false;
        
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignaciones[i]->getIdProyecto() == idProyecto) {
                asignaciones[i]->mostrarInfo();
                encontrado = true;
            }
        }
        
        if (!encontrado) {
            cout << "No hay empleados asignados a este proyecto" << endl;
        }
        cout << "=============================================" << endl;
    }

    static void listarProyectosDelEmpleado(int idEmpleado) {
        cout << "\n=== Proyectos del Empleado " << idEmpleado << " ===" << endl;
        bool encontrado = false;
        
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignaciones[i]->getIdEmpleado() == idEmpleado) {
                asignaciones[i]->mostrarInfo();
                encontrado = true;
            }
        }
        
        if (!encontrado) {
            cout << "Este empleado no tiene proyectos asignados" << endl;
        }
        cout << "==========================================" << endl;
    }

    static void mostrarTodasAsignaciones() {
        cout << "\n=== Todas las Asignaciones ===" << endl;
        for (int i = 0; i < totalAsignaciones; i++) {
            asignaciones[i]->mostrarInfo();
        }
        cout << "Total: " << totalAsignaciones << " asignaciones" << endl;
        cout << "===============================" << endl;
    }
};

Asignacion* SistemaGestion::asignaciones[1000];
int SistemaGestion::totalAsignaciones = 0;


class Proyecto {
private:
    int codigo;
    string nombre;
    string fechaInicio;
    string fechaFinalizacion;
    
    static string nombresRegistrados[100];
    static int totalNombres;

    bool nombreEsUnico(const string& nom) {
        for (int i = 0; i < totalNombres; i++) {
            if (nombresRegistrados[i] == nom) {
                return false;
            }
        }
        return true;
    }

public:
    Proyecto(int codigo, string nombre, string fechaInicio, string fechaFinalizacion) {
        if (!nombreEsUnico(nombre)) {
            cout << "Error. El nombre del proyecto ya existe" << endl;
            return;
        }
        
        this->codigo = codigo;
        this->nombre = nombre;
        this->fechaInicio = fechaInicio;
        this->fechaFinalizacion = fechaFinalizacion;
        
        nombresRegistrados[totalNombres] = nombre;
        totalNombres++;
        
        cout << "Proyecto creado exitosamente: " << nombre << endl;
    }

    int getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    string getFechaInicio() const { return fechaInicio; }
    string getFechaFinalizacion() const { return fechaFinalizacion; }

    void setNombre(string nuevoNombre) {
        if (nombreEsUnico(nuevoNombre)) {
            nombre = nuevoNombre;
        } else {
            cout << "Error. El nombre del proyecto ya existe" << endl;
        }
    }

    void setFechaInicio(string nuevaFecha) {
        fechaInicio = nuevaFecha;
    }

    void setFechaFinalizacion(string nuevaFecha) {
        fechaFinalizacion = nuevaFecha;
    }

    void mostrarInfo() const {
        cout << "\n=== Informacion del proyecto ===" << endl;
        cout << "Codigo: " << codigo << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Fecha de Inicio: " << fechaInicio << endl;
        cout << "Fecha de Finalizacion: " << fechaFinalizacion << endl;
        cout << "=================================" << endl;
    }
};

string Proyecto::nombresRegistrados[100];
int Proyecto::totalNombres = 0;

class Empleado {
private:
    int carnet;
    string nombre;
    string fechaNacimiento;
    string categoria;
    double salario;
    string direccion;
    string telefono;
    string correo;
    
    static string correosRegistrados[100];
    static int totalCorreos;

   bool esMayorDeEdad(const string& fechaNac) {
    int anio;
    string anioStr = fechaNac.substr(6, 4);
    anio = 0;
    for (int j = 0; j < 4; j++) {
        anio = anio * 10 + (anioStr[j] - '0');
    }
    return (2024 - anio) >= 18;
}

    bool correoEsUnico(const string& email) {
        for (int i = 0; i < totalCorreos; i++) {
            if (correosRegistrados[i] == email) {
                return false;
            }
        }
        return true;
    }

public:
    Empleado(int carnet, string nombre, string fechaNacimiento, string categoria, 
             double salario, string direccion, string telefono, string correo) {
        
        if (!esMayorDeEdad(fechaNacimiento)) {
            cout << "Error. El empleado debe ser mayor de edad" << endl;
            return;
        }
        
        if (categoria != "Administrador" && categoria != "Operario" && categoria != "Peon") {
            cout << "Error. Categoria debe ser 'Administrador', 'Operario' o 'Peon'" << endl;
            return;
        }
        
        if (salario < 250000 || salario > 500000) {
            if (salario == 0) {
                this->salario = 250000;
            } else {
                cout << "Error. Salario debe estar entre 250,000 y 500,000" << endl;
                return;
            }
        } else {
            this->salario = salario;
        }
        
        if (!correoEsUnico(correo)) {
            cout << "Error. El correo electronico ya esta registrado" << endl;
            return;
        }
        
        if (direccion == "") {
            this->direccion = "San Jose";
        } else {
            this->direccion = direccion;
        }
        
        this->carnet = carnet;
        this->nombre = nombre;
        this->fechaNacimiento = fechaNacimiento;
        this->categoria = categoria;
        this->telefono = telefono;
        this->correo = correo;
        
        correosRegistrados[totalCorreos] = correo;
        totalCorreos++;
        
        cout << "Empleado creado exitosamente: " << nombre << endl;
    }

    int getCarnet() const { return carnet; }
    string getNombre() const { return nombre; }
    string getFechaNacimiento() const { return fechaNacimiento; }
    string getCategoria() const { return categoria; }
    double getSalario() const { return salario; }
    string getDireccion() const { return direccion; }
    string getTelefono() const { return telefono; }
    string getCorreo() const { return correo; }

    void setSalario(double nuevoSalario) {
        if (nuevoSalario >= 250000 && nuevoSalario <= 500000) {
            salario = nuevoSalario;
        } else {
            cout << "Error. Salario debe estar entre 250,000 y 500,000" << endl;
        }
    }

    void setCategoria(string nuevaCategoria) {
        if (nuevaCategoria == "Administrador" || nuevaCategoria == "Operario" || nuevaCategoria == "Peon") {
            categoria = nuevaCategoria;
        } else {
            cout << "Error. Categoria debe ser 'Administrador', 'Operario' o 'Peon'" << endl;
        }
    }

    void setDireccion(string nuevaDireccion) {
        if (nuevaDireccion == "") {
            direccion = "San Jose";
        } else {
            direccion = nuevaDireccion;
        }
    }

    void mostrarInfo() const {
        cout << "\n=== Informacion del empleado ===" << endl;
        cout << "Carnet: " << carnet << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Fecha de Nacimiento: " << fechaNacimiento << endl;
        cout << "Categoria: " << categoria << endl;
        cout << "Salario: " << salario << endl;
        cout << "Direccion: " << direccion << endl;
        cout << "Telefono: " << telefono << endl;
        cout << "Correo: " << correo << endl;
        cout << "=================================" << endl;
    }
};

string Empleado::correosRegistrados[100];
int Empleado::totalCorreos = 0;

int main() {
    cout << "=== Sistema de gestion ===" << endl;
    
    Empleado emp1(1001, "Juan Perez", "15/05/1990", "Administrador", 300000, "", "8888-9999", "juan@email.com");
    Empleado emp2(1002, "Maria Lopez", "20/08/1985", "Operario", 280000, "Cartago", "7777-6666", "maria@email.com");
    Empleado emp3(1003, "Carlos Ruiz", "10/12/1995", "Peon", 250000, "Alajuela", "6666-5555", "carlos@email.com");
    
    Proyecto proy1(1, "Edificio Central", "01/01/2024", "31/12/2024");
    Proyecto proy2(2, "Puente Norte", "01/03/2024", "30/06/2024");
    Proyecto proy3(3, "Carretera Sur", "01/05/2024", "31/08/2024");
    
    cout << "\n=== Asignaciones ===" << endl;
    SistemaGestion::asignarEmpleadoAProyecto(1001, 1, "15/01/2024");
    SistemaGestion::asignarEmpleadoAProyecto(1002, 1, "15/01/2024");
    SistemaGestion::asignarEmpleadoAProyecto(1003, 1, "16/01/2024");
    SistemaGestion::asignarEmpleadoAProyecto(1001, 2, "20/01/2024");
    SistemaGestion::asignarEmpleadoAProyecto(1002, 3, "25/01/2024");
    
    SistemaGestion::asignarEmpleadoAProyecto(1001, 1, "30/01/2024");
    
    SistemaGestion::mostrarTodasAsignaciones();
    
    SistemaGestion::listarEmpleadosDelProyecto(1);
    SistemaGestion::listarEmpleadosDelProyecto(2);
    
    SistemaGestion::listarProyectosDelEmpleado(1001);
    SistemaGestion::listarProyectosDelEmpleado(1002);
    
    emp1.mostrarInfo();
    emp2.mostrarInfo();
    proy1.mostrarInfo();
    proy2.mostrarInfo();
    
    cout << "=== FIN PROGRAMA ===" << endl;
    return 0;
}
