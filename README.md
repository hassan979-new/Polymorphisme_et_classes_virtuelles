
# 🧮 Polymorphisme et classes virtuelles 

## 📘 Description

Ce document regroupe plusieurs projets C++ illustrant des concepts avancés de la programmation orientée objet :

- classes abstraites et méthodes virtuelles pures

- Polymorphisme dynamique avec pointeurs

- Surcharge et encapsulation vectorielle

- Traitement modulaire de texte

- Calculs vectoriels appliqués à la lumière et au son

## 📂 Project Structure
````
projets
├── SortieAudio/
│   └── sortie_audio.cpp
├── Lumiere/
│   └── lumiere.cpp
├── PluginTexte/
│   └── plugin_texte.cpp
└── README.md
````


## ⚙️ Features

### **1.** SortieAudio – Interface audio polymorphe
class abstarit SortieAudio :

- Méthodes virtuelles pures : ouvrir(), jouer(), fermer()

Trois classes dérivées :

- HautParleur, CasqueBT, SortieHDMI

- Chaque classe redéfinit les méthodes selon son comportement

Fonction tester() :

- Utilise un pointeur SortieAudio* pour tester n’importe quel périphérique

- Utilisation de ``vector<SortieAudio*>`` et delete pour libérer la mémoire


### **2.** Lumière – Calcul d’éclairage avec vecteurs
Structure Vec3 :

- Opérations vectorielles : soustraction, produit scalaire, normalisation

classe abstrait Lumiere :

- Méthode virtuelle intensite() pour calculer l’éclairage

Trois classes dérivées :

- LumiereDirectionnelle, LumierePonctuelle, LumiereSpot

- Chacune calcule l’intensité selon sa logique

Fonction calculerEclairage() :

- Additionne les intensités de toutes les lumières pour un point donné

### **3.** PluginTexte – Interface modulaire de traitement linguistique
classe abstrait Plugin :

- Méthodes virtuelles : nom(), traiter()

- Méthode statique creePlugin() pour instancier dynamiquement

Trois classes dérivées :

- CorrecteurOrthographique → corrige les fautes typiques

- TraducteurAnglais → traduit certains mots français vers l’anglais

- AnalyseurStyle → détecte les phrases trop longues (>15 mots)

- Utilisation de vector<unique_ptr<Plugin>> pour appliquer les traitements en chaîne
## 🖥️ Example Execution


### Gestion de périphériques audio :

### Moteur de rendu 3D : 
##### input:
```
vector<Vec3> points = {
        Vec3(1, 0, 0),
        Vec3(0, 2, 1),
        Vec3(3, 3, 3)};
```
##### output
### Système de plugins de traitement de texte :
##### input:
```
string texte1 = "bonjor mensio";
string texte2 = "Binvonie mensio";
```
##### output
## 💡 Concepts Practiced

- Interfaces abstraites pour modéliser des comportements génériques

- Polymorphisme dynamique pour manipuler des objets via des pointeurs

- Traitement modulaire et extensible des données

- Calculs vectoriels appliqués à des cas concrets (lumière, son, texte)

## 🧑‍💻 Author

- 👤 Agouram Hassan
- 🏫 Programmation orientée objet : C++
- 🎓 Instructor	Mr.LACHGAR
- 📅 26	October 2025
