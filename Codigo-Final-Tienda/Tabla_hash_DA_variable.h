#ifndef _Tabla_hash_DA_variable_
#define _Tabla_hash_DA_variable_
#include <string>
#include <list>
#include "Par.h"
#include "Producto.h"

using namespace std;

//Creamos clase diccionario
class Tabla_hash_DA_variable {
	private:
		list <Par> *T;
		int B;
		int nelem;
	public:
		Tabla_hash_DA_variable();//Constructor
		~Tabla_hash_DA_variable();//Destructor
		void insertar(string palabra, Producto *p); //Insertar elementos en la tabla
		list <Producto*> consultar(string palabra);//Consultamos la palabra en la tabla y devolvemos la lista de productos
		void reestructurar();//Reestructurar la tabla con B=2*B
		int getB();//Getter
		int getnelem();//Getter
		unsigned int h (string palabra); //Función hash
		void eliminar(string palabra, Producto *p);

};
#endif
