// ========== BIBLIOTHEQUES ==========
#include <stdio.h>   // Pour printf() et             wprintf(L"À votre tour! Entrez le numéro de la case où vous voulez jouer : ");canf() - entrees/sorties
#include <time.h>    // Pour time() - obtenir le temps actuel pour l'aleatoire
#include <stdlib.h>  // Pour srand() et rand() - generation de nombres aleatoires
#include <stdbool.h> // Pour utiliser les booleens true/false
#include <wchar.h>   // Pour les caractères larges
#include <locale.h>  // Pour setlocale

// ========== VARIABLES GLOBALES ==========
// Grille de jeu representee par un tableau de 9 cases
// Initialement : chaque case contient son numero ('0' a '8')
// Pendant le jeu : contient 'X' (joueur humain) ou 'O' (ordinateur)
char grille_de_jeux [9] = {'0','1','2','3','4','5','6','7','8'};

// Indique quel joueur doit jouer
// 1 = joueur humain (X)
// 2 = ordinateur (O)
int joueur_actuel = 1;

// ========== PROTOTYPES DES FONCTIONS ==========
void afficher_grille();                 // Affiche la grille 3x3 formatee
int verifier_victoire();                // Retourne 1 si victoire, 0 sinon
void changer_joueur();                  // Bascule entre joueur 1 et 2
int trouver_coup_gagnant(char symbole); // Trouve un coup gagnant pour 'X' ou 'O'
int jouer_ordinateur();                 // Logique de l'IA pour choisir un coup

// ========== FONCTION PRINCIPALE ==========
int main()
{
    // Configuration de l'environnement pour les caractères UTF-8
    setlocale(LC_ALL, "fr_FR.UTF-8");
    
    int choix;              // Numero de case choisie par le joueur (0-8)
    int i;                  // Compteur de tours de jeu
    bool victoire = false;  // Drapeau indiquant si quelqu'un a gagne
    
    // ===== INITIALISATION =====
    // Initialise le generateur aleatoire avec l'heure actuelle
    // Permet d'avoir des resultats differents a chaque execution
    srand(time(NULL));
    
    // Genere aleatoirement qui commence : 1 (joueur) ou 2 (ordinateur)
    int premier_joueur = (rand() % 2) + 1;
    
    // Definit le joueur actuel pour le premier tour uniquement
    joueur_actuel = premier_joueur;
    
    // Affiche un message de debug pour verifier l'aleatoire
    printf("DEBUG: Premier joueur = %d (1=Vous, 2=Bot)\n", premier_joueur);
    
    // Choisit aleatoirement qui commence la partie
    // rand() % 2 donne 0 ou 1, on ajoute 1 pour avoir 1 ou 2
    joueur_actuel = (rand() % 2) + 1;
    
    // Affiche un message de debug pour verifier
    printf("DEBUG: Nombre aleatoire = %d\n", joueur_actuel);
    
    // ===== AFFICHAGE DES INSTRUCTIONS =====
    printf("Bienvenue au jeu de tic-tac-toe!\n");
    printf("Vous jouez avec X contre le bot qui joue avec O\n");
    printf("Les cases sont numerotees de 0 a 8\n");
    
    // Informe qui commence
    if(premier_joueur == 1)
        printf("Vous commencez!\n\n");
    else
        printf("L'ordinateur commence!\n\n");

    // Affiche la grille initiale avec les numeros
    afficher_grille();

    // ===== BOUCLE DE JEU =====
    // Maximum 9 tours (grille complete), s'arrete si victoire
    for(i = 0; i < 9 && !victoire; i++)
    {
        // ===== TOUR DU JOUEUR HUMAIN =====
        if(joueur_actuel == 1)
        {
            char buffer[100];  // Buffer pour lire l'entree complete
            
            // Demande au joueur de choisir une case
            printf("A votre tour! Entrez le numero de la case ou vous voulez jouer : ");
            
            // Lit toute la ligne d'entree
            if(fgets(buffer, sizeof(buffer), stdin) == NULL)
            {
                printf("Erreur de lecture.\n");
                i--;
                continue;
            }
            
            // Essaie de convertir l'entree en nombre
            // sscanf retourne le nombre de conversions reussies
            if(sscanf(buffer, "%d", &choix) != 1)
            {
                // Entree invalide (lettre ou caractere special)
                printf("Erreur : veuillez entrer un chiffre entre 0 et 8.\n");
                i--; // Annule l'incrementation du compteur
                continue; // Recommence le tour
            }

            // Verifie si le coup est valide :
            // - choix entre 0 et 8
            // - la case contient encore un chiffre (pas 'X' ou 'O')
            if(choix >= 0 && choix <= 8 && grille_de_jeux[choix] >= '0' && grille_de_jeux[choix] <= '8')
            {
                // Coup valide : place le X
                grille_de_jeux[choix] = 'X';
            }
            else
            {
                // Coup invalide : affiche un message d'erreur
                printf("Case invalide ou deja prise, essayez a nouveau.\n");
                i--; // Annule l'incrementation du compteur
                continue; // Recommence le tour sans changer de joueur
            }
        }
        // ===== TOUR DE L'ORDINATEUR =====
        else
        {
            // L'IA choisit intelligemment sa case
            choix = jouer_ordinateur();
            printf("L'ordinateur joue en position %d\n", choix);
            // Place le O sur la case choisie
            grille_de_jeux[choix] = 'O';
        }

        // Affiche la grille mise a jour apres le coup
        afficher_grille();
        
        // Verifie s'il y a un gagnant
        victoire = verifier_victoire();
        
        // Si pas de victoire, on change de joueur
        if(!victoire)
        {
            changer_joueur();
        }
    }

    // ===== AFFICHAGE DU RESULTAT =====
    if(victoire)
    {
        // Il y a un gagnant : c'est le joueur actuel (qui vient de jouer)
        if(joueur_actuel == 2)
            printf("Le bot a gagne, Defaite!\n");
        else
            printf("Felicitations, vous avez gagne contre le bot!\n");
    }
    else
    {
        // Aucun gagnant apres 9 tours : match nul
        printf("Match nul!\n");
    }

    return 0;
}

// ========== AFFICHAGE DE LA GRILLE ==========
// Affiche la grille de jeu formatee en 3x3 avec separateurs
void afficher_grille()
{
    printf("\n");
    // Premiere ligne : cases 0, 1, 2
    printf(" %c | %c | %c \n", grille_de_jeux[0], grille_de_jeux[1], grille_de_jeux[2]);
    printf("---|---|---\n");
    // Deuxieme ligne : cases 3, 4, 5
    printf(" %c | %c | %c \n", grille_de_jeux[3], grille_de_jeux[4], grille_de_jeux[5]);
    printf("---|---|---\n");
    // Troisieme ligne : cases 6, 7, 8
    printf(" %c | %c | %c \n", grille_de_jeux[6], grille_de_jeux[7], grille_de_jeux[8]);
    printf("\n");
}

// ========== VERIFICATION DE VICTOIRE ==========
// Verifie toutes les combinaisons gagnantes possibles
// Retourne 1 si victoire detectee, 0 sinon
int verifier_victoire()
{
    // ===== VERIFICATION DES LIGNES HORIZONTALES =====
    // Verifie les 3 lignes (0-1-2, 3-4-5, 6-7-8)
    for(int i = 0; i <= 6; i += 3)
    {
        // Si les 3 cases de la ligne sont identiques = victoire
        if(grille_de_jeux[i] == grille_de_jeux[i+1] && grille_de_jeux[i+1] == grille_de_jeux[i+2])
            return 1;
    }
    
    // ===== VERIFICATION DES COLONNES VERTICALES =====
    // Verifie les 3 colonnes (0-3-6, 1-4-7, 2-5-8)
    for(int i = 0; i <= 2; i++)
    {
        // Si les 3 cases de la colonne sont identiques = victoire
        if(grille_de_jeux[i] == grille_de_jeux[i+3] && grille_de_jeux[i+3] == grille_de_jeux[i+6])
            return 1;
    }
    
    // ===== VERIFICATION DE LA DIAGONALE PRINCIPALE =====
    // Diagonale haut-gauche a bas-droite (cases 0-4-8)
    if(grille_de_jeux[0] == grille_de_jeux[4] && grille_de_jeux[4] == grille_de_jeux[8])
        return 1;
    
    // ===== VERIFICATION DE LA DIAGONALE SECONDAIRE =====
    // Diagonale haut-droite a bas-gauche (cases 2-4-6)
    if(grille_de_jeux[2] == grille_de_jeux[4] && grille_de_jeux[4] == grille_de_jeux[6])
        return 1;

    // Aucune victoire detectee
    return 0;
}

// ========== CHANGEMENT DE JOUEUR ==========
// Alterne entre le joueur humain (1) et l'ordinateur (2)
void changer_joueur()
{
    // Operateur ternaire : si c'est 1 devient 2, si c'est 2 devient 1
    joueur_actuel = (joueur_actuel == 1) ? 2 : 1;
}

// ========== RECHERCHE D'UN COUP GAGNANT ==========
// Cherche s'il existe un coup qui permet au symbole donne de gagner
// Parametre : 'X' ou 'O'
// Retourne : la position gagnante (0-8), ou 0 si aucune trouvee
int trouver_coup_gagnant(char symbole)
{
    // ===== ANALYSE DES LIGNES HORIZONTALES =====
    // Pour chaque ligne, verifie les 3 combinaisons possibles
    for(int i = 0; i <= 6; i += 3) {
        // Cas 1 : les deux premieres cases sont au symbole, la troisieme est libre
        if(grille_de_jeux[i] == symbole && grille_de_jeux[i+1] == symbole && grille_de_jeux[i+2] >= '0' && grille_de_jeux[i+2] <= '8')
            return i+2;
        // Cas 2 : premiere et troisieme cases au symbole, milieu libre
        if(grille_de_jeux[i] == symbole && grille_de_jeux[i+2] == symbole && grille_de_jeux[i+1] >= '0' && grille_de_jeux[i+1] <= '8')
            return i+1;
        // Cas 3 : deuxieme et troisieme cases au symbole, premiere libre
        if(grille_de_jeux[i+1] == symbole && grille_de_jeux[i+2] == symbole && grille_de_jeux[i] >= '0' && grille_de_jeux[i] <= '8')
            return i;
    }

    // ===== ANALYSE DES COLONNES VERTICALES =====
    // Pour chaque colonne, verifie les 3 combinaisons possibles
    for(int i = 0; i <= 2; i++) {
        // Cas 1 : haut et milieu au symbole, bas libre
        if(grille_de_jeux[i] == symbole && grille_de_jeux[i+3] == symbole && grille_de_jeux[i+6] >= '0' && grille_de_jeux[i+6] <= '8')
            return i+6;
        // Cas 2 : haut et bas au symbole, milieu libre
        if(grille_de_jeux[i] == symbole && grille_de_jeux[i+6] == symbole && grille_de_jeux[i+3] >= '0' && grille_de_jeux[i+3] <= '8')
            return i+3;
        // Cas 3 : milieu et bas au symbole, haut libre
        if(grille_de_jeux[i+3] == symbole && grille_de_jeux[i+6] == symbole && grille_de_jeux[i] >= '0' && grille_de_jeux[i] <= '8')
            return i;
    }

    // ===== ANALYSE DE LA DIAGONALE PRINCIPALE (0-4-8) =====
    // Verifie les 3 combinaisons possibles
    if(grille_de_jeux[0] == symbole && grille_de_jeux[4] == symbole && grille_de_jeux[8] >= '0' && grille_de_jeux[8] <= '8')
        return 8;
    if(grille_de_jeux[0] == symbole && grille_de_jeux[8] == symbole && grille_de_jeux[4] >= '0' && grille_de_jeux[4] <= '8')
        return 4;
    if(grille_de_jeux[4] == symbole && grille_de_jeux[8] == symbole && grille_de_jeux[0] >= '0' && grille_de_jeux[0] <= '8')
        return 0;

    // ===== ANALYSE DE LA DIAGONALE SECONDAIRE (2-4-6) =====
    // Verifie les 3 combinaisons possibles
    if(grille_de_jeux[2] == symbole && grille_de_jeux[4] == symbole && grille_de_jeux[6] >= '0' && grille_de_jeux[6] <= '8')
        return 6;
    if(grille_de_jeux[2] == symbole && grille_de_jeux[6] == symbole && grille_de_jeux[4] >= '0' && grille_de_jeux[4] <= '8')
        return 4;
    if(grille_de_jeux[4] == symbole && grille_de_jeux[6] == symbole && grille_de_jeux[2] >= '0' && grille_de_jeux[2] <= '8')
        return 2;

    // Aucun coup gagnant trouve
    return 0;
}

// ========== INTELLIGENCE ARTIFICIELLE DE L'ORDINATEUR ==========
// Strategie hierarchique pour choisir le meilleur coup
// Retourne : la position a jouer (0-8)
int jouer_ordinateur()
{
    int coup;
    
    // ===== PRIORITE 1 : GAGNER =====
    // Si l'ordinateur peut gagner en un coup, il le fait
    coup = trouver_coup_gagnant('O');
    if(coup != 0)
        return coup;

    // ===== PRIORITE 2 : BLOQUER LE JOUEUR =====
    // Si le joueur est sur le point de gagner, bloquer son coup
    coup = trouver_coup_gagnant('X');
    if(coup != 0)
        return coup;

    // ===== PRIORITE 3 : PRENDRE LE CENTRE =====
    // Le centre (case 4) est strategiquement la meilleure position
    if(grille_de_jeux[4] >= '0' && grille_de_jeux[4] <= '8')
        return 4;

    // ===== PRIORITE 4 : PRENDRE UN COIN =====
    // Les coins (0, 2, 6, 8) sont les deuxiemes meilleures positions
    int coins[] = {0, 2, 6, 8};
    for(int i = 0; i < 4; i++) {
        // Verifie si le coin est libre (contient encore un chiffre)
        if(grille_de_jeux[coins[i]] >= '0' && grille_de_jeux[coins[i]] <= '8')
            return coins[i];
    }

    // ===== PRIORITE 5 : PRENDRE N'IMPORTE QUELLE CASE LIBRE =====
    // En dernier recours, joue dans la premiere case disponible
    for(int i = 0; i < 9; i++) {
        if(grille_de_jeux[i] >= '0' && grille_de_jeux[i] <= '8')
            return i;
    }
    
    // Cas de securite (ne devrait jamais arriver si la logique est correcte)
    return 0;
}