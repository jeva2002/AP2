#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Nodo {	
	public:
		Nodo* izquierdo;
		Nodo* derecho;
		string nombre_producto;
		long id;
		
		Nodo(long id, string nombre_producto) {
			izquierdo = NULL;
			derecho = NULL;
			this->id = id;
			this->nombre_producto = nombre_producto;
		}
};

class Arbol {
	private:
		Nodo* raiz = NULL; 
		int nivel = 1; 
		
		bool arbol_vacio() {
			if(raiz == NULL){
				cout << "No hay productos registrados" << endl;
				return true;
			}
			return false;
		}
		
	public:	
		Nodo* agregar_producto(Nodo* raiz, Nodo* nodo_nuevo){
			if(raiz == NULL){
				raiz = nodo_nuevo; 
				return nodo_nuevo;
			} else if(raiz->id == nodo_nuevo->id){
				cout << "El ID que se propuso ya está siendo utilizado" << endl;
				return raiz;
			} else if(raiz->id > nodo_nuevo->id){
				raiz->izquierdo = agregar_producto(raiz->izquierdo, nodo_nuevo);
			} else if(raiz->id < nodo_nuevo->id){
				raiz->derecho = agregar_producto(raiz->derecho, nodo_nuevo);
			}
		}
		
		void mostrar_inorden(Nodo* nodo){
			if(arbol_vacio() || nodo == NULL){
				return;
			}			

			mostrar_inorden(nodo->izquierdo);
			cout << nodo->id << " " << nodo->nombre_producto;
			mostrar_inorden(nodo->derecho);
		}
		
		void buscar_por_codigo(Nodo* raiz, long id){
			if(arbol_vacio()){
				return;
			}
			
			if(raiz == NULL){
				cout << "No se ha encontrado el producto" << endl;
				return;
			}
			
			if(raiz->id == id){
				cout << "El producto " << raiz->nombre_producto << " con el código " << id << " está disponbible" << endl;
			} else if(raiz->id < id){
				buscar_por_codigo(raiz->izquierdo, id);
			} else if(raiz->id > id){
				buscar_por_codigo(raiz->derecho, id);
			} 
		}
		
		string mostrar_arbol(Nodo* raiz) {

		}
};

int main(){
	setlocale(LC_ALL, "");
	
	
	cout << string(5, '.');
	return EXIT_SUCCESS;
}
