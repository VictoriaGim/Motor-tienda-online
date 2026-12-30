#include <iostream>
#include <sstream>
#include <list>
#include "Producto.h"
#include "Nodo_id.h"

using namespace std;

//Constructor
Nodo_id::Nodo_id(long long d, Producto *p1){
	hijoizq=NULL;
	hijoder=NULL;
	id = d;
	altura =0;
	p=p1;
}
//Destructor (libera ambos subarboles)
Nodo_id::~Nodo_id(){
	delete hijoizq;
	delete hijoder;
}



