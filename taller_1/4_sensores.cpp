#include <iostream>
#include <locale.h>
#include <stdlib.h>
#include <cmath>

using namespace std;

class Sensor {
	private:
		float temperaturas[7];
		int dias = 7;
		
	protected:
		float *obtenerTemperaturas(){
			return temperaturas;
		}
		
		int obtenerDias(){
			return dias;
		}
		
		void ingresarCadaTemperatura(bool redondear){
			for(int i = 0; i < dias; i++){
				cout << "Ingresa la temperatura del día " << i + 1 << ": " << endl;
				cin >> temperaturas[i];
				if(redondear){
					temperaturas[i]= round(temperaturas[i]);
				}
			}
		}
		
	public: 
		virtual void registrarTemperaturas(){
			cout << "Ingresa las temperaturas de los últimos 7 días: " << endl;
			
			ingresarCadaTemperatura(false);
		}
		
		virtual void mostrarDatos() {
			for(int i = 0; i < dias; i++){
				cout << "   La temperatura del día " << i + 1 << " fue: " << temperaturas[i] << endl;
			}
		}
};

class SensorAnalogico : public Sensor {
	public:
		void mostrarDatos(){
			cout << "Sensor Análogo Resultados:" << endl;
			Sensor::mostrarDatos();
		}
};

class SensorDigital : public Sensor {
	public:
		void registrarTemperaturas(){
			cout << "Ingresa las temperaturas de los últimos 7 días: " << endl;
			
			ingresarCadaTemperatura(true);
		}
		
		void mostrarDatos(){	
			cout << "Sensor Digital Resultados:" << endl;
			Sensor::mostrarDatos();
		}
};

int main() {
	setlocale(LC_ALL, "");

	Sensor *analog = new SensorAnalogico();
	analog->registrarTemperaturas();
	analog->mostrarDatos();
	
	cout << endl;
	
	Sensor *digital = new SensorDigital();
	digital->registrarTemperaturas();
	digital->mostrarDatos();

	return EXIT_SUCCESS;
}
