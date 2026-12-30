#ifndef _Producto_
#define _Producto_

#include <string>
#include <list>

using namespace std;

class Producto{
	private:
		long long identificador;
		string nombre;
		string descripcion;
		double precio;
	public:
		Producto(); //Constructor
		void leer();	
		void mostrar();
		bool es_anterior(Producto &otro);
		double getPrecio(); //Getter
		long long getIdentificador(); //Getter
		string getNombre(); //Getter
		string getDescripcion(); //Getter
};
#endif
