#include "fonction.h"


//==== UTILITAIRES =====

//On vide le tampon pour eviter les bugs
void empty_buffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//Moyenne
double Mean(double *tab, int n){
    double sum = 0;
    for (int i = 0; i < n; i ++)
        sum += tab[i];

    return sum/n;
}

//Ecart-type
double Std(double *tab, int n, double mean){
    double sum = 0;
    for (int i = 0; i < n; i ++){
        sum += (tab[i] - mean) *  (tab[i] - mean);
    }

    return sqrt(sum/(n - 1));
}

//==== 1 ====
void moyenne_ecart(double *x, double *y, int n){
   
    printf("Moyenne sur x : %lf\n", Mean(x, n));
    printf("Moyenne sur y : %lf\n", Mean(y, n));

    printf("Ecart type sur x : %lf\n", Std(x, n, Mean(x, n)));
    printf("Ecart type sur y : %lf\n", Std(y, n, Mean(y, n)));
}

//==== 2 ====
void moyenne_pondere(double *x,double *y,double *ux,double *uy, int n){
    double som_w_x = 0; // Somme des (poids * valeur) sur x
    double som_w_xx = 0;     // Somme des poids sur x
    double som_w_y = 0; // Somme des (poids * valeur) sur x
    double som_w_yy = 0;     // Somme des poids sur x
    
    for(int i = 0; i < n; i++) {
        double w_x = 1.0 / (ux[i] * ux[i]); // Le poids est l'inverse de la variance
        som_w_x += w_x * x[i];
        som_w_xx += w_x;

        double w_y = 1.0 / (uy[i] * uy[i]); // Le poids est l'inverse de la variance
        som_w_y += w_y * y[i];
        som_w_yy += w_y;
    }

    double moyenne_x = som_w_x / som_w_xx;
    double incertitude_x = 1.0 / pow(som_w_xx, 0.5);

    double moyenne_y = som_w_y / som_w_yy;
    double incertitude_y = 1.0 / pow(som_w_yy, 0.5);
    
    printf("Moyenne Pondérée sur x : %lf +/- %lf\n", moyenne_x, incertitude_x);
    printf("Moyenne Pondérée sur y : %lf +/- %lf\n", moyenne_y, incertitude_y);
}

//==== 3 =====
void crit_chauvenet(double *x,int n){
    double x_sus;
    printf("Quelle est la valeur que vous voulez essayer : ");
    while (1){
        if (scanf("%lf", &x_sus) != 1){
            printf("Erreur de saisi\n");
            empty_buffer();
            continue;
        }
        break;
    }
    double moyenne_x = Mean(x, n);
    double score_z = fabs(x_sus - moyenne_x)/Std(x, n, moyenne_x);
    double proba_x = erfc(score_z / pow(2, 0.5));
    proba_x *= n;
    if (proba_x < 0.5)
        printf("Le point %lf est aberrant, on peut le rejeter\n", x_sus);
    else 
        printf("Le point est douteux mais possible, on le conserve\n");
}

//==== 4 =====
void test_compat(void){
    double z_score, val_exp, inc_exp, val_the, inc_the;
    while (1){
        printf("Valeur theorique : ");
        if (scanf("%lf", &val_the) != 1){
            printf("Erreur\n");
            empty_buffer();
            continue;
        }
        break;

    }
    while (1){
         printf("Incertitude theorique : ");
        if (scanf("%lf", &inc_the) != 1){
            printf("Erreur\n");
            empty_buffer();
            continue;
        }
        break;
    }
    while (1){
        printf("Valeur experimentale : ");
        if (scanf("%lf", &val_exp) != 1){
            printf("Erreur\n");
            empty_buffer();
            continue;
        }
        break;

    }
    while (1){
        printf("Incertitude experimentale (!= 0) : ");
        if (scanf("%lf", &inc_exp) != 1){
            printf("Erreur\n");
            empty_buffer();
            continue;
        }
        break;

    }
   
   

    z_score = fabs(val_exp - val_the)/sqrt(inc_exp*inc_exp + inc_the*inc_the);
    printf("Z = %lf\n", z_score);
    if (z_score <= 2)
        printf("COMPATIBLE : Les barres d'erreur se chevauchent ou sont très proches.\nLa différence observée est juste due au hasard statistique. Manip validée.\n");
    else if (z_score > 2 && z_score <= 3)
        printf("DOUTEUX  : C'est statistiquement improbable (moins de 5%% de chance), mais pas impossible. Il faut vérifier les calculs.\n");
    else 
        printf("INCOMPATIBLE : Il y a moins de 0.3%% de chance que ce soit du hasard.\nCe n'est plus une erreur statistique, c'est une Erreur Systématique.\n");
}

//==== 5 =====
void ecart_relatif(){
    double val_exp, val_theo, ecart_relatif;
    while (1){
        printf("Valeur experimentale : ");
        if (scanf("%lf", &val_exp) != 1){
            printf("Erreur\n");
            empty_buffer();
            continue;
        }
        break;
    }
    while (1){
        printf("Valeur theorique : ");
        if (scanf("%lf", &val_theo) != 1){
            printf("Erreur\n");
            empty_buffer();
            continue;
        }
        break;
    }
    

    if (val_theo == 0){
        ecart_relatif = fabs(val_exp - val_theo);
        printf("Division par 0 impossible\nSeulement l'ecart absolue se calcule, ecart basolue = %lf donc %lf%%\n", ecart_relatif, ecart_relatif*100);
    }
    else {
        ecart_relatif = fabs(val_exp - val_theo)/val_theo;
        printf("L'ecart relatif est de %lf donc %lf%%\n", ecart_relatif, ecart_relatif * 100);
    } 
}

//==== 6 =====
// Régression Itérative : Gère les erreurs en X et Y
FitResult TotalMoindreSquares(double *x, double *y, double *ux, double *uy, int n) {
    FitResult res;
   
    double a_actuel = 0;  //pente nulle
    double a_precedent = -9999.99; //N'importe quelle valeur a l'entrée de la boucle
    
    int iter = 0;
     
    while (fabs(a_actuel - a_precedent) > 1e-12 && iter < 1000) { // Sécurité pour éviter une boucle infinie
        
        a_precedent = a_actuel;
        
        double S = 0, Sx = 0, Sy = 0, Sxx = 0, Sxy = 0;
        
        for (int i = 0; i < n; i++) {
            // u_tot^2 = u_y^2 + (pente * u_x)^2
            double u_tot_sq = (uy[i] * uy[i]) + (a_actuel * a_actuel * ux[i] * ux[i]);
            
            double w = 1.0 / u_tot_sq; // Le poids w est l'inverse de la variance totale
            S   += w;
            Sx  += w * x[i];
            Sy  += w * y[i];
            Sxx += w * x[i] * x[i];
            Sxy += w * x[i] * y[i];
        }
        double delta = S * Sxx - (Sx * Sx);
        
        if (delta == 0.0) { // Si les points sont tous au même x
            res.a = 0; res.b = 0; res.ua = 0; res.ub = 0; res.chi2_red = -1;
            return res;
        }

        a_actuel = (S * Sxy - Sx * Sy) / delta;
        res.b    = (Sxx * Sy - Sx * Sxy) / delta;
        
        res.ua = sqrt(S / delta);
        res.ub = sqrt(Sxx / delta);
        
        iter++;
    }    
    res.a = a_actuel;
    res.iterations = iter;

    //Calcul du Chi2 
    double chi2 = 0;
    for (int i = 0; i < n; i++) {
        double y_model = res.a * x[i] + res.b;
        double u_combinee = sqrt((uy[i]*uy[i]) + (res.a*res.a * ux[i]*ux[i]));
        
        double ecart = (y[i] - y_model) / u_combinee;
        chi2 += ecart * ecart;
    }
    
    if (n > 2)
        res.chi2_red = chi2 / (n - 2);
    else
        res.chi2_red = 0; //pas assez de points

    return res;
}

//==== 7 =====
//Reg. Linéaire Proportionnelle (y = ax) : b = 0
void TotalMoindreSquares_b(double *x,double *y,double *ux,double *uy,int n){
    double s_xy = 0, s_xx = 0;
    for(int i = 0; i < n; i ++){
        s_xy += x[i] * y[i];
        s_xx += x[i] * x[i];
    }
    double a_estime = s_xy / s_xx; //Première estimation

    double sum_w_xy = 0; //Somme des (poids * x * y)
    double sum_w_xx = 0; //somme des (poids * x * x)
    double chi2 = 0;

    for (int i = 0; i < n; i ++) {
        double var_eff = (uy[i] * uy[i]) + (a_estime * a_estime * ux[i] * ux[i]);
        double w = 1.0 / var_eff;

        sum_w_xy += w * x[i] * y[i];
        sum_w_xx += w * x[i] * x[i];
    }
    double a_final = sum_w_xy / sum_w_xx;
    double ua = 1.0 / sqrt(sum_w_xx);

    //Calcul du Chi2 pour vérifier la qualité (pas obligatoire souvent tres grand)
    for(int i = 0; i < n; i ++){
        double model = a_final * x[i];
        double var_eff = (uy[i] * uy[i]) + (a_final * a_final * ux[i] * ux[i]);
        chi2 += ((y[i] - model) * (y[i] - model)) / var_eff;
    }
    printf("Equation : y = (%lf) * x\n", a_final);
    printf("Pente a : %lf +/- %lf\n", a_final, ua);
    printf("Incertitude %% : %lf %%\n", (ua/a_final)*100.0);
    printf("Qualite (Chi2): %lf (doit etre proche de %d)\n", chi2, n-1);
    if (chi2 > 2 * (n-1)) 
        printf("Le Chi2 est eleve. Probleme quelque part\n");
}

//===== 8 =====
//Incertitudes sur somme
double incert_somme(){
    printf("Calcul de Utot\n");
    int n = 0;
    int n_max = 10;
    double *tab = malloc(n_max * sizeof(double));
    if (tab == NULL){
        perror("Erreur d'allocation");
        return -1;
    }
    char continuer = 'o';

    while (continuer == 'o'){
        if (n >= n_max){
            n_max = 2*n_max;
            double *copie = realloc(tab, n_max*sizeof(double));
            if (copie == NULL){
                free(tab);
                perror("Erreur d'allocation");
                return -1;
            }
            tab = copie;
            free(copie);
        }
        while (1){
            printf("Incertitude %d: ", n+1);
            if (scanf("%lf", &tab[n]) != 1){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }
            break;
        }
        while (1){
            printf("Continuer (o/n) : ");
            if (scanf(" %c", &continuer) != 1){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }
            if (continuer != 'n' && continuer != 'o'){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }
            break;
        }
        n ++;
    }
    double incert = 0;;
    for (int i = 0; i < n; i ++){
        incert += tab[i] * tab[i];
    }
    free(tab);

    return sqrt(incert);
}
    
//Incertitudes sur produit
double incert_produit(){
    printf("\nCalcul de uz/Z\n");
    char response = 'o';
    double valeur;
    double incert_valeur;
    double incert = 0;
    int i = 1;
    do {
        printf("\nMesure n°%d :\n", i);

        while (1){
            printf("Valeur %d : ", i);
            if (scanf("%lf", &valeur) != 1){ printf("Erreur de saisi\n"); empty_buffer(); continue;}
            if (valeur == 0){ printf("Division par 0 impossible\n"); continue; }
            break;
        }
        
        while (1){
            printf("Incertitude %d associée : ", i);
            if (scanf("%lf", &incert_valeur) != 1){printf("Erreur de saisi\n");empty_buffer(); continue;}
            break;
        }
        incert += (incert_valeur/valeur) * (incert_valeur/valeur);

        while (1){
            printf("\nContinuer (o/n) : ");
            if (scanf(" %c", &response) != 1){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }
            if (response != 'n' && response != 'o'){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }

            break;
        }
        ++ i;
    } while (response == 'o');
    incert = sqrt(incert);
    return incert;
}
    
//Incertitudes sur puissance
double incert_puissance(){
    printf("\nCalcul de uz/Z\n");
    char continuer = 'o';
    int i = 1;
    double valeur, incert_valeur, puissance;
    double incert = 0;

    while (continuer == 'o'){

        printf("\nMesure n°%d :\n", i);

        while (1){
            printf("Valeur %d : ", i);
            if (scanf("%lf", &valeur) != 1){ printf("Erreur de saisi\n"); empty_buffer(); continue;}
            if (valeur == 0){ printf("Division par 0 impossible\n"); continue; }
            break;
        }
        
        while (1){
            printf("Incertitude %d associée : ", i);
            if (scanf("%lf", &incert_valeur) != 1){printf("Erreur de saisi\n");empty_buffer(); continue;}
            break;
        }

        while (1){
            printf("Puissance : ");
            if (scanf("%lf", &puissance) != 1){ printf("Erreur de saisi\n"); empty_buffer(); continue;}
            break;
        }

        incert += (puissance * incert_valeur/valeur) * (puissance * incert_valeur/valeur);

        while (1){
            printf("Continuer (o/n) : ");
            if (scanf(" %c", &continuer) != 1){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }
            if (continuer != 'n' && continuer != 'o'){
                printf("Erreur de saisi\n");
                empty_buffer();
                continue;
            }

            break;
        }
        i ++;
    }
    incert = sqrt(incert);
    return incert;
}

//==== AFFICHAGE =====
//Menu
void write_menu(void){
    fprintf(stdout, "\n========= MENU =========\n\n");
    fprintf(stdout, "---- STATISTIQUES ----\n1. Analyse d'une série (Moyenne, Ecart-type)\n2. Moyenne Pondérée (Fusionner plusieurs résultats avec incertitudes)\n3. Detection de points aberrants (Critère de Chauvenet)\n");
    fprintf(stdout, "\n---- COMPARAISON ----\n4. Test de compatibilité (Z-score : Exp vs Théorie)\n5. Calcul d'écart relatif (%%)\n");
    fprintf(stdout, "\n---- MODELISATION ----\n6. Reg. Linéaire Affine (y = ax + b) avec calcul du Chi2\n7. Reg. Linéaire Proportionnelle (y = ax) : b = 0\n");
    fprintf(stdout, "\n---- OUTILS ----\n8. Propagateur d'incertitudes (Somme, Produit, Puissance)\n0. Quitter\n");
}

//Demande pour reessayer
void suite(char *response){
    printf("\nVoulez vous faire une autre action (o/n) : ");
    while (1){
        if (scanf(" %c", response) != 1){
            empty_buffer();
            printf("Erreur de saisi\n");
            continue;
        }
        break;
    }
}