#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Cola {
	private: 
		string cola[5];
		int tamanio_cola = 5;
		int cliente_actual = -1;
		int ultimo_cliente = -1;
		
		bool cola_llena() {
			if(ultimo_cliente == tamanio_cola){
				cout << "La cola está llena" << endl;
				return true; 
			}
			return false;
		}
		
		bool cola_vacia() {
			if(ultimo_cliente == -1){
				cout << "La cola está vacía" << endl;
				return true;
			}
			return false;
		}
		
	public:
		void agregar_cliente(string nombre){
			if(cola_llena()){
				return;	
			}
			if(cliente_actual == -1 && ultimo_cliente == -1){
				cliente_actual = ultimo_cliente = 0;
			}
			
			cola[ultimo_cliente] = nombre;
			cout << "Se agregó al cliente " << nombre << endl; 
			
			ultimo_cliente += 1;
		}
		
		void atender_cliente(){
			if(cola_vacia()){
				return;
			}
			
			cout << "Se atendió al cliente " << cola[cliente_actual] << endl;
			cliente_actual += 1;
						
			if(cliente_actual == ultimo_cliente){
				cliente_actual = ultimo_cliente = -1;					
			}		
		}
	
		void mostrar_fila_actual(){
			if(cola_vacia()){
				return;
			}
			
			int orden = 0;
			
			for(int i = cliente_actual; i < ultimo_cliente; i++){
				orden += 1;
				cout << orden << ". " << cola[i] << endl;
			}
		}
};

class Menu {
	private: 
		Cola cola;
		
		void nuevo_cliente(){
			string nombre_cliente;
			
			cout << "Ingresa el nombre del cliente:" << endl;
			cin >> nombre_cliente;
			
			cola.agregar_cliente(nombre_cliente);	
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
