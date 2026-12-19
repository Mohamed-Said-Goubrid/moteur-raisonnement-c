//se code peut resoudre les quatres problèmes (monkeys, school, blocs, le probleme du berger)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

#define MAX 20  // Taille maximale des tableaux pour les faits, préconditions, ajouts, suppressions, etc.

typedef char string[20];  // Définition d'un type 'string' comme un tableau de 20 caractères

// Structure représentant une règle
typedef struct {
    string action;  // Action associée à la règle
    string preconnants[MAX];  // Liste des préconditions
    int nb_preconnants;  // Nombre de préconditions
    string ajouter[MAX];  // Liste des faits à ajouter après application de la règle
    int nb_ajouter;  // Nombre de faits à ajouter
    string supprimer[MAX];  // Liste des faits à supprimer après application de la règle
    int nb_supprimer;  // Nombre de faits à supprimer
} act;

// Structure représentant un état
typedef struct {
    string faits[MAX];  // Liste des faits dans cet état
    int nb_faits;  // Nombre de faits dans cet état
    int regle_utilisee;  // Index de la règle utilisée pour arriver à cet état
} Etat;

// Tableau contenant toutes les règles
act rules[MAX];
int nbRules = 0;  // Nombre total de règles
string Fin[MAX];  // Liste des faits finaux pour atteindre l'objectif
int nbFin = 0;  // Nombre de faits finaux
Etat etats[50];  // Tableau représentant les états rencontrés pendant la recherche
int sommet = 0;  // Pointeur vers l'état actuel

struct timeval start, end;
// Fonction pour analyser une ligne et extraire une liste de faits ou d'éléments séparés par des virgules
int parseLine(char source[], string cible[]) {
    int i = 0, n = 0;
    // Cherche le premier caractère ':' ou fin de chaîne
    while (source[i] != ':' && source[i] != '\0') i++;
    if (source[i] == '\0') return 0;  // Si ':' n'est pas trouvé, retourne 0 (aucun élément trouvé)
    i++;  // Avance après ':'
    int j = i;
    // Parcourt le reste de la ligne
    while (source[i] != '\0') {
        if (source[i] == ',' || source[i] == '\n') {  // Séparateur trouvé
            while (source[j] == ' ') j++;  // Ignore les espaces au début
            memcpy(cible[n], &source[j], i - j);  // Copie la chaîne à la position cible
            cible[n][i - j] = '\0';  // Assure que la chaîne se termine par '\0'
            n++;  // Incrémente le nombre d'éléments trouvés
            j = i + 1;  // Met à jour l'index de début pour le prochain élément
        }
        i++;
    }
    // Si un élément reste après le dernier séparateur, l'ajoute à la liste
    if (j < i) {
        while (source[j] == ' ') j++;
        memcpy(cible[n], &source[j], i - j);
        cible[n][i - j] = '\0';
        n++;
    }
    return n;  // Retourne le nombre d'éléments trouvés
}

// Fonction vérifiant si tous les faits finaux sont atteints
int butAtteint(string faits[], int nbFaits, string Fin[], int nbFin) {
    for (int i = 0; i < nbFin; i++) {  // Parcourt tous les éléments de Fin
        int found = 0;
        int j = 0;
        // Recherche chaque fait final dans la liste des faits
        while (j < nbFaits && !found) {
            if (strcmp(faits[j], Fin[i]) == 0) {
                found = 1;  // Trouvé, marque le fait comme trouvé
            }
            j++;  // Passe au fait suivant
        }

        if (!found) return 0;  // Si un fait final n'est pas trouvé, retourne 0
    }
    return 1;  // Tous les faits finaux sont trouvés, retourne 1
}

// Fonction vérifiant si une règle est applicable à l'état actuel
int regleApplicable(act rule, string faits[], int nbFaits) {
    for (int i = 0; i < rule.nb_preconnants; i++) {  // Parcourt chaque précondition
        int found = 0;
        int j = 0;
        // Recherche chaque précondition dans la liste des faits
        while (j < nbFaits && !found) {
            if (strcmp(faits[j], rule.preconnants[i]) == 0) {
                found = 1;  // Précondition trouvée
            }
            j++;
        }

        if (!found) return 0;  // Si une précondition n'est pas trouvée, règle inapplicable
    }
    return 1;  // Toutes les préconditions sont remplies, règle applicable
}

// Fonction pour appliquer une règle à un état donné et retourner le nouvel état
int appliquerRegle(act rule, string avant[], int nbAvant, string apres[]) {
    int nbApres = 0;

    // Copie les faits existants sauf ceux à supprimer
    for (int i = 0; i < nbAvant; i++) {
        int k = 0;
        
        // Vérifie si le fait doit être supprimé
        while (k < rule.nb_supprimer && strcmp(avant[i], rule.supprimer[k]) != 0) {
            k++;
        }

        // Si l'élément n'est pas dans la liste des suppressions, on le garde
        if (k == rule.nb_supprimer) {
            strcpy(apres[nbApres++], avant[i]);
        }
    }

    // Ajoute les nouveaux faits
    for (int i = 0; i < rule.nb_ajouter; i++) {
        strcpy(apres[nbApres++], rule.ajouter[i]);
    }

    return nbApres;  // Retourne le nombre total de faits après application de la règle
}

// Fonction pour afficher l'état actuel (les faits)
void afficherEtat(string faits[], int nbFaits) {
    printf("  Faits :");
    for (int i = 0; i < nbFaits; i++) printf(" %s", faits[i]);
    printf("\n");
}

// Fonction vérifiant si deux états sont égaux (en comparant leurs faits)
int etatsEgaux(string faits1[], int nb1, string faits2[], int nb2) {
    if (nb1 != nb2) return 0;  // Si les nombres de faits sont différents, les états ne sont pas égaux

    int trouves[MAX] = {0};

    for (int i = 0; i < nb1; i++) {
        int j = 0;
        
        // Cherche faits1[i] dans faits2[]
        while (j < nb2 && (trouves[j] || strcmp(faits1[i], faits2[j]) != 0)) {
            j++;
        }

        // Si faits1[i] n'est pas trouvé dans faits2, les états sont différents
        if (j == nb2) return 0;

        trouves[j] = 1;  // Marque faits2[j] comme utilisé
    }
    
    return 1;  // Tous les faits ont été trouvés, les états sont égaux
}

void melangerRegles(act tab[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);  // Choisir un indice aléatoire entre 0 et i

        // Échanger tab[i] et tab[j]
        act temp = tab[i];
        tab[i] = tab[j];
        tab[j] = temp;
    }
}


int main() {
    char c[1000];
    FILE *monflux = fopen("blocs.txt", "r");  // Ouvre le fichier contenant les règles et faits
    if (!monflux) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 1;
    }

    fgets(c, sizeof(c), monflux);
    etats[0].nb_faits = parseLine(c, etats[0].faits);  // Initialise l'état initial à partir du fichier
    fgets(c, sizeof(c), monflux);
    nbFin = parseLine(c, Fin);  // Initialise les faits finaux
    etats[0].regle_utilisee = -1;

    int i = -1;
    // Lit le fichier ligne par ligne pour charger les règles
    while (fgets(c, sizeof(c), monflux)) {
        if (strncmp(c, "****", 4) == 0) {
            i++; nbRules++; continue;  // Un séparateur de règle trouvé, on passe à la règle suivante
        }
        if (strncmp(c, "action:", 7) == 0) {
            string tmp[1];
            parseLine(c, tmp);
            strcpy(rules[i].action, tmp[0]);  // Charge l'action de la règle
        } else if (strncmp(c, "preconds:", 9) == 0) {
            rules[i].nb_preconnants = parseLine(c, rules[i].preconnants);  // Charge les préconditions
        } else if (strncmp(c, "add:", 4) == 0) {
            rules[i].nb_ajouter = parseLine(c, rules[i].ajouter);  // Charge les faits à ajouter
        } else if (strncmp(c, "delete:", 7) == 0) {
            rules[i].nb_supprimer = parseLine(c, rules[i].supprimer);  // Charge les faits à supprimer
        }
    }
    fclose(monflux);
    srand(time(NULL));  // Initialise le générateur de nombres aléatoires
    melangerRegles(rules, nbRules);  // Mélange les règles aléatoirement

    gettimeofday(&start, NULL);
    int possible = 1, IR = 0;

    // Boucle principale de recherche, tant que l'objectif n'est pas atteint
    while (!butAtteint(etats[sommet].faits, etats[sommet].nb_faits, Fin, nbFin) && possible) {
        printf("\n--- État %d ---\n", sommet);
        afficherEtat(etats[sommet].faits, etats[sommet].nb_faits);

        int trouve = 0;
        for (int i = IR; i < nbRules; i++) {
            if (!regleApplicable(rules[i], etats[sommet].faits, etats[sommet].nb_faits)) continue;

            printf("Application de la règle %d : %s\n", i, rules[i].action);
            Etat newEtat;
            newEtat.nb_faits = appliquerRegle(rules[i], etats[sommet].faits, etats[sommet].nb_faits, newEtat.faits);
            newEtat.regle_utilisee = i;

            int dejaVisite = 0;
            for (int k = 0; k <= sommet; k++) {
                if (etatsEgaux(newEtat.faits, newEtat.nb_faits, etats[k].faits, etats[k].nb_faits)) {
                    dejaVisite = 1;
                    break;
                }
            }

            if (!dejaVisite) {
                etats[++sommet] = newEtat;
                IR = 0;
                trouve = 1;
                break;
            } else {
                printf("État déjà visité, on ignore cette règle.\n");
            }
        }

        // Si aucune règle n'a pu être appliquée, on fait un backtrack
        if (!trouve) {
            if (sommet == 0) possible = 0;  // Impossible d'atteindre le but
            else {
                printf("Backtrack depuis l'état %d\n", sommet);
                IR = etats[sommet--].regle_utilisee + 1;
            }
        }
    }
    
    // Affiche le résultat final
    printf("\n=== Résultat final ===\n");
    afficherEtat(etats[sommet].faits, etats[sommet].nb_faits);

    if (butAtteint(etats[sommet].faits, etats[sommet].nb_faits, Fin, nbFin)) {
        printf("But atteint !\n");
    } 
    else {
        printf("Impossible d'atteindre le but avec les règles fournies.\n");
    }

    gettimeofday(&end, NULL);
    double delay = (end.tv_sec - start.tv_sec)*1e6 + (end.tv_usec-start.tv_usec);
    printf("%0.0lf microsecondes écoulées\n",delay);
    return 0;
    
}
