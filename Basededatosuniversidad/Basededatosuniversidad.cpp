#include <iostream>
#include <mysql.h>
#include <string>
#include <iomanip>

using namespace std;

// ================== CONEXIÓN GLOBAL ==================
MYSQL* conn;

// ================== CONECTAR A MYSQL ==================
void conectar() {
    conn = mysql_init(0);
    conn = mysql_real_connect(conn, "localhost", "root", "1201", "universidad", 3306, NULL, 0);

    if (conn)
        cout << "\n[OK] Conexion exitosa\n";
    else {
        cout << "\n[ERROR] " << mysql_error(conn) << endl;
        exit(1);
    }
}

// ================== EJECUTAR SQL ==================
void ejecutarSQL(string sql) {
    if (mysql_query(conn, sql.c_str()))
        cout << "\n[ERROR]: " << mysql_error(conn) << endl;
    else
        cout << "[OK] Operacion realizada\n";
}

// ================== SECCIONES ==================
void listarSecciones() {
    mysql_query(conn, "SELECT * FROM secciones");
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n--- SECCIONES ---\n";
    cout << left << setw(5) << "ID" << setw(25) << "NOMBRE" << setw(15) << "JORNADA" << endl;

    while ((row = mysql_fetch_row(res))) {
        cout << setw(5) << row[0] << setw(25) << row[1] << setw(15) << row[2] << endl;
    }
}

void insertarSeccion() {
    string n, j;
    cout << "Nombre: "; cin.ignore(); getline(cin, n);
    cout << "Jornada: "; getline(cin, j);

    ejecutarSQL("INSERT INTO secciones(nombre, jornada) VALUES('" + n + "','" + j + "')");
}

void actualizarSeccion() {
    int id; string n;
    cout << "ID: "; cin >> id;
    cout << "Nuevo nombre: "; cin.ignore(); getline(cin, n);

    ejecutarSQL("UPDATE secciones SET nombre='" + n + "' WHERE id=" + to_string(id));
}

void eliminarSeccion() {
    int id;
    cout << "ID: "; cin >> id;

    ejecutarSQL("DELETE FROM secciones WHERE id=" + to_string(id));
}

void menuSecciones() {
    int op;
    do {
        cout << "\n--- SECCIONES ---\n1.Listar\n2.Agregar\n3.Editar\n4.Eliminar\n5.Volver\nOpcion: ";
        cin >> op;

        switch (op) {
        case 1: listarSecciones(); break;
        case 2: insertarSeccion(); break;
        case 3: actualizarSeccion(); break;
        case 4: eliminarSeccion(); break;
        }
    } while (op != 5);
}

// ================== CURSOS ==================
void listarCursos() {
    mysql_query(conn, "SELECT * FROM cursos");
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n--- CURSOS ---\n";
    cout << left << setw(5) << "ID" << setw(30) << "NOMBRE" << setw(15) << "CODIGO" << endl;

    while ((row = mysql_fetch_row(res))) {
        cout << setw(5) << row[0] << setw(30) << row[1] << setw(15) << row[2] << endl;
    }
}

void insertarCurso() {
    string n, c;
    cout << "Nombre: "; cin.ignore(); getline(cin, n);
    cout << "Codigo: "; cin >> c;

    ejecutarSQL("INSERT INTO cursos(nombre, codigo) VALUES('" + n + "','" + c + "')");
}

void actualizarCurso() {
    int id; string n;
    cout << "ID: "; cin >> id;
    cout << "Nuevo nombre: "; cin.ignore(); getline(cin, n);

    ejecutarSQL("UPDATE cursos SET nombre='" + n + "' WHERE id=" + to_string(id));
}

void eliminarCurso() {
    int id;
    cout << "ID: "; cin >> id;

    ejecutarSQL("DELETE FROM cursos WHERE id=" + to_string(id));
}

void menuCursos() {
    int op;
    do {
        cout << "\n--- CURSOS ---\n1.Listar\n2.Agregar\n3.Editar\n4.Eliminar\n5.Volver\nOpcion: ";
        cin >> op;

        switch (op) {
        case 1: listarCursos(); break;
        case 2: insertarCurso(); break;
        case 3: actualizarCurso(); break;
        case 4: eliminarCurso(); break;
        }
    } while (op != 5);
}

// ================== ALUMNOS ==================
void listarAlumnos() {
    string sql =
        "SELECT a.id, a.nombres, a.apellidos, a.carnet, "
        "IFNULL(c.nombre,'Sin Curso'), IFNULL(s.nombre,'Sin Seccion') "
        "FROM alumnos a "
        "LEFT JOIN alumnos_cursos ac ON a.id=ac.alumno_id "
        "LEFT JOIN cursos c ON ac.curso_id=c.id "
        "LEFT JOIN alumnos_seccion ase ON a.id=ase.alumno_id "
        "LEFT JOIN secciones s ON ase.seccion_id=s.id";

    mysql_query(conn, sql.c_str());
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n--- ALUMNOS ---\n";
    cout << left << setw(5) << "ID" << setw(15) << "NOMBRE"
        << setw(15) << "APELLIDO" << setw(12) << "CARNET"
        << setw(18) << "CURSO" << setw(12) << "SECCION" << endl;

    while ((row = mysql_fetch_row(res))) {
        cout << setw(5) << row[0] << setw(15) << row[1]
            << setw(15) << row[2] << setw(12) << row[3]
            << setw(18) << row[4] << setw(12) << row[5] << endl;
    }
}

void insertarAlumno() {
    string n, a, c;
    cout << "Nombres: "; cin.ignore(); getline(cin, n);
    cout << "Apellidos: "; getline(cin, a);
    cout << "Carnet: "; cin >> c;

    ejecutarSQL("INSERT INTO alumnos(nombres,apellidos,carnet) VALUES('" + n + "','" + a + "','" + c + "')");
}

void actualizarAlumno() {
    int id; string n;
    cout << "ID: "; cin >> id;
    cout << "Nuevo nombre: "; cin.ignore(); getline(cin, n);

    ejecutarSQL("UPDATE alumnos SET nombres='" + n + "' WHERE id=" + to_string(id));
}

void eliminarAlumno() {
    int id;
    cout << "ID: "; cin >> id;

    ejecutarSQL("DELETE FROM alumnos WHERE id=" + to_string(id));
}

void menuAlumnos() {
    int op;
    do {
        cout << "\n--- ALUMNOS ---\n1.Listar\n2.Agregar\n3.Editar\n4.Eliminar\n5.Volver\nOpcion: ";
        cin >> op;

        switch (op) {
        case 1: listarAlumnos(); break;
        case 2: insertarAlumno(); break;
        case 3: actualizarAlumno(); break;
        case 4: eliminarAlumno(); break;
        }
    } while (op != 5);
}

// ================== ASIGNACIONES ==================
void asignarCurso() {
    int a, c;
    cout << "ID Alumno: "; cin >> a;
    cout << "ID Curso: "; cin >> c;

    ejecutarSQL("INSERT INTO alumnos_cursos(alumno_id,curso_id) VALUES(" + to_string(a) + "," + to_string(c) + ")");
}

void asignarSeccion() {
    int a, s;
    cout << "ID Alumno: "; cin >> a;
    cout << "ID Seccion: "; cin >> s;

    ejecutarSQL("INSERT INTO alumnos_seccion(alumno_id,seccion_id) VALUES(" + to_string(a) + "," + to_string(s) + ")");
}

// ================== MENU PRINCIPAL ==================
void menu() {
    int op;
    do {
        cout << "\n==============================\n";
        cout << "   SISTEMA ACADEMICO\n";
        cout << "==============================\n";
        cout << "1. Alumnos\n2. Cursos\n3. Secciones\n4. Asignar Curso\n5. Asignar Seccion\n6. Salir\n";
        cout << "Opcion: ";
        cin >> op;

        switch (op) {
        case 1: menuAlumnos(); break;
        case 2: menuCursos(); break;
        case 3: menuSecciones(); break;
        case 4: asignarCurso(); break;
        case 5: asignarSeccion(); break;
        }
    } while (op != 6);
}

// ================== MAIN ==================
int main() {
    conectar();
    menu();
    mysql_close(conn);
    return 0;
}