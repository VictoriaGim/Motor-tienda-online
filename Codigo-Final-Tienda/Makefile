a.out: DiccionarioProductos.o main.o Producto.o Par.o Tabla_hash_DA_variable.o Nodo.o Arbol_avl.o Arbol_id.o Nodo_id.o
	g++ DiccionarioProductos.o main.o Producto.o Par.o Tabla_hash_DA_variable.o Nodo.o Arbol_avl.o Arbol_id.o Nodo_id.o

Producto.o: Producto.cpp Producto.h main.h DiccionarioProductos.h Tabla_hash_DA_variable.h Par.h Arbol_avl.h Nodo.h Arbol_id.h Nodo_id.h
	g++ -c Producto.cpp
	
Par.o: Par.cpp Par.h Producto.h
	g++ -c Par.cpp
	
Nodo.o: Nodo.cpp Nodo.h Producto.h
	g++ -c Nodo.cpp

Arbol_avl.o: Arbol_avl.cpp Arbol_avl.h Nodo.h Producto.h
	g++ -c Arbol_avl.cpp

Nodo_id.o:Nodo_id.cpp Nodo_id.h Producto.h 
	g++ -c Nodo_id.cpp
	
Arbol_id.o:Arbol_id.cpp Arbol_id.h Nodo_id.h Producto.h
	g++ -c Arbol_id.cpp

Tabla_hash_DA_variable.o: Tabla_hash_DA_variable.cpp Tabla_hash_DA_variable.h Par.h Producto.h
	g++ -c Tabla_hash_DA_variable.cpp

DiccionarioProductos.o: DiccionarioProductos.cpp DiccionarioProductos.h Producto.h Arbol_avl.h Tabla_hash_DA_variable.h Arbol_id.h main.h Par.h Nodo.h Nodo_id.h
	g++ -c DiccionarioProductos.cpp

main.o: main.cpp main.h Producto.h DiccionarioProductos.h Tabla_hash_DA_variable.h Par.h Arbol_avl.h Arbol_id.h Nodo.h Nodo_id.h
	g++ -c main.cpp
