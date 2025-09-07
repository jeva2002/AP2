#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Tienda {
	private:
		int nroProductos = 5, nroSucursales = 3; 
		string productos[5] = {"Banano", "Papa", "Zanahoria", "Papaya", "Tomate"};
		float preciosProductos[5][3];
		float promedioSucursal[3];
		
		void calcularPromedioSucursal (){
			for(int i = 0; i < nroSucursales; i++){
				float sumatoria = 0;
				
			    for(int j = 0; j < nroProductos; j++){
					sumatoria = sumatoria + preciosProductos[j][i];
				}
				
				promedioSucursal[i] = sumatoria / nroProductos;
			}
		}	
		
	public:	
		void fijarPreciosProductos(){
			for(int i = 0; i < nroSucursales; i++){
				cout << "Ingrese el valor de los productos para la sucursal " << i + 1 << ": " << endl;
			    for(int j = 0; j < nroProductos; j++){
					cout << "  Ingrese el valor del producto " << productos[j] << ": ";
					cin >> preciosProductos[j][i];
					cout << endl;
				}
			}
		}	
		
		void mostrarInfoSucursal(){
			calcularPromedioSucursal();
			
			for(int i = 0; i < nroSucursales; i++){
				cout << "Sucursal " << i + 1 << ": " << endl;
				
			    for(int j = 0; j < nroProductos; j++){
					cout << "    Producto " << productos[j] << ": " << preciosProductos[j][i] << endl;
				}
			
				cout << "  Promedio: " << promedioSucursal[i] << endl;
			}
		}
};


int main() {
	setlocale(LC_ALL, "");

	Tienda t1;
	t1.fijarPreciosProductos();
	t1.mostrarInfoSucursal();

	return EXIT_SUCCESS;
}
