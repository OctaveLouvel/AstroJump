# Project S - AstroJump

## À propos
AstroJump est un jeu de plateforme captivant où vous incarnez un astronaute explorant différents environnements spatiaux. Le gameplay repose sur des mécanismes de gravité, des obstacles à éviter et des objets à collecter. Les visuels et la musique, entièrement originaux, accompagnent le joueur tout au long de l'aventure.

## Contributeurs et licence
- Léa Bourgeois @p2301760
- Octave Louvel @p2303652

## Structure du projet
- `bin/` : Contient les exécutables générés 
- `build/` : Contient les fichiers de construction générés par CMake ainsi que les fichiers obj
- `data/` : Contient les fichiers de données, comme la police d'écriture utilisée, les visuels du jeu, fichiers de niveaux du jeu   et les fichiers audio
- `doc/` : Contient la documentation générée par Doxygen
- `src/` : Contient les fichiers source du projet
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
cmake .. # -DCMAKE_BUILD_TYPE:STRING=Debug (pour les informations de debug)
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

## Dépannage
- **Bibliothèques SDL introuvables** : Assurez-vous que les bibliothèques SDL2 sont correctement installées et que CMake peut les trouver en utilisant CMAKE_PREFIX_PATH
- **Le jeu plante au démarrage** : Vérifiez que tous les fichiers de ressources sont à l'emplacement correct
- **La visualisation en mode texte ne fonctionne pas** : Vérifiez que Python et tous les packages requis sont correctement installés

## Créer un ZIP portable (Linux + Windows)

Le projet est configuré pour installer uniquement l'exécutable `astrojump` (version SDL), les ressources (`data/`) et les dépendances SDL runtime, puis générer une archive ZIP via CPack.

### Linux natif
1. Configurez dans un dossier de build Linux.
2. Construisez les cibles.
3. Générez le package avec la cible `package`.
4. Récupérez le ZIP dans le dossier de build.

### Windows depuis Linux (cross-compilation)
1. Installez MinGW-w64 et les bibliothèques SDL2 Windows (SDL2, SDL2_ttf, SDL2_image, SDL2_mixer).
2. Configurez un build Windows séparé avec `-DCMAKE_SYSTEM_NAME=Windows` et une toolchain MinGW.
3. Pointez `CMAKE_PREFIX_PATH` vers vos dépendances SDL Windows.
4. Construisez puis lancez la cible `package` pour obtenir un ZIP Windows.

### Remarques importantes
- Faites un ZIP Linux sur Linux, et un ZIP Windows avec la toolchain Windows (MinGW).
- Pour Linux, la portabilité dépend de la version de glibc de la machine cible. Idéalement, build sur une distribution assez ancienne pour maximiser la compatibilité.