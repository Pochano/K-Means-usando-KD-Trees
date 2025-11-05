#include "KDTree.h"

KDTree::KDTree() : Root(nullptr), Dimensiones(2), Indice_Dimension(0){} 

KDTree::KDTree(int Num_Dimensiones, int Inicial) {

	Root = nullptr;
	if (Num_Dimensiones < 1) {
		std::cout << "[Error]: Ingrese una cantidad mayor o igual a una dimension\n";
		Dimensiones = 0;
		Indice_Dimension = 0;
		Root = nullptr;
		return;
	}
	else {
		Dimensiones = Num_Dimensiones;
	}

	if (Inicial < 1 || Inicial > Num_Dimensiones) {
		std::cout << "[Error]: Ingrese una dimension valida donde comenzar\n";
		Dimensiones = 0;
		Indice_Dimension = 0;
		Root = nullptr;
		return;
	}
	else {
		Indice_Dimension = Inicial - 1;
	}
}

void KDTree::Insertar(const std::vector<double>& Punto_Insertado, int Indi) {

	Root = Insertar_Recursivo(Punto_Insertado, Root, 0, Indi);

}

NodoKD* KDTree::Insertar_Recursivo(const std::vector<double>& Punto_Insertado, NodoKD* Nodo, int Profundidad, int Indi) {

	if (Nodo == nullptr) {
		return new NodoKD(Punto_Insertado, Indi);
	}

	int Eje_Dimensional = (Indice_Dimension + Profundidad) % Dimensiones;

	if (Punto_Insertado[Eje_Dimensional] < Nodo->Punto[Eje_Dimensional]) {
		Nodo->Nodos[0] = Insertar_Recursivo(Punto_Insertado, Nodo->Nodos[0], Profundidad + 1, Indi);
	}
	else {
		Nodo->Nodos[1] = Insertar_Recursivo(Punto_Insertado, Nodo->Nodos[1], Profundidad + 1, Indi);
	}

	return Nodo;

}

bool KDTree::Buscar(const std::vector<double>& Punto_Buscado) {
	
	if (Buscar_Recursivo(Punto_Buscado, Root, 0)) {

		std::cout << "Se encontro el Punto {";

		for (int i = 0; i < Dimensiones; i++) {

			std::cout << Punto_Buscado[i];

			if (i != Dimensiones - 1) {
				std::cout << ", ";
			}
		}
		std::cout << "}.\n";

		return true;

	}
	else {
		std::cout << "No se encontro el Punto {";

		for (int i = 0; i < Dimensiones; i++) {

			std::cout << Punto_Buscado[i];

			if (i != Dimensiones - 1) {
				std::cout << ", ";
			}
		}
		std::cout << "}.\n";

		return false;
	}
	 
}

bool KDTree::Buscar_Recursivo(const std::vector<double>& Punto_Buscado, NodoKD* Nodo, int Profundidad) {

	if (Nodo == nullptr) {
		return false;
	}

	if (Nodo->Punto == Punto_Buscado) {
		return true;
	}

	int Eje_Dimensional = (Indice_Dimension + Profundidad) % Dimensiones;

	if (Punto_Buscado[Eje_Dimensional] < Nodo->Punto[Eje_Dimensional]) {
		return Buscar_Recursivo(Punto_Buscado, Nodo->Nodos[0], Profundidad + 1);
	}
	else {
		return Buscar_Recursivo(Punto_Buscado, Nodo->Nodos[1], Profundidad + 1);
	}



}

NodoKD* KDTree::Vecino_Cercano(const std::vector<double>& Punto_Base) {

	if (Root == nullptr) {
		return nullptr;
	}

	double Mejor_Distancia = std::numeric_limits<double>::max();
	NodoKD* Mejor_Nodo = nullptr;

	Vecino_Cercano_Recursivo(Punto_Base, Root, 0, Mejor_Nodo, Mejor_Distancia);

	return Mejor_Nodo;
}

void KDTree::Vecino_Cercano_Recursivo(const std::vector<double>& Punto_Base, NodoKD* Nodo, int Profundidad,
	NodoKD*& Mejor_Nodo, double& Mejor_Distancia) {

	if (Nodo == nullptr) {
		return;
	}

	double Distancia_Actual = Distancia_Euclediana(Punto_Base, Nodo->Punto);

	if (Distancia_Actual < Mejor_Distancia) {
		Mejor_Distancia = Distancia_Actual;
		Mejor_Nodo = Nodo;
	}

	int Eje_Dimensional = (Indice_Dimension + Profundidad) % Dimensiones;

	NodoKD* Siguiente = nullptr;
	NodoKD* Otro = nullptr;

	if (Punto_Base[Eje_Dimensional] < Nodo->Punto[Eje_Dimensional]) {
		Siguiente = Nodo->Nodos[0];
		Otro = Nodo->Nodos[1];
	}
	else {
		Siguiente = Nodo->Nodos[1];
		Otro = Nodo->Nodos[0];
	}

	Vecino_Cercano_Recursivo(Punto_Base, Siguiente, Profundidad + 1, Mejor_Nodo, Mejor_Distancia);

	double Diferencia = std::abs(Punto_Base[Eje_Dimensional] - Nodo->Punto[Eje_Dimensional]);

	if (Diferencia < Mejor_Distancia) {
		Vecino_Cercano_Recursivo(Punto_Base, Otro, Profundidad + 1, Mejor_Nodo, Mejor_Distancia);
	}

}

double KDTree::Distancia_Euclediana(const std::vector<double>& a, const std::vector<double>& b) {

	double Suma = 0.0;

	for (int i = 0; i < Dimensiones; i++) {
		double Diferencia = a[i] - b[i];
		Suma += Diferencia * Diferencia;
	}

	return sqrt(Suma);

}
