#ifndef FONCTION_H
#define FONCTION_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <time.h> //nbr pseudo aleatoire (Pas utilisé dans cette version)
/* approfondir l'aspect aleatoire pour simulation Monte Carlo etc, faire des VRAIS nbr aleatoires*/

//==== STRUCTURES ====
typedef struct {
    double a;        // Pente
    double b;        // Ordonnée à l'origine
    double ua;       // Incertitude sur la pente
    double ub;       // Incertitude sur l'ordonnée
    double chi2_red; // Chi2
    int iterations;  // Nombre d'itérations pour converger
} FitResult;

//==== UTILITAIRES =====

//On vide le tampon pour eviter les bugs
void empty_buffer(void);

//Moyenne
double Mean(double *tab, int n);

//Ecart-type
double Std(double *tab, int n, double mean);
  
//==== 1 ====
void moyenne_ecart(double *x, double *y, int n);

//==== 2 ====
void moyenne_pondere(double *x,double *y,double *ux,double *uy, int n);

//==== 3 =====
void crit_chauvenet(double *x,int n);

//==== 4 =====
void test_compat(void);

//==== 5 =====
void ecart_relatif(void);
    
//==== 6 =====
// Régression Itérative : Gère les erreurs en X et Y
FitResult TotalMoindreSquares(double *x, double *y, double *ux, double *uy, int n);

//==== 7 =====
//Reg. Linéaire Proportionnelle (y = ax) : b = 0
void TotalMoindreSquares_b(double *x,double *y,double *ux,double *uy,int n);

//===== 8 =====
//Incertitudes sur somme
double incert_somme(void);
        
//Incertitudes sur produit
double incert_produit(void);
     
//Incertitudes sur puissance
double incert_puissance(void);

//Menu
void write_menu(void); 

//Demande pour reessayer
void suite(char *response);
    
#endif