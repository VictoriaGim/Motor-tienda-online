#include <iostream>
#include <sstream>
#include <cmath>
#include <list>
#include <algorithm>
#include "Producto.h"
#include "Nodo_id.h"
#include "Arbol_id.h"

using namespace std;

//Constructor arbol vacio
Arbol_id::Arbol_id(){
	raiz=NULL;
}
//Destructor (libera todos los nodos)
Arbol_id::~Arbol_id(){
	delete raiz;
}

//Calcular altura 
int Arbol_id::altura(Nodo_id *n){
	if (n==NULL){
		return -1;
	}else{
		return n->altura;
	}
}
//Recalcular altura tras realizar diversas operaciones
void Arbol_id::actualtura(Nodo_id *n){
	//1 + la altura mayor de los hijos
	int i = 1 + max(altura(n->hijoder), altura(n->hijoizq));
	n->altura=i;
}

//Rotacion simple a la izquierda (caso II)
void Arbol_id::RSI(Nodo_id *&n){
	Nodo_id *b=n->hijoizq;
	Nodo_id *c=b->hijoder;
	n->hijoizq=c;
	b->hijoder=n;
	actualtura(n);
	actualtura(b);
	n=b;
}
//Rotacion simple a la derecha (caso DD)
void Arbol_id::RSD(Nodo_id *&n){
	Nodo_id *b=n->hijoder;
	Nodo_id *c=b->hijoizq;
	n->hijoder=c;
	b->hijoizq=n;
	actualtura(n);
	actualtura(b);
	n=b;
}
//Rotacion doble a la izquierda (caso ID)
void Arbol_id::RDI(Nodo_id *&n){
	RSD(n->hijoizq);
	RSI(n);
}
//Rotacion doble a la derecha (caso DI)
void Arbol_id::RDD(Nodo_id *&n){
	RSI(n->hijoder);
	RSD(n);
}

//Busca los productos por su id
void Arbol_id::buscarID(Nodo_id *n, long long di, Producto *&p){
	//Si este vacio no se hace nada
	if(n!=NULL){
		//Bajamos por la izquierda si es mayor que id
		if(n->id>di){
			buscarID(n->hijoizq,di, p);
		}
		//Bajamos por la derecha si es menor que id
		if(n->id<di){
			buscarID(n->hijoder,di, p);
		}
		
		if(n->id==di){
			p=n->p;
		}
			
	}
	
}
//Inserta un producto en el arbol usando su id como clave
void Arbol_id::insertar(Producto *p){
	//Empieza desde la raiz
	insertarrec(raiz, p->getIdentificador(), p);
}


//Inserción de elemento en el árbol y rebalancear si es necesario
void Arbol_id::insertarrec(Nodo_id *&n, long long clave, Producto *p){
	//Si el árbol esta vacio simpemente insertamos el nodo
	if(n==NULL){
		n = new Nodo_id(clave, p);
	}else if(clave<n->id){
		//Realizamos recursividad
		insertarrec(n->hijoizq, clave, p);
		
		//Comprobamos que este equilibrado (solo casos que empiecen por izquierda)
		if(altura(n->hijoizq)-altura(n->hijoder)==2){
			if(clave<n->hijoizq->id){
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
			if(clave<n->hijoder->id){
				RDD(n); //Caso DI
			}else{
				RSD(n); //Caso DD
			}
		}
	}
	//Recalculamos altura
	actualtura(n);	
}


void Arbol_id::consultar(long long d, Producto *&p){
	p=NULL;
	buscarID(raiz, d, p);
}


//Ejercicio extra 304
void Arbol_id::eliminar(Producto *p){
	eliminarrec(raiz, p->getIdentificador());
}
//Eliminar de forma recursiva
void Arbol_id::eliminarrec(Nodo_id *&n, long long di){
	if(n!=NULL){
		if(n->id < di){
			eliminarrec(n->hijoder, di);
		}else if(n->id > di){
			eliminarrec(n->hijoizq, di);
		}else{		//n=NULL o n id igual a di
		
			if(n->hijoder==NULL){ //Si no tiene hijo derecho el id
				Nodo_id *aux=n; //Aux y n apuntan al mismo nodo, el que se borra
				n=n->hijoizq;	//n pasa a ser el hijo que si tiene, es decir apunta al nieto desde el hijo
				aux->hijoizq=NULL;//Se vacia al padre que apunta al hijo, dejando al hijo que apunta al nieto
				delete aux;	  //Libera aux
			
			}else if(n->hijoizq==NULL){ //Lo mismo pero ahora con el hijo izquierdo
				Nodo_id *aux=n; 
				n=n->hijoder;	
				aux->hijoder=NULL;
				delete aux;
			
			}else{		//Si tiene los dos hijos
				Nodo_id *aux=n->hijoder;	//Se empieza por el hijo derecho
				while(aux->hijoizq!=NULL){		//Se baja por la izquierda 
					aux=aux->hijoizq;		//Para encontrar el minimo de la rama derecha
				}
				n->id=aux->id;	//El id de la posicion del que se borra pasa a ser el menor encontrado en el while
				n->p=aux->p;	//Y el producto tambien
				eliminarrec(n->hijoder, n->id);//pPara eliminar el aux que esta doble, uno en su posicion original y otro el que hemos puedto sustituyrndo a n						
					
			}
		}
		if(n!=NULL){
			//Comprobamos que este equilibrado (solo casos que empiecen por izquierda)
			if(altura(n->hijoizq)-altura(n->hijoder)==2){
				if(altura(n->hijoizq->hijoizq) >= altura(n->hijoizq->hijoder)){
					RSI(n); //Caso II
				}else{
					RDI(n); //Caso ID
				}
			//Comprobamos que este equilibrado (solo casos que empiecen por derecha)
			}else if(altura(n->hijoder)-altura(n->hijoizq)==2){
				if(altura(n->hijoder->hijoder) >= altura(n->hijoder->hijoizq)){
					RSD(n); //Caso DI
				}else{
					RDD(n); //Caso DD
				}
			}
		//Recalculamos altura
		actualtura(n);	
		}
	}
}
