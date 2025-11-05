#include "KMeans.h"

KMeans::KMeans(const std::vector<std::vector<double>> Datos) {
	Data = Datos;
}

void KMeans::Ejecutar_Fuerza_Bruta(std::vector<std::vector<double>>& Centroides) {

	int Cantidad_Maxima_Iteraciones = 100;
	Iteraciones = 0;

	std::vector<int> Asignaciones_Ant(Data.size(), -1);
	bool Convergido = false;

	auto Inicio = std::chrono::high_resolution_clock::now();

	while (!Convergido && Iteraciones < Cantidad_Maxima_Iteraciones) {

		std::vector<int> Asignaciones_Centroide(Data.size());
		for (int i = 0; i < Data.size(); i++)
			Asignaciones_Centroide[i] = Centroide_Mas_Cercano_FB(Data[i], Centroides);

		std::vector<std::vector<double>> Nuevos_Centroides = Mover_Centroides(Data, Asignaciones_Centroide, Centroides.size(), Centroides);

		Convergido = (Asignaciones_Centroide == Asignaciones_Ant);

		Centroides = Nuevos_Centroides;
		Asignaciones_Ant = Asignaciones_Centroide;
		Iteraciones++;
	}

	auto Fin = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> Duracion = Fin - Inicio;

	std::cout << "[KMeans Fuerza Bruta] Iteraciones: " << Iteraciones
		<< " ? Tiempo: " << Duracion.count() << " s\n";
}

void KMeans::Ejecutar_KDTree(const std::vector<std::vector<double>>& Data_Nueva, std::vector<std::vector<double>>& Centroides) {

	int Cantidad_Maxima_Iteraciones = 100;
	int Iteraciones = 0;

	std::vector<int> Asignaciones_Ant(Data_Nueva.size(), -1);
	bool Convergido = false;

	auto Inicio = std::chrono::high_resolution_clock::now();

	while (!Convergido && Iteraciones < Cantidad_Maxima_Iteraciones) {

		KDTree Arbol(Centroides[0].size(), 1);
		for (int j = 0; j < Centroides.size(); ++j)
			Arbol.Insertar(Centroides[j], j);

		std::vector<int> Asignaciones_Centroide(Data_Nueva.size());
		for (int i = 0; i < Data_Nueva.size(); i++)
			Asignaciones_Centroide[i] = Arbol.Vecino_Cercano(Data_Nueva[i])->Indice_Centroide;

		int cambios = 0;
		for (int i = 0; i < Data_Nueva.size(); i++)
			if (Asignaciones_Centroide[i] != Asignaciones_Ant[i])
				cambios++;

		std::vector<std::vector<double>> Nuevos_Centroides = Mover_Centroides(Data_Nueva, Asignaciones_Centroide, Centroides.size(), Centroides);

		Convergido = (Asignaciones_Centroide == Asignaciones_Ant);

		Centroides = Nuevos_Centroides;
		Asignaciones_Ant = Asignaciones_Centroide;
		Iteraciones++;
	}

	auto Fin = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> Duracion = Fin - Inicio;

	std::cout << "[KMeans usando KD-Tree] Iteraciones: " << Iteraciones
		<< " ? Tiempo: " << Duracion.count() << " s\n";
}

std::vector<std::vector<double>> KMeans::Generar_Centroides(const std::vector<std::vector<double>>& Data, int Num_Centroides) {

	double MinX = std::numeric_limits<double>::max();
	double MaxX = std::numeric_limits<double>::lowest();
	double MinY = std::numeric_limits<double>::max();
	double MaxY = std::numeric_limits<double>::lowest();

	for (auto& Punto : Data) {
		MinX = std::min(MinX, Punto[0]);
		MaxX = std::max(MaxX, Punto[0]);
		MinY = std::min(MinY, Punto[1]);
		MaxY = std::max(MaxY, Punto[1]);
	}

	// Evitar caso de rango cero
	if (MaxX - MinX < 1e-9) MaxX = MinX + 1e-3;
	if (MaxY - MinY < 1e-9) MaxY = MinY + 1e-3;

	std::mt19937 gen(std::random_device{}());
	std::uniform_real_distribution<> LimiteX(MinX, MaxX);
	std::uniform_real_distribution<> LimiteY(MinY, MaxY);

	std::vector<std::vector<double>> Centroides(Num_Centroides, std::vector<double>(2));

	for (int i = 0; i < Num_Centroides; i++) {
		Centroides[i][0] = LimiteX(gen);
		Centroides[i][1] = LimiteY(gen);
	}

	return Centroides;
}

double KMeans::Distancia_Euclediana(const std::vector<double>& a, const std::vector<double>& b) {
	double Suma = 0.0;
	for (int i = 0; i < a.size(); i++) {
		double Diferencia = a[i] - b[i];
		Suma += Diferencia * Diferencia;
	}
	return std::sqrt(Suma);
}

int KMeans::Centroide_Mas_Cercano_FB(const std::vector<double>& Punto_Evaluar, const std::vector<std::vector<double>>& Centroides) {
	
	double Mejor_Distancia = 1e12;
	int Mejor_Indice = -1;

	for (int i = 0; i < Centroides.size(); i++) {
		
		double Distancia = Distancia_Euclediana(Punto_Evaluar, Centroides[i]);

		if (Distancia < Mejor_Distancia) {
			Mejor_Distancia = Distancia;
			Mejor_Indice = i;
		}

	}

	return Mejor_Indice;

}

std::vector<std::vector<double>> KMeans::Mover_Centroides( const std::vector<std::vector<double>>& Data, const std::vector<int>& Asignaciones,
	int Num_Centroides, const std::vector<std::vector<double>>& Centroides_Actuales) {

	std::vector<std::vector<double>> Nuevos_Centroides = Centroides_Actuales;

	std::vector<int> Conteo(Num_Centroides, 0);

	for (int i = 0; i < Data.size(); ++i) {
		int c = Asignaciones[i];
		Nuevos_Centroides[c][0] += Data[i][0];
		Nuevos_Centroides[c][1] += Data[i][1];
		Conteo[c]++;
	}

	for (int i = 0; i < Num_Centroides; i++) {
		if (Conteo[i] > 0) {
			Nuevos_Centroides[i][0] /= Conteo[i];
			Nuevos_Centroides[i][1] /= Conteo[i];
		}
	}

	return Nuevos_Centroides;
}