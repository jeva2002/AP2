#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Cita {
	private:
		int codigo;
		string nombre_paciente;
		string fecha_cita;
		
	public: 	
		Cita* siguiente_cita;
		
		Cita(int codigo, string nombre_paciente, string fecha_cita) {
			this->codigo = codigo;
			this->nombre_paciente = nombre_paciente; 
			this->fecha_cita = fecha_cita;
			
			siguiente_cita = NULL;
		}
		
		int get_codigo(){
			return codigo;			
		}
		
		string get_paciente(){
			return nombre_paciente;			
		}
		
		string get_fecha_cita(){
			return fecha_cita;			
		}
		
		void set_paciente(string nombre_paciente){
			this->nombre_paciente = nombre_paciente;
		}
		
		void set_fecha_cita(string fecha_cita){
			this->fecha_cita = fecha_cita;
		}
};

class RegistroCitas {
	private:
		Cita* cabeza;
		
	public: 
		RegistroCitas(){
			cabeza = NULL;
		}
		
		Cita* buscar_cita(int codigo){
			Cita* temp = cabeza;
			
			while(temp){
				if(temp->get_codigo() == codigo){
					return temp;
				}
				
				temp = temp->siguiente_cita;
			}
			
			return NULL;
		}
		
		bool mostrar_citas() {
			Cita* temp = cabeza;
			
			if(!temp){
				return false;
			}
			
			cout << "Registro de Citas: " << endl;
			
			while(temp){
				cout << endl << "	Código: " << temp->get_codigo() << ", " << endl
					<< "	Paciente: " << temp->get_paciente() << ", " << endl
					<< "	Fecha: " << temp->get_fecha_cita() << endl;
				
				temp = temp->siguiente_cita;
			}
			
			return true;
		}
		
		bool agregar_cita(int codigo, string nombre_paciente, string fecha_cita){
			Cita* nueva_cita = new Cita(codigo, nombre_paciente, fecha_cita);
		
			if(!cabeza || codigo > cabeza->get_codigo()){	
				nueva_cita->siguiente_cita = cabeza;
				cabeza = nueva_cita;
			} else if(buscar_cita(codigo)) {	
				return false;				
			} else {		
				Cita* temp = cabeza; 
									
				while(temp->siguiente_cita && codigo < temp->siguiente_cita->get_codigo()){								
					temp = temp->siguiente_cita;
				}
				
				nueva_cita->siguiente_cita = temp->siguiente_cita;
				temp->siguiente_cita = nueva_cita;
			}
			
			return true;
		}
		
		bool modificar_cita(Cita* cita, string nombre_paciente, string fecha_cita){		
			if(cita){
				cita->set_paciente(nombre_paciente);
				cita->set_fecha_cita(fecha_cita);
				
				return true;
			}
			
			return false;
		}
		
		bool eliminar_cita(int codigo){
			Cita* cita = buscar_cita(codigo);
			Cita* temp = cabeza;
			
			if(!cita){
				return false;
			} else if (cita == cabeza) {
				cabeza = cabeza->siguiente_cita;
			} else {
				while(temp->siguiente_cita != cita){
					temp = temp->siguiente_cita;
				}
				
				temp->siguiente_cita = cita->siguiente_cita;
				
				delete cita;			
			}
						
			return true;
		}
		
		int obtener_ultimo_codigo() {	
			if(cabeza){
				return cabeza->get_codigo();
			}	
			return 0;
		}
};

class Menu{
	private:
		RegistroCitas registro;
		
		void mostrar_citas(){
			if(!registro.mostrar_citas()){
				cout << "No hay citas programadas." << endl;
			}
		}
		
		void buscar_cita(){
			Cita* cita;
			int codigo;
			
			cout << "Ingresa el código de la cita que quieres buscar: " << endl;
			cin >> codigo;
			
			cita = registro.buscar_cita(codigo);
			
			if(cita){
				cout << "Código: " << cita->get_codigo() << ", " << endl
					<< "Paciente: " << cita->get_paciente() << ", " << endl
					<< "Fecha Cita: " << cita->get_fecha_cita() << endl;
			} else {
				cout << "No se ha encontrado la cita." << endl;
			}
		}
		
		void programar_cita(){	
			int codigo = ingresar_codigo();
			string nombres = ingresar_nombres();
			string fecha_cita = ingresar_fecha();
			
			if(registro.agregar_cita(codigo, nombres, fecha_cita)){
				cout << "Se ha programado correctamente la cita con el codigo " << codigo << "." << endl;
			} else {
				cout << "Ha ocurrido un error al agregar el código." << endl;
			}
		}
		
		void reprogramar_cita(){
			int codigo;
			Cita* cita;
			
			cout << "Ingresa el código de la cita a reprogramar: " << endl;
			cin >> codigo;
			
			cita = registro.buscar_cita(codigo);
			
			if(cita){
				registro.modificar_cita(cita, cita->get_paciente(), ingresar_fecha());
			} else {
				cout << "No existe una cita para el código " << codigo << "."<< endl;
			}
		}
		
		void corregir_nombre_paciente(){
			int codigo;
			Cita* cita;
			
			cout << "Ingresa el código de la cita a corregir: " << endl;
			cin >> codigo;
			
			cita = registro.buscar_cita(codigo);
			
			if(cita){
				registro.modificar_cita(cita, ingresar_nombres(), cita->get_fecha_cita());
			} else {
				cout << "No existe una cita para el código " << codigo << "."<< endl;
			}
		}
		
		void eliminar_cita(){
			int codigo;
			
			cout << "Ingresa el código de la cita a eliminar: " << endl;
			cin >> codigo;
			
			if(registro.eliminar_cita(codigo)){
				cout << "Se ha eliminado correctamente la cita con el código " << codigo << "." << endl;
			} else {
				cout << "No hay un registro con tal código";
			}
		}
		
		int ingresar_codigo() {
			int codigo, ultimo_codigo = registro.obtener_ultimo_codigo();
			char ingresar_codigo;
			bool codigo_disponible;
			
			while(ingresar_codigo != 'N' && ingresar_codigo != 'S'){
				if(ingresar_codigo && (ingresar_codigo != 'N' && ingresar_codigo != 'S')){
					cout << "Debes seleccionar alguna de las opciones disponibles..." << endl;
				}
				
				cout << "¿Deseas ingresar manualmente un código? (S/N)" << endl;
				cin >> ingresar_codigo;	
			}
			
			if(ingresar_codigo == 'S'){
				while(!codigo_disponible){
					cout << "Ingresa el código (número entero). Se recomienda un número por encima de " << ultimo_codigo << endl;
					cin >> codigo;
				
					if(registro.buscar_cita(codigo)){
						cout << "El código ingresado ya está siendo utilizado ." << endl;
					} else {
						codigo_disponible = true;
					}
				}
			} else {
				codigo = ultimo_codigo + 1;
			}
			
			return codigo;
		}
		
		string ingresar_nombres() {
			string nombre; 
			string apellido; 
			
			cout << "Ingresa los apellidos del paciente: " << endl;
			cin >> apellido;
			
			cout << "Ingresa los nombres del paciente: " << endl;
			cin >> nombre;
			
			return nombre + " " + apellido;
		}
		
		string ingresar_fecha(){
			string dia; 
			string mes;
			string anio; 
			
			cout << "Ingresa el año de la cita: " << endl;
			cin >> anio;
	
			cout << "Ingresa el mes de la cita: " << endl;
			cin >> mes;
						
			cout << "Ingresa el día de la cita: " << endl;
			cin >> dia;	
			
			return anio + "-" + mes + "-" + dia;
		}
	
	public:
		void iniciar_menu() {
			cout << "Bienvenido al Registro de Citas!";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Mostrar todas las citas" << endl
					<< "	2. Buscar cita" << endl
					<< "	3. Insertar cita" << endl
					<< "	4. Reprogramar cita" << endl
					<< "	5. Corregir nombre paciente" << endl
					<< "	6. Eliminar cita" << endl
					<< "	7. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						mostrar_citas();
						break;
					case 2:
						buscar_cita();
						break;
					case 3:
						programar_cita();
						break;
					case 4:
						reprogramar_cita();
						break;
					case 5:
						corregir_nombre_paciente();
						break;
					case 6:
						eliminar_cita();
						break;
					case 7:
						continuar = false;
						break;												
					default:
						cout << "Selecciona una de las opciones disponibles para continuar..." << endl;
				}
			}
		
			cout << "Has cerrado el menú. Hasta luego :)";
		}
};



int main() {
	setlocale(LC_ALL, "");

	Menu menu;
	
	menu.iniciar_menu();

	return EXIT_SUCCESS;
}
