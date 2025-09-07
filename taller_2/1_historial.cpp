#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class AdmHistorial {
	private:
		int tope = 10;
		int cima = -1;	
		string historial[10];
	
		bool pila_llena() {
			bool esta_lleno = cima == tope - 1;
			if(esta_lleno){
				cout << "El historial está lleno" << endl;
			}
			return esta_lleno;
		}
		
		bool pila_vacia() {
			bool esta_vacio = cima == -1;
			if(esta_vacio){
				cout << "El historial está vacío" << endl;
			}
			return esta_vacio;
		}
		
		void mostrar_pagina_actual(){
			if(!pila_vacia()) {
				cout << "Página actual: " << historial[cima];
			}
		}
	
	public:	
		void visitar_pagina(string nombre) {
			if(!pila_llena()){
				cima++;
				historial[cima] = nombre;
				mostrar_pagina_actual();
			}	
		}
		
		void retroceder() {			
			if(!pila_vacia()) {
				cima--;
				mostrar_pagina_actual();
			}
		}
		
		void mostrar_historial() {
			if(!pila_vacia()) {
				cout << "historial:" << endl;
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
		AdmHistorial historial;
		
		void visitar_pagina(){
			string sitio;
			
			cout << "Ingresa el sitio web a visitar:" << endl;
			cin >> sitio;
			
			historial.visitar_pagina(sitio);	
		}
		
	public:
		void iniciar_menu(){
			cout << "Bienvenido al historial";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Visitar Página " << endl
					<< "	2. Regresar " << endl
					<< "	3. Mostrar Historial " << endl
					<< "	4. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						visitar_pagina();
						break;
					case 2:
						historial.retroceder();
						break;
					case 3:
						historial.mostrar_historial();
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
