# Project S - AstroJump

## À propos
AstroJump est un jeu de plateforme où vous contrôlez un astronaute naviguant à travers divers environnements spatiaux. Le jeu comprend des mécanismes de gravité, des obstacles et des objets à collecter.

## Contributeurs et licence
- Léa Bourgeois @p2301760
- Octave Louvel @p2303652

## Organisation de l'archive 
- `bin/` : Contient les exécutables générés 
- `build/` : Contient les fichiers de construction générés par CMake
- `data/` : Contient les fichiers de données, comme la police d'écriture utilisée 
- `doc/` : Contient la documentation générée par Doxygen
- `src/` : Contient les fichiers source du projet
- `obj/` : Contient les fichiers objets générés
- `audio/` : Contient les fichiers audio utilisés 
- `sprites/` : Contient les visuels du jeu
- `levels/` : Contient les fichiers de niveaux du jeu  
- `log/` : Contient les scripts d'analyse  pour debugger  


## Pour commencer

### Prérequis
- Git
- CMake (3.10+)
- Compilateur C++ (GCC, Clang, ou MSVC)
- Bibliothèques SDL2 (pour la version graphique)
- Python 3, matplotlib et numpy (pour la visualisation en mode texte)

### Cloner le dépôt
```
git clone https://forge.univ-lyon1.fr/p2301760/projet-s.git
cd projet-s
```

## Compilation et exécution (Linux/Unix)

### Configuration initiale
```
mkdir build
cd build
cmake ../CMakeLists.txt
```

### Version graphique (SDL) - Recommandée
```
# Depuis le répertoire build
make astrojump # ou ninja astrojump
cd ../bin
./astrojump
```

### Version mode texte
```
# Depuis le répertoire build
make astrojump_txt # ou ninja astrojump_txt
cd ../log
```

#### Visualiser les parties en mode texte
```
# Créer un environnement virtuel (depuis la racine du projet)
python3 -m venv .venv
source .venv/bin/activate
pip install matplotlib numpy

# Après avoir joué une partie en mode texte
python3 log/visualisation.py
```

### Exécuter les tests
```
# Depuis le répertoire build
make astrojump_test
cd ../bin
./astrojump_test
```

## Compilation et exécution (Windows)

### Prérequis
1. Installez [Git pour Windows](https://git-scm.com/download/win)
2. Installez [CMake](https://cmake.org/download/) (ajoutez-le au PATH pendant l'installation)
3. Installez un compilateur C++ :
   - Par exemple [MinGW-w64](https://mingw-w64.org/downloads/)
4. Installez les dépendances SDL2 :
   - Téléchargez les bibliothèques de développement Windows pour [SDL2](https://github.com/libsdl-org/SDL/releases), [SDL2_ttf](https://github.com/libsdl-org/SDL_ttf/releases), [SDL2_image](https://github.com/libsdl-org/SDL_image/releases), et [SDL2_mixer](https://github.com/libsdl-org/SDL_mixer/releases)
   - Extrayez tous les fichiers dans un dossier accessible (par exemple, C:\SDL2)

### Compilation avec MinGW
1. Clonez le dépôt :
   ```
   git clone https://forge.univ-lyon1.fr/p2301760/projet-s.git
   cd projet-s
   ```
2. Créez un répertoire build et générez les makefiles MinGW :
   ```
   mkdir build
   cd build
   cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:\SDL2
   ```
3. Compilez le projet :
   ```
   mingw32-make astrojump
   ```
4. Exécutez le jeu :
   ```
   cd ..\bin
   astrojump.exe
   ```

### Mode texte et tests sur Windows
Suivez les mêmes instructions que ci-dessus, mais remplacez `astrojump` par `astrojump_txt` ou `astrojump_test` lors de la compilation.

Pour la visualisation en mode texte, installez les dépendances Python :
```
pip install matplotlib numpy
python log\visualisation.py
```

## Comment jouer
- **Mouvement** : Maintenir clic souris
- **JetPack** : Barre d'espace
- **Redémarrer** : R
- **Niveaux Suivant** : N
- **Niveaux Précedent** : P
- **Quitter** : Échap

## Documentation
[Consultez ici la documentation Doxygen en ligne](http://p2301760.pages.univ-lyon1.fr/projet-s/)

Vous pouvez également générer la documentation localement :
```
# Depuis la racine du projet
doxygen doc/doxyfile
firefox doc/html/index.html
```

## Structure du projet
- `src/` - Fichiers source
- `include/` - Fichiers d'en-tête
- `assets/` - Ressources du jeu (sprites, sons, polices)
- `bin/` - Exécutables compilés
- `log/` - Sorties du mode texte et outils de visualisation
- `doc/` - Fichiers de documentation

## Dépannage
- **Bibliothèques SDL introuvables** : Assurez-vous que les bibliothèques SDL2 sont correctement installées et que CMake peut les trouver en utilisant CMAKE_PREFIX_PATH
- **Le jeu plante au démarrage** : Vérifiez que tous les fichiers de ressources sont à l'emplacement correct
- **La visualisation en mode texte ne fonctionne pas** : Vérifiez que Python et tous les packages requis sont correctement installés