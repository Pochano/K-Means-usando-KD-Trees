
#ifndef KMEANS_H
#define KMEANS_H

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cmath>
#include <random>
#include <fstream>
#include <sstream>
#include <chrono>
#include "KDTree.h"

class KMeans
{

	
	std::vector<std::vector<double>> Centroides_KM;
	int Iteraciones = 0;

public:

	std::vector<std::vector<double>> Data;

	KMeans(const std::vector<std::vector<double>> Datos);

	void Ejecutar_Fuerza_Bruta(std::vector<std::vector<double>>& Centroides);
	void Ejecutar_KDTree(const std::vector<std::vector<double>>& Datos_N, std::vector<std::vector<double>>& Centroides);

	double Distancia_Euclediana(const std::vector<double>& a, const std::vector<double>& b);
	std::vector<std::vector<double>> Generar_Centroides(const std::vector<std::vector<double>>& Data, int Num_Centroides);
	int Centroide_Mas_Cercano_FB(const std::vector<double>& Punto, const std::vector<std::vector<double>>& Centroides);
	std::vector<std::vector<double>>Mover_Centroides(const std::vector<std::vector<double>>& Data,const std::vector<int>& Asignaciones, int Num_Centroides, const std::vector<std::vector<double>>& Centroides_Actuales);

};

#endif