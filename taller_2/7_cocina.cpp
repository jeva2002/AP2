#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Orden {
	public:
		string descripcion;
		Orden* siguiente_orden;
		
		Orden(string descripcion) {
			this->descripcion = descripcion;
			siguiente_orden = NULL;
		}
};

class Cocina {
	private: 
		Orden* orden_actual = NULL;
		Orden* ultima_orden = NULL;
		
	public: 
		void nuevo_pedido(string descripcion){
			Orden* nueva_orden = new Orden(descripcion);
			
			if(orden_actual == NULL){
				orden_actual = ultima_orden = nueva_orden;
			} else {			
				ultima_orden->siguiente_orden = nueva_orden;
				ultima_orden = nueva_orden;
			}
		}
		
		void atender_cliente(){
			if(ultima_orden == NULL){
				cout << "No hay órdenes nuevas" << endl;
				return;
			}
			
			Orden* orden_realizada = orden_actual;
			orden_actual = orden_realizada->siguiente_orden;
			
			if(orden_actual == NULL){
				ultima_orden = NULL;
			}
			
			delete orden_realizada;
		}
		
		void mostrar_cola_actual() {
			if(ultima_orden == NULL){
				cout << "No hay órdenes nuevas" << endl;
				return;
			}
			
			Orden* orden = orden_actual;
			int conteo = 1;
			
			cout << endl << "La fila actual es: " << endl; 
			while(orden != NULL){
				cout << conteo << ". " << "Orden: " << orden->descripcion << endl;
				conteo++;
				orden = orden->siguiente_orden;
			}
			
			cout << endl;
		}
};

class Menu {
	private: 
		Cocina cola;
		
		void nueva_orden(){
			string descripcion;
			
			cout << "Ingresa la descripción de la orden:" << endl;
			cin >> descripcion;
			
			cola.nuevo_pedido(descripcion);	
		}
		
	public:
		void iniciar_menu(){
			cout << "Bienvenido al sistema de monitoreo de colas: ";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Nuevo Orden " << endl
					<< "	2. Atender Orden " << endl
					<< "	3. Mostrar Cola Actual " << endl
					<< "	4. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						nueva_orden();
						break;
					case 2:
						cola.atender_cliente();
						break;
					case 3:
						cola.mostrar_cola_actual();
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
