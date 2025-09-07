#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Producto {
	private:
		int codigo;
	
	public:	
		string nombre;
		float precio;	
		Producto* siguiente_producto;
	
		Producto(int codigo, string nombre, float precio){
			this->codigo = codigo;
			this->nombre = nombre;
			this->precio = precio;
			siguiente_producto = NULL;
		}
		
		int get_codigo(){
			return codigo;
		}		
};

class Inventario {
	private:		
		Producto* ultimo_producto;
	
	public: 
		Inventario() {
			ultimo_producto = NULL;
		}
		
		void mostrar_inventario() {
			if(ultimo_producto){
			
				cout << "Inventario: " << endl;
				Producto* temp = ultimo_producto;

				while(temp){				
					cout << "	Código: " << temp->get_codigo() << ", "
						<< "Producto: " << temp->nombre << ", "
						<< "Precio: " << temp->precio << endl;
					
					temp = temp->siguiente_producto;
				}
			} else {
				cout << "Actualmente no hay productos." << endl;
			}
		}
		
		Producto* buscar_producto(int codigo){
			Producto* temp = ultimo_producto;
			
			while(temp){		
				if(temp->get_codigo() == codigo){
					return temp;
				}  else {
					temp = temp->siguiente_producto;
				}			
			}
			
		}
		
		bool insertar_producto(int codigo, string nombre, float precio){
			Producto* nuevo_producto = new Producto(codigo, nombre, precio);
			
			if(ultimo_producto == NULL || codigo < ultimo_producto->get_codigo()){
				nuevo_producto->siguiente_producto = ultimo_producto;
				ultimo_producto = nuevo_producto;
			} else {
				Producto* temp = ultimo_producto; 
				while(
					temp->siguiente_producto != NULL 
					&& codigo > temp->siguiente_producto->get_codigo()
				){
					temp = temp->siguiente_producto;
				}
				
				nuevo_producto->siguiente_producto = temp->siguiente_producto;
				temp->siguiente_producto = nuevo_producto;
			}
			
			return true;
		}
		
		bool eliminar_producto(int codigo){
			Producto* producto = buscar_producto(codigo);	
			
			if(producto){
				Producto* siguiente_producto = producto->siguiente_producto;

				if (ultimo_producto == producto){
					ultimo_producto = producto->siguiente_producto;
				} else {
					Producto* temp = ultimo_producto;
					
					while(temp->siguiente_producto != producto){
						temp = temp->siguiente_producto;
					}
					
					if (siguiente_producto) {
						temp->siguiente_producto = siguiente_producto;
					} else {				
						temp->siguiente_producto = NULL;
					} 
				}
				
				delete producto;
				return true;
			}		
			
			return false;		
		}
};

class Menu {
	private:
		Inventario inventario;
		
		void mostrar_inventario(){
			inventario.mostrar_inventario();
		}
		
		void buscar_producto(){
			int codigo;
			
			cout << "Ingresa el código del producto que quieres buscar: " << endl;
			cin >> codigo;
			
			Producto* producto = inventario.buscar_producto(codigo);
			
			if(producto){
				cout << "Producto encontrado:" << endl;
				cout << "	Código: " << producto->get_codigo() << ", "
					<< "Producto: " << producto->nombre << ", "
					<< "Precio: " << producto->precio << endl;
			} else {
				cout << "Producto no encontrado." << endl;
			}
		}
		
		void insertar_producto(){
			int codigo;
			string nombre;
			float precio;
			
			cout << "Ingresa el código del producto: " << endl;
			cin >> codigo;
			
			cout << "Ingresa el nombre del producto: " << endl;
			cin >> nombre;
			
			cout << "Ingresa el precio del producto: " << endl;
			cin >> precio;
									
			if(inventario.insertar_producto(codigo, nombre, precio)){
				cout << "Producto insertado correctamente." << endl;
			} else {
				cout << "Se ha producido un error en la inserción." << endl;
			}
		}	
		
		void eliminar_producto(){
			int codigo;
			
			cout << "Ingresa el código del producto que quieres eliminar: " << endl;
			cin >> codigo;
			
			if(inventario.eliminar_producto(codigo)){
				cout << "Producto eliminado correctamente." << endl;
			} else {
				cout << "No se ha encontrado un producto a eliminar." << endl;
			}
		}	
	
	public:
		void iniciar_menu(){
			cout << "Bienvenido al Control de Inventario!";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Mostrar todo el inventario" << endl
					<< "	2. Buscar producto" << endl
					<< "	3. Insertar producto" << endl
					<< "	4. Eliminar producto" << endl
					<< "	5. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						mostrar_inventario();
						break;
					case 2:
						buscar_producto();
						break;
					case 3:
						insertar_producto();
						break;
					case 4:
						eliminar_producto();
						break;
					case 5:
						continuar = false;
						break;												
					default:
						cout << "Selecciona una de las opciones disponibles para continuar..." << endl;
				}
			}
		
			cout << "Has cerrado el menú. Hasta luego :)";
		}
};

int main() {
	setlocale(LC_ALL, "");

	Menu menu;
	
	menu.iniciar_menu();

	return EXIT_SUCCESS;
}
