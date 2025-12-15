import matplotlib.pyplot as plt

# Données
tailles = [10000, 20000, 50000, 100000, 500000]
temps = [102, 132, 220, 365, 1546]

plt.plot(tailles, temps, marker='o')
plt.xlabel("Taille du fichier (octets)")
plt.ylabel("Temps d'exécution (ms)")
plt.title("Temps d'exécution du Huffman dynamique en fonction de la taille du fichier")

plt.grid(True)
plt.show()