import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/Tiempos_KMeans_KVariable.csv")

N_values = [1000, 1450, 1900, 2400]

for n in N_values:
    subset = df[df['n'] == n]

    plt.figure(figsize=(8, 6))
    plt.plot(subset['k'], subset['tiempo_fb'], marker='o', label='Fuerza Bruta')
    plt.plot(subset['k'], subset['tiempo_kdt'], marker='x', label='KD-Tree')

    plt.xlabel("Número de clusters (k)")
    plt.ylabel("Tiempo de ejecución [s]")
    plt.title(f"Tiempo de ejecución K-Means (n={n})")
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    
    plt.savefig(f"Tiempos_NFijo_n{n}.png")
    plt.close()