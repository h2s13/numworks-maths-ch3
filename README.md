# NumWorks Maths Ch3 — Statistiques à deux variables (`.nwa`)

Application native en C (SDK EADK, cible NumWorks N0120) dédiée à l'étude et à la révision des **statistiques à deux variables**. Elle combine des fiches synthétiques, un calculateur temps réel, un grapheur 320×240 avec visualisation des résidus et un module d'interpolation/extrapolation.

## Fonctionnalités
- **Fiches de cours (5 pages)** : nuage de points, point moyen G(x_bar ; y_bar), modèles d'ajustement (affine, quadratique, inverse), méthode des moindres carrés et qualité d'ajustement (r, r^2).
- **Calculateur & tableau interactif** : édition, ajout (`+`) et suppression (`BACKSPACE`) de couples (xi ; yi), calcul instantané de x_bar, y_bar, a, b, r, r^2 et S, plus deux jeux de données d'exemple (`SHIFT`).
- **Grapheur 320×240** : tracé du nuage de points, du point moyen G, de la droite de régression y = ax + b et affichage à la demande des résidus MiPi (`OK`).
- **Interpolation / Extrapolation** : estimation de y depuis x ou de x depuis y avec détection automatique de l'intervalle.

## Installation & Compilation
- **Via GitHub Actions** : ouvrez l'onglet **Actions**, sélectionnez le dernier build vert et téléchargez l'artefact `maths_ch3_numworks_nwa` (`target/maths_ch3.nwa`), puis transférez-le via [my.numworks.com/apps](https://my.numworks.com/apps).
- **En local** (avec `arm-none-eabi-gcc` et Node.js) :
```bash
make
make run
```

## Architecture
- `src/main.c` : machine à états, écrans et navigation clavier
- `src/stats.c` / `src/stats.h` : calculs statistiques et moindres carrés
- `src/lessons.c` / `src/lessons.h` : fiches de cours et schémas vectoriels
- `src/ui.c` / `src/ui.h` : primitives graphiques RGB565 et formatage flottant compatible `nano.specs`

## Licence
Distribué sous licence [MIT](LICENSE).