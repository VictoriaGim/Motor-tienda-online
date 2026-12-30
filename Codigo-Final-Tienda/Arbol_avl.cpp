#include <iostream>
#include <sstream>
#include <cmath>
#include <list>
#include <algorithm>
#include "Producto.h"
#include "Nodo.h"
#include "Arbol_avl.h"

using namespace std;

//Constructor arbol vacio
Arbol_avl::Arbol_avl(){
	raiz=NULL;
}
//Destructor (libera todos los nodos)
Arbol_avl::~Arbol_avl(){
	delete raiz;
}

//Calcular altura 
int Arbol_avl::altura(Nodo *n){
	if (n==NULL){
		return -1;
	}else{
		return n->altura;
	}
}
//Recalcular altura tras realizar diversas operaciones
void Arbol_avl::actualtura(Nodo *n){
	//1 + la altura mayor de los hijos
	int i = 1 + max(altura(n->hijoder), altura(n->hijoizq));
	n->altura=i;
}

//Rotacion simple a la izquierda (caso II)
void Arbol_avl::RSI(Nodo *&n){
	Nodo *b=n->hijoizq;
	Nodo *c=b->hijoder;
	n->hijoizq=c;
	b->hijoder=n;
	actualtura(n);
	actualtura(b);
	n=b;
}
//Rotacion simple a la derecha (caso DD)
void Arbol_avl::RSD(Nodo *&n){
	Nodo *b=n->hijoder;
	Nodo *c=b->hijoizq;
	n->hijoder=c;
	b->hijoizq=n;
	actualtura(n);
	actualtura(b);
	n=b;
}
//Rotacion doble a la izquierda (caso ID)
void Arbol_avl::RDI(Nodo *&n){
	RSD(n->hijoizq);
	RSI(n);
}
//Rotacion doble a la derecha (caso DI)
void Arbol_avl::RDD(Nodo *&n){
	RSI(n->hijoder);
	RSD(n);
}

//Recorre los productos hata encontrar aquellos nodos (precios) que esten entre los rangos establecidos podando las dos ramas.
void Arbol_avl::buscarRango(Nodo *n, double min, double max, list<Producto*> &resultado){
	//En caso de que este vacio no se hace nada
	if(n!=NULL){
		//Si el precio esta en el rango se copia sus productos a resultado
		if(n->clave>=min && n->clave <=max){
			list<Producto*>::iterator it;
			it=n->lista.begin();
			while(it!=n->lista.end()){
				resultado.push_back(*it);
				it++;
			}
		}
		//Bajamos por la izquierda si pueden haber precios menores dentro del rango
		if(n->clave>min){
			buscarRango(n->hijoizq,min,max,resultado);
		}
		//Bajamos por la derecha si pueden haber precios mayores dentro del rango
		if(n->clave<max){
			buscarRango(n->hijoder,min,max,resultado);
		}
			
	}
	
}

list<Producto*> Arbol_avl::precios(double min, double max){
	//Se crea una lista con todos los productos encontrados
	list<Producto*> encontrados;
	buscarRango(raiz, min, max, encontrados);
	
	//Ordenamos los resultados por orden de ID
	list<Producto*> ordenado;
	
	//Necesitamos 2 iteradores porque vamos a recorrer 2 listas encontrados y ordenado
	list<Producto*>:: iterator it;
	list<Producto*>:: iterator it2;
	
	//Recorremos la lista de elementos que estan en el rango de precios
	for(it=encontrados.begin(); it!=encontrados.end(); it++){
		if(ordenado.empty() || ordenado.back()->getIdentificador()<(*it)->getIdentificador()){
			ordenado.push_back(*it);
		}else{
			//Mientras que no encontremos un elemento menor que el que acabamos de leer seguimos avanzando en la lista ordenados
			it2=ordenado.begin();	
			while(it2!=ordenado.end() && (*it2)->getIdentificador()<(*it)->getIdentificador()){ //Comparamos id para que el nuevo sea el último en orden
				it2++;
			}
			ordenado.insert(it2, *it);	//Insertamos el nuevo producto en la lista
		}
	}
	return ordenado;
}

//Inserta un producto en el árbol usando su precio como clave
void Arbol_avl::insertar(Producto *p){
	//empieza desde la raiz
	insertarrec(raiz, p->getPrecio(), p);
}


//Inserción de elemento en el árbol y rebalancear si es necesario
void Arbol_avl::insertarrec(Nodo *&n, double clave, Producto *p){
	//Si el árbol esta vacio simpemente insertamos el nodo
	if(n==NULL){
		n = new Nodo(clave);
		n->insertarproducto(p);
	}else if(clave==n->clave){	//Si esta ya insertado simplemente lo añadimos a la lista de productos del nodo
		n->insertarproducto(p);
	}else if(clave<n->clave){
		//Realizamos recursividad
		insertarrec(n->hijoizq, clave, p);
		
		//Comprobamos que este equilibrado (solo casos que empiecen por izquierda)
		if(altura(n->hijoizq)-altura(n->hijoder)==2){
			if(clave<n->hijoizq->clave){
				RSI(n); //Caso II
			}else{
				RDI(n); //Caso ID
			}
		}
	}else{
		//Realizamos recursividad
		insertarrec(n->hijoder, clave, p);
		
		//Comprobamos que este equilibrado (solo casos que empiecen por derecha)
		if(altura(n->hijoder)-altura(n->hijoizq)==2){
			if(clave<n->hijoder->clave){
				RDD(n); //Caso DI
			}else{
				RSD(n); //Caso DD
			}
		}
	}
	//Recalculamos altura
	actualtura(n);	
}

//Ejercicio extra 304
void Arbol_avl::eliminar(Producto *p){
	//Creamos un nodo en la raiz
	Nodo *n=raiz;
	
	//Mientras que no este vacio o sea diferente al precio que buscamos 
	while (n!=NULL && n->clave != p->getPrecio()){
		//Buscamos por la rama derecha e izquierda donde se encuentra hasta poder eliminarlo
		if(p->getPrecio()<n->clave){
			n=n->hijoizq;
		}else if(p->getPrecio()>n->clave){
			n=n->hijoder;
		}
	}
	if(n!=NULL){
		n->eliminarproducto(p);
	}

}





