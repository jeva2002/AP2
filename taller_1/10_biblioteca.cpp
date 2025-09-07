#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Mensaje {
	public:
		const string not_found = "Libro no encontrado.";
		const string not_inventory = "No hay libros registrados hasta el momento.";
		const string ISBN_used = "Ya existe un libro bajo tal ISBN.";
		const string success = "Acción ejecutada correctamente.";
};	

class Libro {
	private: 
		int ISBN;
		string titulo, autor;
	
	public:
		Libro* siguiente_libro;
		
		Libro(int ISBN, string titulo, string autor){
			this->ISBN = ISBN;
			this->titulo = titulo;
			this->autor = autor;
		}
		
		void mostrar_informacion_libro(){
			cout << endl << "	ISBN: " << ISBN << endl 
				<< "	Título: " << titulo << endl
				<< "	Autor: " << autor << endl;
		}
		
		int get_ISBN(){
			return ISBN;
		}
		
		string get_titulo(){
			return titulo;
		}
		
		string get_autor(){
			return autor;
		}
		
		void set_titulo(string titulo){
			this->titulo = titulo;
		}
		
		void set_autor(string autor){
			this->autor = autor;
		}
};

class Coleccion {
	private:
		Libro* cabeza; 
		
		Libro* buscar_libro_en_memoria(int ISBN){
			Libro* temp = cabeza;
			
			if(temp){
				while(temp->siguiente_libro && temp->get_ISBN() != ISBN){
					temp = temp->siguiente_libro;
				}
				
				if(temp->get_ISBN() == ISBN){				
					return temp;
				}
			} 
			return NULL;
		}
		
	public: 
		Coleccion(){
			cabeza = NULL;
		}
	
		bool mostrar_coleccion(){
			Libro* temp = cabeza;
			
			if(temp){
				cout << "Colección de Libros: " << endl;
							
				while(temp){
					temp->mostrar_informacion_libro();
					
					temp = temp->siguiente_libro;
				}
				return true;
			} 
			return false;
		}
		
		bool buscar_libro(int ISBN){
			Libro* libro = buscar_libro_en_memoria(ISBN);
			
			if(libro){
				libro->mostrar_informacion_libro();
				
				return true;
			}
			return false;
		}
		
		bool insertar_libro(int ISBN, string titulo, string autor){
			Libro* ya_existe_ISBN = buscar_libro_en_memoria(ISBN);
			Libro* libro_nuevo = new Libro(ISBN, titulo, autor);
			Libro* temp = cabeza;
			
			if(!ya_existe_ISBN) {
				if(!temp || libro_nuevo->get_ISBN() < temp->get_ISBN()){
					libro_nuevo->siguiente_libro = temp;
					cabeza = libro_nuevo;
				} else {
					while(temp->siguiente_libro and libro_nuevo->get_ISBN() > temp->siguiente_libro->get_ISBN()){
						temp = temp->siguiente_libro;	
					}
					
					libro_nuevo->siguiente_libro = temp->siguiente_libro;
					temp->siguiente_libro = libro_nuevo;
				}
				return true;
			}
			return false;
		}
		
		bool eliminar_libro(int ISBN){
			Libro* libro = buscar_libro_en_memoria(ISBN);
			Libro* temp = cabeza;
			
			if(libro && temp){
				if(cabeza->get_ISBN() == libro->get_ISBN()){
					cabeza = libro->siguiente_libro;
				} else {
					while(temp->siguiente_libro && temp->siguiente_libro->get_ISBN() != libro->get_ISBN()){
						temp = temp->siguiente_libro;	
					}
					
					temp->siguiente_libro = libro->siguiente_libro;
				}			
				return true;
			}
			return false;
		}
};

class Menu{
	private:
		Coleccion coleccion;
		Mensaje mensaje;
		
		void mostrar_coleccion(){
			if(!coleccion.mostrar_coleccion()){
				cout << mensaje.not_inventory << endl;
			}
		}
		
		void buscar_libro(){
			int ISBN;
			
			cout << "Ingresa el ISBN del libro a buscar: " << endl;
			cin >> ISBN;
			
			if(!coleccion.buscar_libro(ISBN)){
				cout << mensaje.not_found << endl;
			}
		}
		
		void registrar_libro(){
			int ISBN;
			string titulo;
			string autor;
			
			cout << "Ingresa el ISBN del libro: " << endl;
			cin >> ISBN;
			cout << "Ingresa el título del libro: " << endl;
			cin >> titulo;
			cout << "Ingresa el autor del libro: " << endl;
			cin >> autor;
			
			if(coleccion.insertar_libro(ISBN, titulo, autor)){
				cout << mensaje.success;
			} else {
				cout << mensaje.ISBN_used;
			}
		}
		
		void eliminar_libro(){
			int ISBN;
			
			cout << "Ingresa el ISBN del libro a eliminar: " << endl;
			cin >> ISBN;
			
			if(coleccion.eliminar_libro(ISBN)){
				cout << mensaje.success;
			} else {
				cout << mensaje.not_found;
			}
		}
		
	public: 
		void iniciar_menu(){
			cout << "Bienvenido a la Colección de la Librería";
			bool continuar = true;

			while(continuar) {
				int opcion;
				
				cout << endl << "Selecciona una opción: " << endl
					<< "	1. Mostrar todo la colección" << endl
					<< "	2. Buscar un libro" << endl
					<< "	3. Registrar un libro nuevo" << endl
					<< "	4. Eliminar un libro" << endl
					<< "	5. Cerrar menú" << endl;
				
				cin >> opcion;
					
				switch(opcion){
					case 1:
						mostrar_coleccion();
						break;
					case 2:
						buscar_libro();
						break;
					case 3:
						registrar_libro();
						break;
					case 4:
						eliminar_libro();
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

int main()  {
	setlocale(LC_ALL, "");
	
	Menu menu;
	
	menu.iniciar_menu();
	
	return EXIT_SUCCESS;
}
