#ifndef _DiccionarioProductos_
#define _DiccionarioProductos_
#include "Producto.h"
#include "Tabla_hash_DA_variable.h"
#include "Arbol_avl.h"
#include "Arbol_id.h"

#include <string>
#include <list>

using namespace std;

//Creamos clase diccionario
class DiccionarioProductos {
	private:
		list <Producto> lista;
		int contador;
		Tabla_hash_DA_variable tabla;
		Arbol_avl arbol;
		Arbol_id arbol_id;
	public:
		DiccionarioProductos ();	//Constructor
		void insertar (Producto nuevo);	//Añade un producto al diccionario
		void eliminar (long long id); //Borramos el producto por su identificador
		void producto (long long id);
		void precios (double min, double max); //Muestra los productos que esten en el rango de precios
		int numElem (){ 
			return contador; 
		};
		void palabras (string palabra); //Muestra los productos que contienen la palabra en el nombre o la descripcion
};
#endif
