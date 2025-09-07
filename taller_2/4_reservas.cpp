#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Reserva {
	public:
		string nombre_cliente;
		int asiento;
		Reserva* siguiente_reserva;
		
		Reserva(int asiento, string nombre_cliente) {
			this->asiento = asiento;
			this->nombre_cliente = nombre_cliente;
			siguiente_reserva = NULL;
		}
};

class ListaReservas {
	private:
		Reserva* cabeza = NULL;
		
	public: 
		void agregar_reserva(int nro_asiento, string nombre_cliente) {
			Reserva* nueva_reserva = new Reserva(nro_asiento, nombre_cliente);
			
			nueva_reserva->siguiente_reserva = cabeza;
			cabeza = nueva_reserva;
		}
		
		void eliminar_ultima_reserva() {
			if(cabeza == NULL){
				cout << "La lista está vacía" << endl;
				return;
			}
			
			Reserva* ultimo_registro = cabeza;
			cabeza = cabeza->siguiente_reserva;
			
			delete ultimo_registro;
		}
		
		void mostrar_reservas(){
			if(cabeza == NULL){
				cout << "La lista está vacía" << endl;
				return;
			}
			
			Reserva* reserva_actual = cabeza;
			
			cout << endl << "Reservaciones actuales: " << endl;
			while(reserva_actual != NULL) {
				cout << "	" << "Asiento:" << reserva_actual->asiento << endl << "	"  << "Nombre Cliente:" << reserva_actual->nombre_cliente << endl; 
				
				reserva_actual = reserva_actual->siguiente_reserva;
			}
		}		
};

class Menu {
	private: 
		ListaReservas lista;
		
		void realizar_reserva(){
			string nombre_cliente;
			int asiento;
			
			cout << "Ingresa el asiento a reservar:" << endl;
			cin >> asiento;
			
			cout << "Ingresa el nombre del cliente:" << endl;
			cin >> nombre_cliente;
			
			lista.agregar_reserva(asiento, nombre_cliente);	
		}
		
	public:
		void iniciar_menu(){
			cout << "Bienvenido a sistema de reservas: ";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Realizar reserva " << endl
					<< "	2. Eliminar última reserva " << endl
					<< "	3. Mostrar reservas actuales " << endl
					<< "	4. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						realizar_reserva();
						break;
					case 2:
						lista.eliminar_ultima_reserva();
						break;
					case 3:
						lista.mostrar_reservas();
						break;
					case 4:
						continuar = false;
						break;												
					default:
						cout << "Selecciona una opción válida..." << endl;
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
