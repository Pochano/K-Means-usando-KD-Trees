import pandas as pd
import matplotlib.pyplot as plt

Ruta = "C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/"

df = pd.read_csv(Ruta + "Tiempos_KMeans_2400.csv")

plt.figure(figsize=(8,5))
plt.plot(df.k, df.tiempo_fb, marker='o', label='Fuerza Bruta')
plt.plot(df.k, df.tiempo_kdt, marker='o', label='KD-Tree')
plt.xlabel("Número de Clusters (k)")
plt.ylabel("Tiempo (segundos)")
plt.title("Comparación de Tiempos: Fuerza Bruta vs KD-Tree")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("Tiempos_KMeans_2400.png")
plt.close()