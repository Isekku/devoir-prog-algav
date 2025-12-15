import matplotlib.pyplot as plt

# Données
alphabets = [2, 4, 8, 16, 32, 64, 128, 256, 512, 1024]
temps = [81, 90, 95, 105, 115, 125, 137, 150, 166, 195]

plt.plot(alphabets, temps, marker='o')
plt.xlabel("Taille du fichier (octets)")
plt.ylabel("Temps d'exécution (ms)")
plt.title("Temps d'exécution du Huffman dynamique en fonction de la taille de l'alphabet")

plt.grid(True)
plt.show()