#include <iostream>

using namespace std;

class RegistroTemperaturas {
    private: 
        float temperaturas[7];
      
    public:
        RegistroTemperaturas() {}
        
        void ingresarTemperaturas() {
			  cout << "Ingresa las temperaturas:" << endl;
			  for(int i = 0; i < 7; i++){
			    cout << "Ingresa la temperatura nro " << i + 1 << ": " << endl;		
			    cin >> temperaturas[i];
			  }		  
	    }
            
    protected:
      float maximo;
      float minimo;
      float media;
      
      void temperaturaMedia() {
          float suma = 0;
        
          for(int i = 0; i < 7; i++){
                  suma = suma + temperaturas[i];
          }       
          
          media = suma / 7;
      }
      void temperaturaMinima() {
           minimo = temperaturas[0];
           for(int i = 1; i < 7; i++) {
					   if(minimo > temperaturas[i]){
	 					   minimo = temperaturas[i];
						 }			
           }                
      }
      
      void temperaturaMaxima() {
           maximo = temperaturas[0];
           for(int i = 1; i < 7; i++) {
					   if(maximo < temperaturas[i]){
	 					   maximo = temperaturas[i];
						 }			
           }            
      }
};

class AnalisisClimatico: public RegistroTemperaturas {
		public:
		
		void resumenTemperaturas() {
       temperaturaMinima();
			 cout << "El mínimo de temperatura es " << minimo << endl;  
			 temperaturaMedia();
		 	 cout << "El promedio de temperatura es " << media << endl;
		 	 temperaturaMaxima();
			 cout << "El máximo de temperatura es " << maximo << endl;   
		 }	
};

int main() {
		AnalisisClimatico ac1;
		
		ac1.ingresarTemperaturas();
		ac1.resumenTemperaturas();
		return 0;
}


