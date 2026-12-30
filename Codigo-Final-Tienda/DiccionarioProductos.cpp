#include <iostream>
#include <sstream>
#include <list>
#include "main.h"
#include "Producto.h"
#include "DiccionarioProductos.h"

using namespace std;

//Constructor de DiccionarioProducto
DiccionarioProductos::DiccionarioProductos(){
	contador=0;
}

//Insertar nuevo producto en la colección diccionario
void DiccionarioProductos::insertar(Producto nuevo) {
	//Insertamos de forma ordenada en la lista por número de id
	list <Producto>::iterator it;	//Recorrer una lista de productos
	if(lista.empty() || lista.back().es_anterior(nuevo)){
		lista.push_back(nuevo);
		it=--lista.end();
	}else{
		it=lista.begin();	
		while(it!=lista.end() && (*it).es_anterior(nuevo)){ //Comparamos id para que el nuevo sea el último en orden
			it++;
		}
		it=lista.insert(it, nuevo);	//Insertamos el nuevo producto en la lista
	}
	contador++;
	
	//Insertamos el nuevo producto en la tabla hash
	Producto *p=&(*it);
	string palabra;
		
	//Insetamos nombre
	istringstream nombre((*it).getNombre());
	while(nombre>>palabra){
		tabla.insertar(minusculas(palabra), p);
	}
	
	//Insertamos descripción
	istringstream descripcion((*it).getDescripcion());
	while(descripcion>>palabra){
		tabla.insertar(minusculas(palabra), p);
	}
	
	//Insertamos el nuevo producto en los Árboles
	arbol.insertar(p); //Insertamos por precio
	arbol_id.insertar(p); //Insertamos por identificador (Ejercicio extra 303)
}

//Eliminar un producto por su ID
void DiccionarioProductos:: eliminar (long long id) {
	//Elimiinamos el producto de la Tabla Hash
	list <Producto>::iterator it;
	it=lista.begin();
	while(it!=lista.end() && (*it).getIdentificador()!=id){ //Mientras que el ID del producto de la lista no sea el buscado seguimos avanzando
		it++;
	}
	if(it!=lista.end()){
		Producto *p=&(*it); //Puntero que esta dentro de la lista que apunta al prodcuto
		string palabras;
		
		//Quitamos el nombre
		istringstream nombre(p->getNombre());
		while(nombre>>palabras){
			tabla.eliminar(minusculas(palabras), p);
		}

		//Quitamos la descripción
		istringstream Descripcion(p->getDescripcion());
		while(Descripcion>>palabras){
			tabla.eliminar(minusculas(palabras), p);
		}

		//Eliminamos el producto de los Árboles
		arbol.eliminar(p); //Elimnarlo del árbol de precio
		arbol_id.eliminar(p); //Elimnarlo del árbol de ID

		lista.erase(it);	//Por último lo eliminamos de la lista para que siga recorriendolo
		contador--;
	}
}

//Consultar un producto en el diccionario según su identificador
void DiccionarioProductos:: producto (long long id){
	//Imprimimos id
	cout<<"producto "<< id <<endl;
	Producto *p=NULL;
	arbol_id.consultar(id, p);
	
	//Imprime si se ha encontrado el ID en el árbol
	if (p==NULL){
		cout<<"Total: 0 productos"<<endl;
	}else{
		cout<<"1. ";
		p->mostrar();	//Mostramos producto buscado
		cout<<"Total: 1 productos"<<endl;
	}
}

//Busca en la colección Diccionario los productos que tenga un precio entre ese rango y los muestra en orden de identificador
void DiccionarioProductos:: precios (double min, double max){
	cout<<"precios "<< min <<" "<<max<<endl;
	int con=0;
	
	//Busca en el árbol entre el rango establecido y los muestra
	list<Producto*>::iterator it;
	list<Producto*> resultado = arbol.precios(min,max);
	for(it=resultado.begin(); it!=resultado.end();it++){
		con++;
		cout << con << ". ";
		(*it)->mostrar();
	}
	cout <<"Total: "<<con <<" productos"<<endl;
}

//Mostrar los productos que contienen una palabra
void DiccionarioProductos:: palabras (string palabra){
	cout<<"palabras "<< palabra <<endl;
	list<Producto*> resultado = tabla.consultar(minusculas(palabra));
	int con=0;
	list<Producto*>::iterator it;
	for(it=resultado.begin(); it!=resultado.end(); it++){
		con++;
		cout<<con<<". ";
		(*it)->mostrar();
	}
	cout <<"Total: "<<con <<" productos"<<endl;
}

