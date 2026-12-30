#include <iostream>
#include <sstream>
#include <list>
#include "Producto.h"
#include "Nodo.h"

using namespace std;

//Constructor nodo
Nodo::Nodo(double c){
	hijoizq=NULL;
	hijoder=NULL;
	clave = c;
	altura =0;
}
//Destructor (libera ambos subarboles)
Nodo::~Nodo(){
	delete hijoizq;
	delete hijoder;
}
//Getter devuelve referencia de la lista
list<Producto*>& Nodo::getList(){
	return lista;
}
//Inserta producto en la lista ordenado por su id
void Nodo::insertarproducto(Producto* p){
	//Miramos si esta vacia o si el ultimo elemento tiene menor id que el p, si pasa eso se pone al final
	if(lista.empty() || lista.back()->es_anterior(*p)){
		lista.push_back(p);
	}else{
		//Buscamos posicion
		list<Producto*>::iterator it;
		it=lista.begin();
		while (it!=lista.end() && (*it)->es_anterior(*p)){
			it++;
		}
		//Insertamos
		lista.insert(it, p);
	}
}
//Ejercicio extra 304
void Nodo::eliminarproducto(Producto* p){
	list<Producto*>::iterator it;
	it=lista.begin();
	while (it!=lista.end() && (*it)->getIdentificador()!=p->getIdentificador()){
		it++;
	}
	if(it!=lista.end()){
		lista.erase(it);
	}
}
		




