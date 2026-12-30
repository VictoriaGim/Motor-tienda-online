#include <iostream>
#include <sstream>
#include <list>
#include "Par.h"
#include "Producto.h"

using namespace std;

//Creamos getters (obtener atributos de la clase)
//Getter de palabra
string Par::getPalabra(){
	return palabra;
}

//Getter de Lista
list <Producto*>& Par::getLista(){	//Ponemos & para devolver la lista original y no una copia
	return lista;
}

//Setter
void Par::setPalabra(string p){
	palabra=p;
}

//Innsertar producto de manera ordenada
void Par::insertarProducto(Producto *p){
	//Si el último es anterior al nuevo no es necesario que la recorramos entera lo insertamos al final
	if(lista.empty() || lista.back()->es_anterior(*p)){
		lista.push_back(p);
	}else{
		//Recorremos la lista hasta que el identificador no sea mayor
		list <Producto*>::iterator it = lista.begin();
		while(it!=lista.end() && (*it)->es_anterior(*p)){
			it++;
		}
		
		//Si la lista ha llegado al final o no es el mismo producto insetamos
		if(it==lista.end() || (*it)->getIdentificador()!=p->getIdentificador()){
			lista.insert(it, p);
		}
		
	}
}

//Ejercicio extra 304
void Par::eliminarProducto(Producto *p){
	list<Producto*>::iterator it;
	it=lista.begin();
	while (it!=lista.end() && (*it)->getIdentificador()!=p->getIdentificador()){
		it++;
	}
	if(it!=lista.end()){
		lista.erase(it);
	}
}


