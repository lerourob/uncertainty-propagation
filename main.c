#include "fonction.h"

/*
Lire le README afin de comprendre le fonctionnement
Créé par LE ROUX Robin PMP2
*/

//==== MAIN ====
int main(void)
{

    //Valeur de x et y A COMPLETER
    double x[]  = {0.498766261661592, 0.439268018082039, 0.360713145049641, 0.438316540936862};
    double y[]  = {-0.619788758288394, -0.707743928643524, -0.866461091629782, -0.744727494896694};

    //Valeur incertitude ux et uy A COMPLETER
    double ux[] = {0.0138, 0.0158, 0.0189, 0.0158};
    double uy[] = {0.0181, 0.0221, 0.0319, 0.0241};

    // Nombre de mesures
    int n = 4; //A COMPLETER
 


    //Moteur pour que tout marche 
    int choix;
    char remplace;
    char response;
    char response_2;
    int response_10;
    FitResult res_fit;
Choix :
    write_menu();
    while (1){
        printf("\nVotre choix : ");
        if (scanf("%d%c", &choix, &remplace) != 2 || remplace != '\n'){
            printf("Erreur de saisi\n");
            empty_buffer();
            continue;
        }

        if (choix < 0 || choix > 8){
            printf("Erreur de saisi\n");
            continue;
        }

        break;
    }
    puts("");
    
    switch (choix) {

        case 0 :
            return 0;

        case 1 : 
            printf("==== MOYENNE/ECART-TYPE ====\n\n");
            moyenne_ecart(x, y, n);
            break;

        case 2 :
            printf("==== MOYENNE PONDEREE ====\n\n");
            moyenne_pondere(x, y, ux, uy, n);
            break;

        case 3 :
            printf("==== CRITERE DE CHAUVENET ==== \n\n");
            printf("Quelle tableau de valeurs voulez vous essayez (x/y) : ");
            while (1){
                if (scanf("%c", &response_2) != 1){
                    printf("Erreur de saisi\n");
                    empty_buffer();
                    continue;
                }
                break;
            }
            puts("");
            if (response_2 == 'x')
                crit_chauvenet(x, n);
            else if (response_2 == 'y')
                crit_chauvenet(y, n);
            
            break;

        case 4 :
            printf("==== TEST DE COMPATIBILITE ==== \n\n");
            test_compat();
            break;

        case 5 :
            printf("==== ECART RELATIF ==== \n\n");
            ecart_relatif();
            break;

        case 6 :
            printf("==== REG. LINEAIRE/CALCUL DU Chi2 ====\n\n");
            res_fit = TotalMoindreSquares(x, y, ux, uy, n);
            printf("Pente : a = %lf ± %lf\n", res_fit.a, res_fit.ua);
            printf("Ordonné a l'origine : b = %lf ± %lf\n", res_fit.b, res_fit.ub);
            printf("Nombre d'iteration pour converger : %d\n",res_fit.iterations);
            printf("Equation de la droite : y = (%lf ± %lf)*x + (%lf ± %lf)\n",res_fit.a, res_fit.ua,res_fit.b, res_fit.ub);
            printf("Chi2 : %lf\n", res_fit.chi2_red);

            printf("\nVerdict : ");
            if (res_fit.chi2_red < 0.1) 
                printf("SUSPECT (Trop beau pour etre vrai : Incertitudes surestimees ?)\n");
            else if (res_fit.chi2_red >= 0.1 && res_fit.chi2_red <= 2.0) 
                printf("EXCELLENT (Le modele colle aux donnees dans les barres d'erreur)\n");
            else if (res_fit.chi2_red > 2.0 && res_fit.chi2_red < 10.0) 
                printf("MOYEN (Quelques points sont hors des clous)\n");
            else 
                printf("ECHEC (Le modele lineaire ne marche pas ou incertitudes sous-estimees)\n");
            
            break;

        case 7 :
            printf("==== Reg. Linéaire (b = 0) ====\n");
            TotalMoindreSquares_b(x, y, ux, uy, n);
            break;

        /*
        //A finir un jour mais moins important
        case 8 :
            printf("==== Reg. Exponentielle ====\n");
            reg_exponentielle(x, y, n); //dur avec incertitudes
            break;

        case 9 :
            printf("==== Reg. Puissance ====\n");
            //Memem chose, dur avec incertitudes
            break;
        */

        case 8 :
            printf("==== PROPAGATEUR D'INCERTITUDES ====\n\n");
            printf("1. Somme/Difference\n2. Produit/Quotient\n3. Puissance\n\n");
            while (1){
                printf("Votre choix : ");
                if (scanf("%d%c", &response_10, &remplace) != 2 || remplace != '\n'){
                    printf("Erreur de saisi\n");
                    empty_buffer();
                    continue;
                }

                if (response_10 > 3 || response_10 < 1){
                    printf("Erreur de saisi\n");
                    continue;
                }

                break;
            }
            double incert;
            double val_z;

            if (response_10 == 1){
                printf("\n------ SOMME/DIFFERENCE ------\n\n");
                incert = incert_somme();
                printf("\nUtot = %lf\n", incert);
            }
            else if (response_10 == 2){
                printf("\n------ PRODUIT/QUOTIENT ------\n\n");
                incert = incert_produit();
                printf("Valeur de Z : ");
                scanf("%lf", &val_z);
                printf("\nUz/Z = %lf : %lf%%, Uz = Z * Utot = %lf\n", incert,incert*100, incert*val_z);
            }
            else {
                printf("\n------ PUIISSANCE ------\n\n");
                incert = incert_puissance();
                printf("Valeur de Z : ");
                scanf("%lf", &val_z);
                printf("\nUz/Z = %lf : %lf%%, Uz = Z * Utot = %lf\n", incert,incert*100, incert*val_z);
            }
            break;
    }

    suite(&response);
    if (response == 'o')
        goto Choix;

    return 0;
}

