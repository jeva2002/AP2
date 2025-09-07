#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class Escuela {
	private:
		string diasClase[5] = {"Lunes", "Martes", "Miércoles", "Jueves", "Viernes"};
		string horario[6] = {"7 AM - 8 AM", "8 AM - 9 AM", "10 AM - 11 AM", "11 AM - 12 M", "1 PM - 2 PM", "2 PM - 3 PM"};	
		
	public:
		string *obtenerDiasClase() {
			return diasClase;
		}	
		
		string *obtenerHorasClase() {
			return horario;
		}
};

class HorarioEstudiante {
	private:
		int diasClase = 5;
		int horasClaseDia = 6;
		string materiasEstudiante[6][5];
		Escuela escuela;
	
	public:
		void ingresarHorario(){
			string *nombreDiasClase = escuela.obtenerDiasClase();
			string *nombreHorasClase = escuela.obtenerHorasClase();
			
			cout << "Ingresa las materias del estudiante: " << endl;
			
			for(int i = 0; i < diasClase; i++){
				cout << "Día " << nombreDiasClase[i] << ": " << endl;
				
				for(int j = 0; j < horasClaseDia; j++){
					cout << "Hora " << nombreHorasClase[j] << ": " << endl;
					cin >> materiasEstudiante[j][i];
				}
			}
		}
		
		void mostrarHorario(){
			string *nombreDiasClase = escuela.obtenerDiasClase();
			string *nombreHorasClase = escuela.obtenerHorasClase();
			
			cout << "Horario, ";
			for(int i = 0; i < diasClase; i++){
				cout << nombreDiasClase[i] << ", ";
			}
			
			cout << endl;
			
			for(int i = 0; i < horasClaseDia; i++){
				cout << nombreHorasClase[i] << ", ";
				
				for(int j = 0; j < diasClase; j++){
					cout << materiasEstudiante[i][j] << ", ";
				}
				cout << endl;
			}
		}
};

int main() {
	setlocale(LC_ALL, "");

	HorarioEstudiante h1;
	h1.ingresarHorario();
	h1.mostrarHorario();

	return EXIT_SUCCESS;
}
