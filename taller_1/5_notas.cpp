#include <iostream>
#include <locale.h>
#include <stdlib.h>

using namespace std;

class NotasCurso {
	private:
		int nro_estudiantes = 4;
		int nro_examenes = 3;
		float notas[4][3];
		float promedioEstudiantes[4];
		
		void promediarNotas(){
			for(int i = 0; i < nro_estudiantes; i++){
				float sumatoria = 0;
				
				for(int j = 0; j < nro_examenes; j++){
					sumatoria = sumatoria + notas[i][j];
				}	
				
				promedioEstudiantes[i] = sumatoria / nro_examenes;
			}
		}
		
	public:
		void ingresarNotas(){
			cout << "Ingresa las notas de los estudiantes: " << endl;
			
			for(int i = 0; i < nro_estudiantes; i++) {
				cout << "  Ingresa las notas del estudiante nro " << i + 1 << endl;
				
				for(int j = 0; j < nro_examenes; j++) {
					cout << "    Nota examen nro " << j + 1 << " ";	
					cin >> notas[i][j];
					cout << endl;
				}
			}
		}
		
		void mostrarCalificaciones(){
			promediarNotas();
			
			cout << "Las notas de los estudiantes son: " << endl;
			for(int i = 0; i < nro_estudiantes; i++) {
				cout << "  Estudiante nro " << i + 1 << endl;
				
				for(int j = 0; j < nro_examenes; j++) {
					cout << "    Examen nro " << j + 1 << ": " << notas[i][j] << endl;	
				}
				
				cout << "  Promedio: " << promedioEstudiantes[i] << endl;
			}
		}
};


int main() {
	setlocale(LC_ALL, "");

	NotasCurso c1;
	c1.ingresarNotas();
	c1.mostrarCalificaciones();

	return EXIT_SUCCESS;
}
