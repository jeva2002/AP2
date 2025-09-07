#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class HistorialEditor {
	private:
		int tope = 10;
		int cima = -1;	
		string historial[10];
	
		bool pila_llena() {
			bool esta_lleno = cima == tope - 1;
			if(esta_lleno){
				cout << "El historial de acciones está lleno" << endl;
			}
			return esta_lleno;
		}
		
		bool pila_vacia() {
			bool esta_vacio = cima == -1;
			if(esta_vacio){
				cout << "El historial de acciones está vacío" << endl;
			}
			return esta_vacio;
		}
		
		void mostrar_accion_actual(){
			if(!pila_vacia()) {
				cout << "Acción actual: " << historial[cima];
			}
		}
	
	public:	
		void realizarAccion(string nombre) {
			if(!pila_llena()){
				cima++;
				historial[cima] = nombre;
				mostrar_accion_actual();
			}	
		}
		
		void deshacer() {			
			if(!pila_vacia()) {
				cima--;
				mostrar_accion_actual();
			}
		}
		
		void mostrarHistorial() {
			if(!pila_vacia()) {
				cout << "Historial de Acciones:" << endl;
				cout << "	";
				for(int i = cima; i > -1; i--) {
					cout << i + 1 << ". " << historial[i] << " <- ";
				}
				cout << endl;
			}
		}
};

class Menu {
	private: 
		HistorialEditor historial;
		
		void realizarAccion(){
			string sitio;
			
			cout << "Ingresa la acción:" << endl;
			cin >> sitio;
			
			historial.realizarAccion(sitio);	
		}
		
	public:
		void iniciar_menu(){
			cout << "Bienvenido al historial de acciones: ";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Realizar acción " << endl
					<< "	2. Deshacer " << endl
					<< "	3. Mostrar Historial " << endl
					<< "	4. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						realizarAccion();
						break;
					case 2:
						historial.deshacer();
						break;
					case 3:
						historial.mostrarHistorial();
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
