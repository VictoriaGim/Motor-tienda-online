#include <iostream>
#include <sstream>
#include <list>
#include "main.h"
#include "Producto.h"
#include "DiccionarioProductos.h"

using namespace std;

//Creamos getters (obtener atributos de la clase)
//Getter de ID
long long Producto:: getIdentificador(){
	return identificador;
}
//Getter de Precio
double Producto:: getPrecio(){
	return precio;
}
//Getter de Nombre
string Producto:: getNombre(){
	return nombre;
}
//Getter de Descripción
string Producto:: getDescripcion(){
	return descripcion;
}

//Constructor de Producto
Producto::Producto(){
	identificador=0;
	precio=0.0;
}

//Comprobamos si un ID de otro producto es anterior o no
bool Producto:: es_anterior(Producto &otro){
	if (identificador < otro.identificador){
		return true;
	}else{
		return false;
	}
}

//Leemos atributos de producto
void Producto::leer(){
	cin >> identificador;
	cin.ignore();	//Limpiamos para poder hacer luego un getline
	getline(cin,nombre);
	getline(cin,descripcion);
	cin >> precio;
	cin.ignore();	//Volvemos a limpiar
}

//Imprimimos atributos
void Producto::mostrar(){
	cout<<nombre<<" ("<<identificador<<")"<<endl;
	cout<<"  "<<descripcion<<endl;
	cout<<"  "<<precio<<" euros"<<endl;
}
