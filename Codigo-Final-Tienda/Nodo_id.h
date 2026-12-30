#ifndef _Nodo_id_
#define _Nodo_id_
#include <list>
#include "Producto.h"

using namespace std;

class Arbol_id;  //Declaracion adelantada

class Nodo_id {
	friend class Arbol_id;//Deja que el arbol acceda a los atrivutos privados del nodo
	private:
		Nodo_id *hijoder; //Id mayores
		Nodo_id *hijoizq; //ID menores
		long long id; //Identificador
		int altura; //Altura del nodo para equilibrar el arbol
		Producto *p;
		
	public:
		Nodo_id(long long d, Producto *p); //Constructor
		~Nodo_id(); //Destructor
};
#endif
