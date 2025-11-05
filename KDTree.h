
#ifndef KDTREE_H 
#define KDTREE_H

#include <iostream>
#include <vector>

struct NodoKD {

	std::vector<double> Punto;
	int Indice_Centroide;
	NodoKD* Nodos[2] = { 0,0 };

	NodoKD(const std::vector<double>& p, int idx) : Punto(p), Indice_Centroide(idx) {
		Nodos[0] = Nodos[1] = nullptr;
	}

};


class KDTree {

private:

	NodoKD* Root;
	int Dimensiones;
	int Indice_Dimension;

	double Distancia_Euclediana(const std::vector<double>& a, const std::vector<double>& b);
	
	NodoKD* Insertar_Recursivo(const std::vector<double>& Punto_Insertado, NodoKD* Nodo, int Profundidad, int Indi);
	bool Buscar_Recursivo(const std::vector<double>& Punto_Buscado, NodoKD* Nodo, int Profundidad);
	void Vecino_Cercano_Recursivo(const std::vector<double>& Punto_Base, NodoKD* Nodo, int Profundidad,
		NodoKD*& Mejor_Nodo, double& Mejor_Distancia);
	


public:

	KDTree();
	KDTree(int Dim, int Inicial);

	void Insertar(const std::vector<double>& Punto_Insertado, int Indi);
	bool Buscar(const std::vector<double>& Punto_Buscado);
	NodoKD* Vecino_Cercano(const std::vector<double>& Punto_Base);
	

};

#endif

