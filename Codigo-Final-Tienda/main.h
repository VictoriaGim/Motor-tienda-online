#ifndef _main_
#define _main_

#include <string>
#include <list>
#include "Producto.h"
#include "DiccionarioProductos.h"

using namespace std;

//Función para cambiar de mayúsculas a minúsculas
string minusculas (string cadena);

//Función para leer palabras
bool leer_palabra (string &cadena);

//Función para leer lineas
bool leer_linea (string &cad);

//Escribir contador y linea
void escribir_contador_linea (int contador, string leido);

//Acción para escribir las palabras
void escribir_palabra (string palabra);

//Leen los argumentos del comando y llaman al diccionario para que las implemente
void procesar_insertar(DiccionarioProductos &dic);
void procesar_palabras(DiccionarioProductos &dic);
void procesar_precios(DiccionarioProductos &dic);
void procesar_eliminar(DiccionarioProductos &dic);
void procesar_producto(DiccionarioProductos &dic);
void Interprete (string comando, DiccionarioProductos &dic);

#endif
