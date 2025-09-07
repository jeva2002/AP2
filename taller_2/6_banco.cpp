#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Cliente {
	public:
		string nombre_cliente;
		Cliente* siguiente_cliente;
		
		Cliente(string nombre_cliente) {
			this->nombre_cliente = nombre_cliente;
			siguiente_cliente = NULL;
		}
};

class ColaBanco {
	private: 
		Cliente* cliente_actual = NULL;
		Cliente* ultimo_cliente = NULL;
		
	public: 
		void nuevo_cliente(string nombre_cliente){
			Cliente* nuevo_cliente = new Cliente(nombre_cliente);
			
			if(cliente_actual == NULL){
				cliente_actual = ultimo_cliente = nuevo_cliente;
			} else {			
				ultimo_cliente->siguiente_cliente = nuevo_cliente;
				ultimo_cliente = nuevo_cliente;
			}
		}
		
		void atender_cliente(){
			if(ultimo_cliente == NULL){
				cout << "La cola está vacía" << endl;
				return;
			}
			
			Cliente* cliente_atendido = cliente_actual;
			cliente_actual = cliente_atendido->siguiente_cliente;
			
			if(cliente_actual == NULL){
				ultimo_cliente = NULL;
			}
			
			delete cliente_atendido;
		}
		
		void mostrar_fila_actual() {
			if(ultimo_cliente == NULL){
				cout << "La cola está vacía" << endl;
				return;
			}
			
			Cliente* cliente = cliente_actual;
			int conteo = 1;
			
			cout << endl << "La fila actual es: " << endl; 
			while(cliente != NULL){
				cout << conteo << ". " << "Cliente: " << cliente->nombre_cliente << endl;
				conteo++;
				cliente = cliente->siguiente_cliente;
			}
			
			cout << endl;
		}
};

class Menu {
	private: 
		ColaBanco cola;
		
		void nuevo_cliente(){
			string nombre_cliente;
			
			cout << "Ingresa el nombre del cliente:" << endl;
			cin >> nombre_cliente;
			
			cola.nuevo_cliente(nombre_cliente);	
		}
		
	public:
		void iniciar_menu(){
			cout << "Bienvenido al sistema de monitoreo de colas: ";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Nuevo Cliente " << endl
					<< "	2. Atender Cliente " << endl
					<< "	3. Mostrar Cola Actual " << endl
					<< "	4. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						nuevo_cliente();
						break;
					case 2:
						cola.atender_cliente();
						break;
					case 3:
						cola.mostrar_fila_actual();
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
