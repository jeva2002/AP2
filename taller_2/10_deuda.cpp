#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class CalculadoraDeuda {
	public:
		float interes = 0.03;
		long long deuda_total = 0;
	
		void calcular_deuda(long deuda_inicial, int meses){
			if(meses == 0){
				cout << "Deuda total: " << deuda_total;
				deuda_total = 0;
				return; 
			}
			
			long long deuda_mes = deuda_inicial + deuda_inicial * 0.03; 
			cout << "La deuda para el mes " << meses << " es de " << deuda_mes << endl;			
			deuda_total += deuda_mes;
		
			calcular_deuda(deuda_mes, meses - 1);
	}
};

class Menu {
	private: 
		CalculadoraDeuda calculadora;
	
		void calcular_deuda(){
			long deuda_base;
			int meses;
			
			cout << "Ingresa la deuda inicial" << endl;
			cin >> deuda_base;
			cout << "Ingresa la cantidad meses" << endl;
			cin >> meses;
			
			calculadora.calcular_deuda(deuda_base, meses);
		}
	
	public: 
		void iniciar_menu(){
			cout << "Bienvenido a la calculadora de deudas acumulativas ";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Calcular Deuda " << endl
					<< "	2. Cerrar Menú " << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						calcular_deuda();	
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
