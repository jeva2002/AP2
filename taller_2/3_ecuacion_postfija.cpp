#include <iostream>
#include <locale.h>
#include <stdlib.h>
#include <sstream>
#include <vector>

using namespace std;

class NodoNumerico {
	private: 
		int numero;
		NodoNumerico* siguiente;
		
	public:
		NodoNumerico(int numero) {
			this->numero = numero;
			siguiente = NULL;
		}
		
		int get_numero(){
			return numero;
		}
		
		NodoNumerico* get_siguiente_NodoNumerico(){
			return siguiente;
		}
		
		void set_siguiente_NodoNumerico(NodoNumerico* siguiente){
			this->siguiente = siguiente;
		}
		
		void set_numero(int numero){
			this->numero = numero;
		}
};

class ParserExpression{
	public:	
		vector<string> split_expression(string expression) {
    		vector<string> tokens;
    		size_t prev = 0, pos = 0;
    		string delim = " ";
    		
    		do {
        		pos = expression.find(delim, prev);
        		if (pos == string::npos) pos = expression.length();
        		string token = expression.substr(prev, pos-prev);
        		if (!token.empty()) tokens.push_back(token);
        		prev = pos + delim.length();
			} while (pos < expression.length() && prev < expression.length());
			
    		return tokens;
		}
};

class SolucionPostfijo {
	private:
		ParserExpression parser;
		NodoNumerico* cima = NULL;
		int contador = 0;
		
		int operacion_binaria(string operador, int primer_operando, int segundo_operando) {
			int solucion; 
			if(operador == "+"){
				solucion = primer_operando + segundo_operando;
			} else if(operador == "-"){
				solucion = primer_operando - segundo_operando;
			} else if(operador == "*"){
				solucion = primer_operando * segundo_operando;
			} else if(operador == "/"){
				solucion = primer_operando / segundo_operando;
			}
			
			cout << endl << primer_operando << " " << operador << " " << segundo_operando << " = " << solucion << endl;
			return solucion;		
		}
		
		void push_dato(int numero) {
			NodoNumerico* NodoNumerico_nuevo = new NodoNumerico(numero);
			
			NodoNumerico_nuevo->set_siguiente_NodoNumerico(cima);
			cima = NodoNumerico_nuevo;
			
			contador++;
		}
		
		void solucionar_operacion_binaria(string operador){
			NodoNumerico* primer_operando;
			NodoNumerico* segundo_operando;
			int solucion;
			
			if(contador < 2){
				cout << endl << "Los operadores superan la cantidad necesaria de operandos, la operacion llega hasta donde se tengan datos suficientes" << endl;
				return;
			}
			
			segundo_operando = cima;
			primer_operando = cima->get_siguiente_NodoNumerico();
			
			solucion = operacion_binaria(operador, primer_operando->get_numero(), segundo_operando->get_numero());
			primer_operando->set_numero(solucion); 
			cima = primer_operando;
			
			delete segundo_operando;
			contador--;
		}
		
		void mostrar_datos() {
			NodoNumerico* nodo;
			
			if(cima != NULL) {
				nodo = cima;
				while(nodo != NULL){
					cout << nodo->get_numero() << " ";
					nodo = nodo->get_siguiente_NodoNumerico();
				}
			}
		}
		
		void eliminar_pila() {
			if(cima != NULL){
				delete cima;
				cima = NULL;
			}
		}
		
	public:
		void solucionar_expresion(string expression){
			vector<string> vector_exp = parser.split_expression(expression);
			vector<string>::iterator iterador;
			
			cout << "Expresión: " << expression << endl;	
					
			for (iterador = vector_exp.begin(); iterador != vector_exp.end(); ++iterador) {
        		string texto = *iterador;
        		int numero;
        		
        		stringstream ss(*iterador);
        		ss >> numero;
        		
        		if (!ss.fail()) {
        			push_dato(numero);
    			} else {
        			if(texto == "*" or texto == "/" or texto == "+" or texto == "-"){
        				solucionar_operacion_binaria(texto);
					} else {
						cout << endl << "La expresión tiene un error en su composición" << endl;
						break;
					}
    			}
    		}
    		
    		cout << endl << "Datos sin operar: ";
    		mostrar_datos();
    		cout << endl;
    		
    		eliminar_pila();
		}
};

class Menu{
	private:
		SolucionPostfijo solucionador;
		
	public:
		void iniciar_solucionador(){
			string continuar = "1";
			string expresion;
			
			while(continuar == "1"){			
				cout << "Bienvenido al sistema de solución de expresiones con formato postfijo, " << endl
					<< "Ingresa una expresión con cada elemento separado por un espacio (Ejemplo: 12 154 - 32 *)" << endl;
				getline(cin, expresion);
				solucionador.solucionar_expresion(expresion);
								
				cout << "¿Deseas resolver otra expresión? (Oprime 1. SI, Otro valor. NO)" << endl;
				getline(cin, continuar);
			}
		}
};

int main(){
	setlocale(LC_ALL, "");
	
	Menu menu;
	
	menu.iniciar_solucionador();
	
	SolucionPostfijo solucionador;
	
	solucionador.solucionar_expresion("12 154 - 32 *");

	return EXIT_SUCCESS;
}
