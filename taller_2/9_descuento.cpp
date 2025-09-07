#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class CalculadoraDescuento {
	private: 
		float descuento = 0.05;
		long total = 0; 
		
	public:		
		void calcular_descuento(int cantidad, long precio_base) {
			if(cantidad == 0){
				cout << "El total de la compra es: $" << total << endl;
				total = 0; 
				return; 
			}
			
			float descuento_aplicado = 0;
			if(cantidad < 11 && cantidad > 1){
				descuento_aplicado = precio_base * ((cantidad - 1) * descuento);
				cout << "Producto " << cantidad << " (" << (cantidad - 1) * descuento * 100 << "%). Descuento $" << descuento_aplicado << endl;
			} 
			
			total += (precio_base - descuento_aplicado);	
			calcular_descuento(cantidad - 1, precio_base);
		}		
};

class Menu {
	private: 
		CalculadoraDescuento calculadora;
	
		void calcular_descuento(){
			long precio_base;
			int cantidad;
			
			cout << "Ingresa el precio base del producto a calcular" << endl;
			cin >> precio_base;
			cout << "Ingresa la cantidad de unidades que se desean comprar" << endl;
			cin >> cantidad;
			
			calculadora.calcular_descuento(cantidad, precio_base);
		}
	
	public: 
		void iniciar_menu(){
			cout << "Bienvenido a la calculadora de descuentos por compras: ";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Calcular descuento " << endl
					<< "	2. Cerrar Menú " << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						calcular_descuento();	
						break;
					case 2: 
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
