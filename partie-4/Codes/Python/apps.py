import csv
import random

# Chargement des titres depuis contenu.csv
with open('CSV/contenu.csv', newline='') as f_contenu:
    reader = csv.DictReader(f_contenu)
    titres = [row['titre'] for row in reader if row['titre']]

# Chargement des genres depuis appAvis.csv (tous les genre_pref uniques)
with open('CSV/appAvis.csv', newline='') as f_appavis:
    reader = csv.DictReader(f_appavis)
    genres = list(set(row['genre_pref'] for row in reader if row['genre_pref']))

# Nombre d'entrées à générer
nombre_lignes = 1500

with open('CSV/souhait.csv', 'w', newline='') as f_out:
    fieldnames = ['idAAv', 'nom', 'genre']
    writer = csv.DictWriter(f_out, fieldnames=fieldnames)
    writer.writeheader()

    for _ in range(nombre_lignes):
        idAAv = random.randint(1, 1071)          # idAAv aléatoire entre 1 et 1071
        nom = random.choice(titres)               # titre aléatoire depuis contenu.csv
        genre = random.choice(genres)             # genre aléatoire depuis appAvis.csv

        writer.writerow({
            'idAAv': idAAv,
            'nom': nom,
            'genre': genre
        })

print("✅ souhait.csv généré avec idAAv aléatoire entre 1 et 1071, nom et genre aléatoires.")
