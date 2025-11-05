import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.colors as mcolors

Ruta = "C:/Users/Pochano/Desktop/UCSP/VI Semestre/Estructuras de Datos Avanzadas/KD-Tree y K-means/Archivos CSV/"

Fuerza_Bruta = pd.read_csv(Ruta + "Resultados_Fuerza_Bruta_k18.csv")
KD_Tree = pd.read_csv(Ruta + "Resultados_KDTree_k18.csv")
Centroides_FB = pd.read_csv(Ruta + "Centroides_FB_k18.csv")
Centroides_KDT = pd.read_csv(Ruta + "Centroides_KDT_k18.csv")

colormap = plt.cm.get_cmap("tab20")

for Run in range(1, 11):
    FB_Run = Fuerza_Bruta[Fuerza_Bruta.run_id == Run]
    KDT_Run = KD_Tree[KD_Tree.run_id == Run]
    Centroides_FB_Run = Centroides_FB[Centroides_FB.run_id == Run]
    Centroides_KDT_Run = Centroides_KDT[Centroides_KDT.run_id == Run]

    # Fuerza Bruta
    plt.figure(figsize=(7,7))
    for cluster in FB_Run.cluster_id.unique():
        cluster_points = FB_Run[FB_Run.cluster_id == cluster]
        plt.scatter(cluster_points.x, cluster_points.y, s=12, 
                    color=colormap(cluster), label=f"Cluster {cluster}", alpha=0.7)
        cx, cy = Centroides_FB_Run.iloc[cluster][["cx", "cy"]]
        plt.scatter(cx, cy, s=250, marker='X', edgecolor='black', 
                    color=colormap(cluster), linewidth=1.5)
    plt.title(f"Fuerza Bruta - Run {Run}")
    plt.savefig(f"Clusters_FB_Run{Run}.png")
    plt.close()

    # KD-Tree
    plt.figure(figsize=(7,7))
    for cluster in KDT_Run.cluster_id.unique():
        cluster_points = KDT_Run[KDT_Run.cluster_id == cluster]
        plt.scatter(cluster_points.x, cluster_points.y, s=12,
                    color=colormap(cluster), label=f"Cluster {cluster}", alpha=0.7)
        cx, cy = Centroides_KDT_Run.iloc[cluster][["cx", "cy"]]
        plt.scatter(cx, cy, s=250, marker='X', edgecolor='black',
                    color=colormap(cluster), linewidth=1.5)
    plt.title(f"KD-Tree - Run {Run}")
    plt.savefig(f"Clusters_KDT_Run{Run}.png")
    plt.close()