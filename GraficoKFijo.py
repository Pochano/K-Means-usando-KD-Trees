import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/Tiempos_KMeans_Kfijos.csv")

k_values = sorted(df['k'].unique())
colors = {'FB': 'blue', 'KDTree': 'red'}

for k in k_values:
    df_k = df[df['k'] == k]
    
    plt.figure(figsize=(8,5))
    plt.plot(df_k['n'], df_k['tiempo_fb'], marker='o', color=colors['FB'], label='Fuerza Bruta')
    plt.plot(df_k['n'], df_k['tiempo_kdt'], marker='s', color=colors['KDTree'], label='KD-Tree')
    
    plt.title(f"K-Means: Comparación de tiempos para k={k}")
    plt.xlabel("Número de puntos n")
    plt.ylabel("Tiempo de ejecución (s)")
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    
    plt.savefig(f"Tiempos_KFijo_k{k}.png")  # Guarda como PNG
    plt.close()