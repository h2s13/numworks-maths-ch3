# Maths Ch3 - Application NumWorks (.nwa)

Application externe en C (SDK EADK, modele N0120) dediee au **Chapitre 3 : Statistiques a deux variables**, avec un menu principal extensible pour ajouter d'autres chapitres.

## Contenu de l'application
1. **Fiches de cours (5 pages)** :
   - Intro & tableau du cours (Vitesse / Consommation, 9 points, `M1(10 ; 16.5)`).
   - **I - Nuage de points et point moyen** `G(x_bar ; y_bar)`.
   - **II-1 - Ajustement de y en x** avec les 3 schemas graphiques (affine, 2nd degre, inverse).
   - **II-2 - Methode des moindres carres** (`S = M1P1^2 + ... + MnPn^2`), schema des residus et theoreme.
   - **III - Qualite (`r`, `r^2`), Interpolation & Extrapolation**.
2. **Calculateur & Tableau interactif** :
   - 2 presets integres (`SHIFT` pour basculer) : *Cours Vitesse/Conso* et *Demo Serie Affine*.
   - Ajout (`+`), edition (`OK`) et suppression (`BACKSPACE`) de points `(xi ; yi)` au clavier.
   - Calcul en temps reel de `n`, `x_bar`, `y_bar`, `a`, `b`, `r`, `r^2` et `S`.
3. **Grapheur 320x240** :
   - Nuage de points `Mi`, point moyen `G` en orange, droite `y = ax + b` en rouge.
   - Touche `OK` pour afficher/masquer les segments verticaux des residus `MiPi`.
4. **Module Interpolation / Extrapolation** :
   - Trouver `y` depuis `x` ou `x` depuis `y` avec badge automatique `INTERPOLATION` / `EXTRAPOLATION`.

## Compiler le fichier `.nwa` en 2 minutes (sans rien installer sur Windows)
1. Creez un depot sur GitHub (public ou prive).
2. Uploadez tous les fichiers de ce dossier (y compris le dossier `.github`).
3. Allez dans l'onglet **Actions** de votre depot GitHub et attendez ~30 secondes que le workflow passe au vert.
4. Cliquez sur l'execution verte puis telechargez l'artefact **`maths_ch3_numworks_nwa`** contenant **`maths_ch3.nwa`**.
5. Branchez votre NumWorks en USB et transferez `maths_ch3.nwa` sur **https://my.numworks.com/apps**.
