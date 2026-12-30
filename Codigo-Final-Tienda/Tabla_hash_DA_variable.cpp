#include <iostream>
#include <sstream>
#include <list>
#include "Par.h"
#include "Producto.h"
#include "Tabla_hash_DA_variable.h"

using namespace std;

//Constructor 
Tabla_hash_DA_variable::Tabla_hash_DA_variable(){
	nelem=0;
	B=1009; //Primo
	T=new list<Par>[B];
}

//Destructor
Tabla_hash_DA_variable::~Tabla_hash_DA_variable(){
	delete[] T;
}
//Getters
int Tabla_hash_DA_variable::getB(){
	return B;
}
int Tabla_hash_DA_variable::getnelem(){
	return nelem;
}

//Funcion Hash utilizamos suma posicional con base=31
unsigned int Tabla_hash_DA_variable::h (string palabra){
	unsigned int total=0;
	for(int i=0; i<palabra.length(); i++){
		total=total*31+palabra[i];
	}
	return total%B;
}

//Función insertar
void Tabla_hash_DA_variable::insertar(string palabra, Producto *p){
	
	//Reestructuramos cuando sea necesario
	if(nelem>2*B){
		reestructurar();
	}
	
	//Calculamos la celda o posicion donde se inserta el valor
	unsigned int pos=h(palabra);
	
	list<Par>::iterator it;
	it=T[pos].begin();
	
	bool esta=false;
	//Recorremos la lista hasta ver si esta en ella el valor o se acabe la lista
	while(it != T[pos].end() && !esta){
		if((*it).getPalabra()==palabra){
			//Añadimos
			esta=true;
			(*it).insertarProducto(p);
		}else{
			it++;
		}
	}
	//Si la palabra no existia creamos un nuevo par
	if(!esta){
		Par nuevo;
		nuevo.setPalabra(palabra);
		nuevo.insertarProducto(p);
		T[pos].push_back(nuevo);
		nelem++;
	}
}
 
list<Producto*> Tabla_hash_DA_variable::consultar(string palabra){
	//Calculamos la posicion o celda
	unsigned int pos=h(palabra);
	
	//Recorremos la lista buscando la palabra
	list<Par>::iterator it;
	it=T[pos].begin();
	bool esta=false;
	
	while(it!=T[pos].end() && !esta){
		if((*it).getPalabra() == palabra){
			esta=true;
		}else{
			it++;
		}
	}
	//Despues de encontrar la palabra obtenemos la lista de productos
	if(esta){
		return (*it).getLista();
	}else{
		list<Producto*> listavacia;
		return listavacia;
	}	
	

	
}

void Tabla_hash_DA_variable::reestructurar(){
	//Guardamos la anterior B
	int Bviejo=B;
	list<Par> *Tviejo = T;
	
	//Ampliamos la tabla
	B=Bviejo*2+1;
	T=new list<Par>[B];
	
	//Recorremos los elementos de la antigua tabla y los copiamos en la nueva
	for(int i=0;i<Bviejo; i++){
		list<Par>::iterator it;
		//Mientras queden en a vieja copiar a la nueva
		for(it=Tviejo[i].begin(); it != Tviejo[i].end(); it++){
			int posicion=h((*it).getPalabra());
			T[posicion].push_back(*it);
		}
	}
	//Liberamos la vieja
	delete[] Tviejo;
}

void Tabla_hash_DA_variable::eliminar(string palabra, Producto *p){
	int pos=h(palabra);
	list<Par>::iterator it;
	it=T[pos].begin();
	while (it!=T[pos].end() &&  (*it).getPalabra()!=palabra){
		it++;
	}
	if(it!=T[pos].end()){
		(*it).eliminarProducto(p);
	}

}

