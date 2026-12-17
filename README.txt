ANALYSEUR DE DONNÉES ET D'INCERTITUDES (C)
=============================================================================

Un outil interactif pour le traitement de données expérimentales et le calcul d'incertitudes.
Développé en langage C natif avec la bibliothèque mathématique standard.

BUT DU PROGRAMME 
-----------------------------------------------------------------------------
Le but de ce programme est de faciliter le traitement des données lors de travaux pratiques de physique.
Il permet d'évaluer rapidement des séries de mesures, de vérifier des modèles théoriques et de propager des incertitudes sans utiliser de tableur complexe.

PRINCIPES D'UTILISATION 
-----------------------------------------------------------------------------
- Données : Les valeurs expérimentales doivent être saisies "en dur" dans le code.
- Interface : Un menu textuel interactif dans le terminal.
- Fonctionnement : L'utilisateur choisit l'opération mathématique à appliquer.

DÉROULEMENT D'UNE ANALYSE :
1. Préparation des données :
   - Ouvrez le fichier main.c.
   - Remplissez les tableaux x[], y[], ux[] et uy[] (respectivement incertitudes sur x et sur y).
   - Définissez la variable "n" correspondant au nombre de mesures.
2. Compilation :
   - Compilez le programme pour intégrer vos nouvelles données.
3. Exécution et Traitement :
   - Lancez le programme.
   - Naviguez dans le menu avec les touches (0 à 8) pour calculer des moyennes, faire des régressions ou détecter des points aberrants...

FONCTIONNALITÉS 
----------------------------------------------------------------------------
- Statistiques : 
  - Analyse d'une série (Moyenne, Écart-type expérimental).
  - Moyenne Pondérée (Fusion de plusieurs résultats selon leurs incertitudes).
  - Détection de points aberrants via le Critère de Chauvenet.
- Comparaison : 
  - Test de compatibilité (Z-score) entre expérience et théorie.
  - Calcul d'écart relatif (%).
- Modélisation (Moindres Carrés Totaux) : 
  -nRégression Linéaire Affine (y = ax + b) avec gestion des erreurs en X et Y et évaluation de la qualité du fit grâce au calcul du Chi2.
  - Régression Linéaire Proportionnelle (y = ax).
- Outils : 
  - Propagateur d'incertitudes pour des formules simples (Somme, Produit, Puissance).
  - Option pour quitter

PRÉREQUIS
---------------------------------------------------------------------------
Le programme nécessite un compilateur C et les bibliothèques standard :
- stdio.h (Entrées/Sorties)
- stdlib.h (Allocation dynamique de mémoire)
- math.h (Fonctions mathématiques : sqrt, pow, fabs, erfc)

INSTALLATION ET COMPILATION 
---------------------------------------------------------------------------
>>> LINUX / MACOS (Recommandé avec le Makefile) :

1. Ouvrez un terminal dans le dossier du projet.
2. Compiler le programme via le Makefile : make
   Alternative sans Makefile : gcc main.c fonction.c -o TP_Physique -lm
3. Lancer le programme : ./TP_Physique 

>>> WINDOWS :

1. Méthode recommandée : Utiliser un IDE comme Code::Blocks ou Visual Studio.
2. Créer un nouveau projet Console en C.
3. Ajouter main.c, fonction.c et fonction.h au projet.
4. Compiler et exécuter (Bouton Build & Run).

STRUCTURE DU PROJET
--------------------------------------------------------------------------------
main.c       : Point d'entrée, contient les données brutes et la boucle du menu.
fonction.h   : Signatures des fonctions et structures de données (ex: FitResult).
fonction.c   : Implémentation des outils mathématiques et statistiques.
Makefile     : Script d'automatisation de la compilation.

CRÉDITS
---------------------------------------------------------------------------------
Développé par : LE ROUX Robin PMP2
Cadre : Travaux Pratiques de Physique
Ressources : 
Ce projet a été réalisé pour automatiser et fiabiliser les calculs d'incertitudes.
Sources : Wikipedia, Cours de MAT Phelma, cahier-de-prepa.fr, MAT403 UGA

=============================================================================