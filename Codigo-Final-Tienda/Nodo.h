#ifndef _Nodo_
#define _Nodo_
#include <list>
#include "Producto.h"

using namespace std;

class Arbol_avl;  //Declaracion adelantada

class Nodo {
	friend class Arbol_avl;//Deja que el arbol acceda a los atrivutos privados del nodo
	private:
		Nodo *hijoder; //A la derecha precios mayores
		Nodo *hijoizq; //A la izquierda precios menores
		double clave; //Precio del nodo en euros
		list<Producto*> lista; //Productos ordenados por id de un mismo precio
		int altura; //Altura del nodo para equilibrar el arbol
		
	public:
		Nodo(double c); //Constructor
		~Nodo(); //Destructor
		void insertarproducto(Producto* p); //Mete el producto en la lista por id
		list<Producto*>& getList(); //Devuelve la lista original (una referencia) sin copiarla
		void eliminarproducto(Producto* p);	//Ejercicio extra 304
};
#endif
