import matplotlib.pyplot as plt

# Données
labels = ['Biaisée', 'Uniforme']
compression_rate = [3.74056, 1.39235]

# Création du graphique
plt.figure(figsize=(6,4))
plt.bar(labels, compression_rate, color=['#cdeefd', '#ffdbe0'])
plt.ylim(0,4)
plt.ylabel("Taux de décompression")
plt.title("Comparaison du taux de décompression")
for i, v in enumerate(compression_rate):
    plt.text(i, v + 0.02, f"{v:.2f}", ha='center')
plt.show()
