# Project S

## Contributeur et license
- Léa Bourgeois @p2301760
- Octave Louvel @p2303652

## Compiler
Cloner le repo sur votre marchine locale dans vos document
```
git clone https://forge.univ-lyon1.fr/p2301760/projet-s.git
```

Compiler avec cmake et ninja ou make
```
cd projet-s
mkdir build
cd build
cmake ../CMakeLists.txt
```
Pour faire tourner la version SDL **(Recommendé)**
```
# Toujours dans le dossier build
make debug_sdl # ou ninja debug_sdl
cd ../bin
./debug_sdl
```

Pour faire tourner la version texte
```
# Toujours dans le dossier build
make debug_txt # ou ninja debug_txt
cd ../log
```

Vous pouvez aussi utiliser python3 et matplotlib et numpy pour revoir votre partie en mode texte
```
# Créer votre machine virtuelle
python3 -m venv .venv
source .venv/bin/activate
pip install matplotlib
```
```
# Apres avoir fait une partie avec le mode texte et depuis le fihier racine
python3 log/visualisation.py
```

## Documentation
[Lien vers le site de la documentation Doxygen](http://p2301760.pages.univ-lyon1.fr/projet-s/)

Vous pouvez aussi compiler la documentation manuellement
```
# Depuis le dossier racine
doxygen doc/doxyfile
firefox doc/html/index.html
```

## Les Fichiers