#ifndef _Arbol_id_
#define _Arbol_id_
#include <list>
#include"Nodo_id.h"
#include "Producto.h"

using namespace std;

//Creamos clase Arbol_id
class Arbol_id {
	private:
		//Los que llevan Nodo *& modifican la estructura
		Nodo_id *raiz;
		int altura(Nodo_id *n); //Devuelve altura de un nodo -1 si es NULL
		void actualtura(Nodo_id *n); //Recalcula la altura del nodo con los hijos
		void RSI(Nodo_id *&n); //Rotacion simple a la izquierda (caso II)
		void RSD(Nodo_id *&n); //Rotacion simple a la derecha (caso DD)
		void RDD(Nodo_id *&n); //Rotacion doble a la izquierda (caso DI) RDD=RSI(n->hijoizq) + RSD(n)
		void RDI(Nodo_id *&n); //Rotacion doble a la derecha (caso ID) RDI=RSD(n->hijoder) + RSI(n) 
		void buscarID(Nodo_id *n,long long id, Producto *&p1);//Buscamos producto con el id indicado
		void insertarrec(Nodo_id *&n, long long id, Producto *p1);//Insertamos de forma recursiva y rebalanceamos
		void eliminarrec(Nodo_id *&n, long long id);//Usamos la eliminación implementada en el Árbol_avl
	public:
		Arbol_id();	//Constructor
		~Arbol_id();	//Destructor
		void insertar(Producto *p); //LLama a la otra insertar recursiva
		void consultar(long long d, Producto *&p);
		void eliminar(Producto *p); //Ejercicio extra 304
};
#endif
