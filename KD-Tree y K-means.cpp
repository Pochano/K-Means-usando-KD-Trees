
#include <iostream>
#include "KMeans.h"
#include "KDTree.h"
#include <filesystem>



std::vector<std::vector<double>> Csv_DataSet(const std::string& Nombre_Archivo) {

	std::vector<std::vector<double>> Data;
	
	std::ifstream Archivo(Nombre_Archivo);
	if (!Archivo.is_open()) {
		std::cerr << "[Error] No se pudo abrir el archivo: " << Nombre_Archivo << "\n";
		return Data;
	}

	std::string Linea;

	getline(Archivo, Linea);

	while (getline(Archivo, Linea)) {

		std::stringstream ss(Linea);
		std::string Valor;
		std::vector<double> Coordenada;
		while (getline(ss, Valor, ',')) {
			Coordenada.push_back(stod(Valor));
		}
		if (Coordenada.size() == 2) {
			Data.push_back(Coordenada);
		}
	}

	Archivo.close();

	std::cout << "Se cargaron: " << Data.size() << "\n";

	return Data;

}

void Ejecutar_Experimento_K18(const std::vector<std::vector<double>>& Data) {

	int Num_Centroides = 18;
	int Repeticiones = 10;
	std::string Ruta = "C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/";

	KMeans Modelo(Data);

	std::ofstream ArchivoFB(Ruta + "Resultados_Fuerza_Bruta_k18.csv");
	std::ofstream ArchivoKDT(Ruta + "Resultados_KDTree_k18.csv");

	std::ofstream FCentroidesFB(Ruta + "Centroides_FB_k18.csv");
	std::ofstream FCentroidesKDT(Ruta + "Centroides_KDT_k18.csv");

	ArchivoFB << "x,y,cluster_id,tipo,run_id\n";
	ArchivoKDT << "x,y,cluster_id,tipo,run_id\n";
	FCentroidesFB << "cx,cy,run_id\n";
	FCentroidesKDT << "cx,cy,run_id\n";

	for (int Run = 1; Run <= Repeticiones; ++Run) {
		
		std::vector<std::vector<double>> Centroides_Iniciales = Modelo.Generar_Centroides(Data, Num_Centroides);


		//KMeans
		std::vector<std::vector<double>> CentroidesFB = Centroides_Iniciales;
		Modelo.Ejecutar_Fuerza_Bruta(CentroidesFB);

		for (int i = 0; i < Data.size(); i++) {
			int Indice_FB = Modelo.Centroide_Mas_Cercano_FB(Data[i], CentroidesFB);
			ArchivoFB << Data[i][0] << "," << Data[i][1] << "," << Indice_FB << ",FB," << Run << "\n";
		}

		for (auto& Centroide : CentroidesFB) {
			FCentroidesFB << Centroide[0] << "," << Centroide[1] << "," << Run << "\n";
		}

		//KDTree 
		std::vector<std::vector<double>> CentroidesKDT = Centroides_Iniciales;

		Modelo.Ejecutar_KDTree(Data, CentroidesKDT);

		for (int i = 0; i < Data.size(); i++) {
			int Indice_KD = Modelo.Centroide_Mas_Cercano_FB(Data[i], CentroidesKDT);
			ArchivoKDT << Data[i][0] << "," << Data[i][1] << "," << Indice_KD << ",KDTree," << Run << "\n";
		}

		for (auto& Centroide : CentroidesKDT) {
			FCentroidesKDT << Centroide[0] << "," << Centroide[1] << "," << Run << "\n";
		}

	}

}

void Experimento_Tiempos_2400_Puntos(const std::vector<std::vector<double>>& Data) {

	std::vector<int> K_Values = { 5, 15, 25, 50, 75, 100, 150, 200 };
	std::string Ruta = "C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/";

	std::ofstream Archivo(Ruta + "Tiempos_KMeans_2400.csv");
	Archivo << "k,tiempo_fb,tiempo_kdt\n";

	for (int k : K_Values) {

		KMeans Modelo(Data);

		std::vector<std::vector<double>> Centroides_Iniciales = Modelo.Generar_Centroides(Data, k);

		//Fuerza Bruta
		std::vector<std::vector<double>> FB = Centroides_Iniciales;
		auto t1 = std::chrono::high_resolution_clock::now();
		Modelo.Ejecutar_Fuerza_Bruta(FB);
		auto t2 = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double> DurFB = t2 - t1;

		//KD-Tree
		std::vector<std::vector<double>> KDT = Centroides_Iniciales;
		t1 = std::chrono::high_resolution_clock::now();
		Modelo.Ejecutar_KDTree(Data, KDT);
		t2 = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double> DurKD = t2 - t1;

		Archivo << k << "," << DurFB.count() << "," << DurKD.count() << "\n";

		std::cout << "[k=" << k << "] FB=" << DurFB.count() << " s, KD=" << DurKD.count() << " s\n";
	}

	Archivo.close();
	std::cout << "\n[Tiempos guardados en Tiempos_KMeans.csv]\n";
}

void Experimento_Tiempos_Kfijos(const std::vector<std::vector<double>>& Data) {
	std::vector<int> K_Values = { 5, 15, 25, 50, 75 };
	std::vector<int> N_Values = { 1000, 1150, 1300, 1450, 1600, 1750, 1900, 2050, 2200, 2400 };
	std::string Ruta = "C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/";

	std::ofstream Archivo(Ruta + "Tiempos_KMeans_Kfijos.csv");
	Archivo << "n,k,tiempo_fb,tiempo_kdt\n";

	for (int n : N_Values) {
		std::vector<std::vector<double>> SubData(Data.begin(), Data.begin() + n);

		for (int k : K_Values) {
			KMeans Modelo(SubData);

			std::vector<std::vector<double>> Centroides_Iniciales = Modelo.Generar_Centroides(SubData, k);

			// Fuerza Bruta
			std::vector<std::vector<double>> FB = Centroides_Iniciales;
			auto t1 = std::chrono::high_resolution_clock::now();
			Modelo.Ejecutar_Fuerza_Bruta(FB);
			auto t2 = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> DurFB = t2 - t1;

			// KD-Tree
			std::vector<std::vector<double>> KDT = Centroides_Iniciales;
			t1 = std::chrono::high_resolution_clock::now();
			Modelo.Ejecutar_KDTree(Data, KDT);
			t2 = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> DurKD = t2 - t1;

			Archivo << n << "," << k << "," << DurFB.count() << "," << DurKD.count() << "\n";
			std::cout << "[n=" << n << ", k=" << k << "] FB=" << DurFB.count() << " s, KD=" << DurKD.count() << " s\n";
		}
	}

	Archivo.close();
	std::cout << "\n[Tiempos guardados en Tiempos_KMeans_Kfijos.csv]\n";
}

void Experimento_Tiempos_KVariable(const std::vector<std::vector<double>>& Data) {
	std::vector<int> K_Values = { 5, 15, 25, 50, 75, 100, 125, 150, 200 };
	std::vector<int> N_Values = { 1000, 1450, 1900, 2400 };
	std::string Ruta = "C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/";

	std::ofstream Archivo(Ruta + "Tiempos_KMeans_KVariable.csv");
	Archivo << "n,k,tiempo_fb,tiempo_kdt\n";

	for (int n : N_Values) {
		std::vector<std::vector<double>> SubData(Data.begin(), Data.begin() + n);

		for (int k : K_Values) {
			KMeans Modelo(SubData);

			std::vector<std::vector<double>> Centroides_Iniciales = Modelo.Generar_Centroides(SubData, k);

			//Fuerza Bruta
			std::vector<std::vector<double>> FB = Centroides_Iniciales;
			auto t1 = std::chrono::high_resolution_clock::now();
			Modelo.Ejecutar_Fuerza_Bruta(FB);
			auto t2 = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> DurFB = t2 - t1;

			//KD-Tree
			std::vector<std::vector<double>> KDT = Centroides_Iniciales;
			t1 = std::chrono::high_resolution_clock::now();
			Modelo.Ejecutar_KDTree(Data, KDT);
			t2 = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> DurKD = t2 - t1;

			Archivo << n << "," << k << "," << DurFB.count() << "," << DurKD.count() << "\n";
			std::cout << "[n=" << n << ", k=" << k << "] FB=" << DurFB.count() << " s, KD=" << DurKD.count() << " s\n";
		}
	}

	Archivo.close();
	std::cout << "\n[Tiempos guardados en Tiempos_KMeans_KVariable.csv]\n";
}


int main() {

	std::vector<std::vector<double>> Data = Csv_DataSet("C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/Conjunto Puntos Clustering.csv");

	std::vector<std::vector<double>> Data1 = Data;
	
	Ejecutar_Experimento_K18(Data1);
	
	std::vector<std::vector<double>> Data2 = Data;

	Experimento_Tiempos_2400_Puntos(Data2);

	std::vector<std::vector<double>> Data3 = Data;

	Experimento_Tiempos_Kfijos(Data3);

	std::vector<std::vector<double>> Data4 = Data;

	Experimento_Tiempos_KVariable(Data4);
	


	return 0;
}