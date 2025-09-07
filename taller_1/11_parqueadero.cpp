#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Mensaje {
	public:
		const string not_found = "Vehículo no registrado.";
		const string not_inventory = "No hay vehículos registrados.";
		const string placa_used = "El vehículo de esa placa ya está registrado.";
		const string success = "Acción ejecutada correctamente.";
};	

class Vehiculo {
	public:
		string placa; 
		string modelo;
		string hora_entrada;
		Vehiculo* siguiente_vehiculo;
		
		Vehiculo(string placa, string modelo, string hora_entrada){
			this->hora_entrada = hora_entrada;
			this->modelo = modelo;
			this->placa = placa;
			
			siguiente_vehiculo = NULL;
		}
		
		void mostrar_datos_vehiculo(){
			cout << endl << "Placa: " << placa << endl << "Modelo: " << modelo << endl << "Hora de Entrada: " << hora_entrada << endl; 
		}	
};

class Parqueadero {
	private:
		Vehiculo* cabeza;
		
		Vehiculo* buscar_vehiculo_memoria(string placa){
			Vehiculo* temp = cabeza;
			
			if(temp){				
				while(temp->placa != placa && temp->siguiente_vehiculo){
					temp = temp->siguiente_vehiculo;
				}
				
				if(temp->placa == placa){
					return temp;
				}
			}
		}
		
	public:
		Parqueadero() {
			cabeza = NULL;
		}
		
		bool mostrar_vehiculos(){
			Vehiculo* temp = cabeza;
			
			if(temp){
				while(temp){
					temp->mostrar_datos_vehiculo();
					temp = temp->siguiente_vehiculo; 
				}
				
				return true;
			}
			
			return false;
		}
		
		bool buscar_placa(string placa){
			Vehiculo* vehiculo = buscar_vehiculo_memoria(placa);
			
			if(vehiculo){
				vehiculo->mostrar_datos_vehiculo();
				
				return true;
			}
			return false;
		}
		
		bool registrar_placa(string placa, string modelo, string hora_entrada){
			Vehiculo* vehiculo = buscar_vehiculo_memoria(placa);
			Vehiculo* temp = cabeza;
			Vehiculo* nuevo_vehiculo = new Vehiculo(placa, modelo, hora_entrada);

			if(!vehiculo){
				if(!temp){
					cabeza = nuevo_vehiculo;
				} else {
					nuevo_vehiculo->siguiente_vehiculo = cabeza;
					cabeza = nuevo_vehiculo;
				}
				
				return true;
			}	
			return false;
		}
		
		bool eliminar_placa(string placa){
			Vehiculo* vehiculo = buscar_vehiculo_memoria(placa);
			Vehiculo* temp = cabeza;
			
			if(vehiculo){			
				if(vehiculo != cabeza){
					while(temp->siguiente_vehiculo && temp->siguiente_vehiculo != vehiculo){
						temp = temp->siguiente_vehiculo;
					}	
				
					temp->siguiente_vehiculo = vehiculo->siguiente_vehiculo;
				} else {
					cabeza = vehiculo->siguiente_vehiculo;
				}
				
				return true;
			}
			return false;
		}	
};

class Menu{
	private:
		Parqueadero parqueadero;
		Mensaje mensaje;
		
		void mostrar_vehiculos_parqueadero(){
			if(!parqueadero.mostrar_vehiculos()){
				cout << mensaje.not_inventory << endl;
			}
		}
		
		void buscar_vehiculo(){
			string placa;
			
			cout << "Ingresa la placa del vehiculo: " << endl;
			cin >> placa;
			
			if(!parqueadero.buscar_placa(placa)){
				cout << mensaje.not_found << endl;
			}
		}
		
		void registrar_vehiculo(){
			string placa;
			string modelo;
			string hora_entrada;
			
			cout << "Ingresa la placa del vehículo: " << endl;
			cin >> placa;
			cout << "Ingresa el modelo del vehículo: " << endl;
			cin >> modelo;
			cout << "Ingresa la hora de entrada del vehículo: " << endl;
			cin >> hora_entrada;
			
			if(parqueadero.registrar_placa(placa, modelo, hora_entrada)){
				cout << mensaje.success;
			} else {
				cout << mensaje.placa_used;
			}
		}
		
		void dar_salida_vehiculo(){
			string placa;
			
			cout << "Ingresa la placa del vehículo a eliminar: " << endl;
			cin >> placa;
			
			if(parqueadero.eliminar_placa(placa)){
				cout << mensaje.success;
			} else {
				cout << mensaje.not_found;
			}
		}
		
	public: 
		void iniciar_menu(){
			cout << "Bienvenido a la Sistema de Gestión de Parqueaderos";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Mostrar los vehículos en el parqueadero " << endl
					<< "	2. Buscar un vehículo " << endl
					<< "	3. Registrar un vehículo " << endl
					<< "	4. Dar salida a un vehículo" << endl
					<< "	5. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						mostrar_vehiculos_parqueadero();
						break;
					case 2:
						buscar_vehiculo();
						break;
					case 3:
						registrar_vehiculo();
						break;
					case 4:
						dar_salida_vehiculo();
						break;
					case 5:
						continuar = false;
						break;												
					default:
						cout << "Selecciona una de las opciones disponibles para continuar..." << endl;
				}
			}
		
			cout << "Has cerrado el menú. Hasta luego :)";
		}
};
int main(){
	setlocale(LC_ALL, "");
	
	Menu menu;
	
	menu.iniciar_menu();
	
	return EXIT_SUCCESS;
}
