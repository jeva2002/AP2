#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class RegistroVentas {
	protected: 
		const int dias = 10;
		float sumVentas = 0;
		float promedioDiario = 0;
		float ventas[10];
		bool reportaVentas = false;
	
		void obtenerTotalVentas() {
			for(int i = 0; i < dias; i++){
				sumVentas = sumVentas + ventas[i];
			}
		}
		
		void obtenerPromedioDiario() {
			for(int i = 0; i < dias; i++){
				promedioDiario = sumVentas / dias;
			}
		}
		
	public: 
		void registrarVentas()  {
			reportaVentas = true;
			cout << "Ingresa las ventas de los últimos 10 días: " << endl;
			
			for(int i = 0; i < dias; i++){
				cout << "Ingresa el total de ventas en el día " << i + 1 << ": " << endl;
				cin >> ventas[i];
			}
		}
		
		virtual void reportarVentas() {			
			if(reportaVentas) {
				obtenerTotalVentas();
				obtenerPromedioDiario();
				
				cout << "Las ventas en los últimos 10 días son: " << endl
					<< "El total de ventas es: " << sumVentas << endl
					<< "El promedio de ventas diarias es: "	 << promedioDiario << endl;		 				
			} else {
				cout << "No hay ventas reportadas " << endl; 
			}
		}
};

class AnalisisVentas : public RegistroVentas {	
	private:
		float ventaMinima;
		float ventaMaxima;
	
		void obtenerVentaMinima() {
			ventaMinima = ventas[0];
			for(int i = 1; i < dias; i++){
				if(ventaMinima > ventas[i]){
					ventaMinima = ventas[i];
				}
			}
		}
		
		void obtenerVentaMaxima() {
			ventaMaxima = ventas[0];
			for(int i = 1; i < dias; i++){
				if(ventaMaxima < ventas[i]){
					ventaMaxima = ventas[i];
				}
			}
		}
		
	public:
		void reportarVentas() {
			RegistroVentas::reportarVentas();
			
			if(reportaVentas) {
				obtenerVentaMinima();
				obtenerVentaMaxima();
				
				cout << "La venta mínima es: " << ventaMinima << endl
					<< "La venta máxima es: " << ventaMaxima << endl;		 				
			}
		}
};

int main() {
	setlocale(LC_ALL, "");
	
	cout << "Caso 1: " << endl;
	
	RegistroVentas *a1 = new AnalisisVentas;
	a1->reportarVentas();
	
	cout << "Caso 2: " << endl;	
	
	RegistroVentas *a2 = new AnalisisVentas;
	a1->registrarVentas();
	a1->reportarVentas();
	
	return EXIT_SUCCESS;
}
