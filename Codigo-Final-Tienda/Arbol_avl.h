#ifndef _Arbol_avl_
#define _Arbol_avl_
#include <list>
#include"Nodo.h"
#include "Producto.h"

using namespace std;

//Creamos clase Arbol_avl
class Arbol_avl {
	private:
		//Los que llevan Nodo *& modifican la estructura
		Nodo *raiz;
		int altura(Nodo *n); //Devuelve altura de un nodo -1 si es NULL
		void actualtura(Nodo *n); //Recalcula la altura del nodo con los hijos
		void RSI(Nodo *&n); //Rotacion simple a la izquierda (caso II)
		void RSD(Nodo *&n); //Rotacion simple a la derecha (caso DD)
		void RDD(Nodo *&n); //Rotacion doble a la izquierda (caso DI) RDD=RSI(n->hijoizq) + RSD(n)
		void RDI(Nodo *&n); //Rotacion doble a la derecha (caso ID) RDI=RSD(n->hijoder) + RSI(n) 
		void buscarRango(Nodo *n, double min, double max, list<Producto*> &resultado);
		void insertarrec(Nodo *&n, double clave, Producto *p); //Insertamos de forma recursiva y rebalanceamos
	public:
		Arbol_avl();	//Constructor
		~Arbol_avl();	//Destructor
		void insertar(Producto *p); //LLama a la otra insertar recursiva
		list<Producto*> precios(double min, double max); //LLama a buscarango y ordena por id
		void eliminar(Producto *p); //Ejercicio extra 304
		

};
#endif
