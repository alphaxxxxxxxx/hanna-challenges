# Hanna's Challenge — v0.1 (Quest / Beat Saber 1.40.8)

Ce ZIP contient le **squelette source** du mod. Il ne contient pas de binaire `.qmod` prêt à installer :
la compilation Quest nécessite le template et les dépendances correspondant exactement à ton environnement
de modding 1.40.8.

## Contenu
- `src/main.cpp` : point d'entrée natif minimal (placeholder).
- `CMakeLists.txt` : configuration CMake de départ.
- `include/hanna/` : emplacement des futurs modules.
- `config/` : paramètres de Hanna.
- `scripts/` : emplacement des scripts de build/packaging.
- `docs/ROADMAP.md` : étapes prévues.

## Important
Ce projet est volontairement un **squelette**, pas encore un mod chargeable. Ne l'installe pas sur le casque.
Le point d'entrée et les dépendances devront être raccordés au template Quest correspondant à Beat Saber 1.40.8
avant de pouvoir produire un `.so` ou un `.qmod`.

## Pré-requis à préparer
1. Windows 10/11.
2. Git.
3. CMake.
4. Android SDK + NDK compatibles avec le template Quest choisi.
5. Le template officiel Quest modding / QPM et ses dépendances pour la version 1.40.8.

On fera cette configuration ensemble avant la première compilation.
