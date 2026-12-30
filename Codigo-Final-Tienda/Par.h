#ifndef _Par_
#define _Par_
#include "Producto.h"
#include <string>
#include <list>

using namespace std;

//Creamos clase diccionario
class Par {
	private:
		string palabra;
		list <Producto*> lista;
	public:
		string getPalabra();  //Getter
		list <Producto*>& getLista();  //Getter
		void setPalabra(string p);  //Setter
		void insertarProducto(Producto *p);
		void eliminarProducto(Producto *p);//Ejercio extra 304
};
#endif
