#include <iostream>
#include <sstream>
#include <list>
#include "main.h"
#include "DiccionarioProductos.h"
#include "Producto.h"
using namespace std;

//Función para cambiar de mayúsculas a minisculas
string minusculas (string cadena){
	string salida;
	salida=cadena;
	 for (unsigned i= 0; i<cadena.length(); i++) {
		 if (cadena[i]>='A' && cadena[i]<='Z'){
			 salida[i]=cadena[i]+' ';
		}else if(cadena[i]==(char)0xC3){
			salida[i]=cadena[i];
			if (cadena[i+1]==(char)0x81){
				salida[i+1]=(char)0xA1;
			}else if (cadena[i+1]==(char)0x89){
				salida[i+1]=(char)0xA9;
			}else if (cadena[i+1]==(char)0x8D){
				salida[i+1]=(char)0xAD;
			}else if (cadena[i+1]==(char)0x93){
				salida[i+1]=(char)0xB3;
			}else if (cadena[i+1]==(char)0x9A){
				salida[i+1]=(char)0xBA;
			}else if (cadena[i+1]==(char)0x9C){
				salida[i+1]=(char)0xBC;
			}else if (cadena[i+1]==(char)0x91){
				salida[i+1]=(char)0xB1;
			}else{
				salida[i+1]=cadena[i+1];
			}
			i++;
		}else{
			 salida[i]=cadena[i];
		}
	}	
	return salida;
}

//Función para leer palabras
bool leer_palabra (string &cadena){
	if(cin>>cadena){ //Leemos una palabra de la cadena
		return true;
	}else{
		return false;
	} 
}

//Función para leer lineas
bool leer_linea (string &cad){
	if(getline(cin, cad)){	//Leemos una linea de la cadena
		return true;
	}else{
		return false;
	} 
}

//Escribir contador y linea
void escribir_contador_linea (int contador, string leido){
	cout << contador<<". ";
	cout<<leido<<endl;
}

//Acción para escribir las palabras
void escribir_palabra (string palabra){
	istringstream iss(palabra);
	while(iss >> palabra){ //Imprime palabras separadas por espacios
		cout<<palabra<<endl; 
	}
}

void procesar_insertar(DiccionarioProductos &dic){
	//Creamos un nuevo producto cada vez
	Producto p;
	p.leer();
	dic.insertar(p);
	cout << dic.numElem() << " "<<"productos"<<endl;
}

void procesar_palabras(DiccionarioProductos &dic){
	string palabra;
	cin >> palabra;
	cin.ignore();
	dic.palabras(palabra);
}

void procesar_precios(DiccionarioProductos &dic){
	double min, max;
	cin>>min>>max;
	cin.ignore(); //Limpiamos
	dic.precios(min,max);
}

void procesar_eliminar(DiccionarioProductos &dic){
	long long identificador;
	cin >> identificador;
	cin.ignore(); //Limpiamos
	dic.eliminar(identificador);
	cout << dic.numElem() << " productos" << endl;
}

void procesar_producto(DiccionarioProductos &dic){
	long long identificador;
	cin>>identificador;
	cin.ignore(); //Limpiamos
	dic.producto(identificador);
		
}

void Interprete (string comando, DiccionarioProductos &dic){
	if (comando=="insertar") procesar_insertar(dic);
	else if (comando=="palabras") procesar_palabras(dic);
	else if (comando=="precios") procesar_precios(dic);
	else if (comando=="eliminar") procesar_eliminar(dic);
	else if (comando=="producto") procesar_producto(dic);
}

int main(void){
	DiccionarioProductos diccionario;
	string comando;
	while(cin>>comando){
		Interprete(comando, diccionario);
	}
}
