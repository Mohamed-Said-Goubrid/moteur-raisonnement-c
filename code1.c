//ce code peut resoudre les deux premiers problèmes (monkeys, school)
#include <stdio.h>
#include <string.h>
#include <sys/time.h>

typedef char string[20];
struct timeval start, end;
typedef struct {
    string action;
    string preconnants[10];
    int nb_preconnants;
    string ajouter[10];
    int nb_ajouter;
    string supprimer[10];
    int nb_supprimer;
    int deja_appliquee;
} act;

act rules[6];
int nbRules = 0;
string Debut[10];
int nbDebut = 0;
string Fin[10];
int nbFin = 0;

int parseLine(char source[], string cible[]) {
    int i = 0, n = 0;  // i: l'indice de source[], n: l'indice de cible[]
    while (source[i] != ':') i++;  // Avancer jusqu'à ':'
    i++;  // Avancer au début du premier mot
    int j = i;  // Marquer le début du premier mot avec j
    while (source[i] != '\n') {
        if (source[i] == ',') {
            // Extraire les i-j caractères à partir de j
            while (source[j] == ' ') j++;  // Sauter les espaces avant l'élément
            memcpy(&cible[n], &source[j], i - j);
            cible[n][i - j] = '\0';  // Assurer que la chaîne est bien terminée
            n++;
            j = i + 1;  // Marquer le début de la chaîne suivante avec j
        }
        i++;
    }
    return n;
}

int butAtteint(string Debut[], int nbDebut, string Fin[], int nbFin) {
    for (int i = 0; i < nbFin; i++) {  // Parcourt les conditions de fin
        int found = 0;
        for (int j = 0; j < nbDebut; j++) {  // Vérifie si Fin[i] est dans Debut[]
            if (strcmp(Debut[j], Fin[i]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) return 0;  // Une condition finale est absente → but non atteint
    }
    return 1;  // Toutes les conditions sont satisfaites → but atteint
}

int regleApplicable(act rule, string Debut[], int nbDebut) {
	if (rule.deja_appliquee) {
        return 0;  // Si la règle a déjà été appliquée, elle n'est pas applicable
    }
    for (int i = 0; i < rule.nb_preconnants; i++) {  // Pour chaque précondition de la règle
        int found = 0;
        for (int j = 0; j < nbDebut; j++) {  // Vérifier si cette précondition est présente dans l'état actuel
            printf("Comparaison: \"%s\" == \"%s\"\n", Debut[j], rule.preconnants[i]);  // Debug
            if (strcmp(Debut[j], rule.preconnants[i]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) return 0;  // Si une précondition n'est pas remplie, la règle n'est pas applicable
    }
    return 1;  // Si toutes les préconditions sont satisfaites, la règle est applicable
}

int appliquerRegle(act rule, string Debut[], int nbDebut) {
    // Suppression des éléments de "delete"
    for (int i = 0; i < rule.nb_supprimer; i++) {
        for (int j = 0; j < nbDebut; j++) {
            if (strcmp(Debut[j], rule.supprimer[i]) == 0) {
                // Décaler les éléments du tableau pour supprimer l'élément
                for (int k = j; k < nbDebut - 1; k++) {
                    strcpy(Debut[k], Debut[k + 1]);
                }
                nbDebut--;  // Réduire le nombre d'éléments dans l'état actuel
                break;
            }
        }
    }

    // Ajout des éléments de "add"
    for (int i = 0; i < rule.nb_ajouter; i++) {
        strcpy(Debut[nbDebut], rule.ajouter[i]);  // Ajouter l'élément à la fin de l'état actuel
        nbDebut++;
    }

    // Débogage pour afficher l'état actuel de Debut[]
    printf("État de Debut après application de la règle %s :\n", rule.action);
    for (int i = 0; i < nbDebut; i++) {
        printf("  %s\n", Debut[i]);
    }
    return nbDebut;
}

int main() {
    int i = -1;
    char c[1000];
    string cible[30];
    FILE *monflux = fopen("monkeys.txt", "r");
    if (monflux == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 1;  // Quitter le programme avec une erreur
    }

    fgets(c, 1000, monflux);
    nbDebut = parseLine(c, Debut);
    fgets(c, 1000, monflux);
    nbFin = parseLine(c, Fin);
    
    while (fgets(c, 1000, monflux) != NULL) {
        // Détection d'une nouvelle action
        if (strncmp(c, "****", 4) == 0) {
            i++;  // Nouvelle action
            nbRules++;
            rules[i].deja_appliquee = 0;
            continue;
        }

        // Détection des lignes spécifiques et extraction des informations
        if (strncmp(c, "action:", 7) == 0) {
            string temp[1];  // Crée un tableau temporaire de type string pour passer à la fonction
            parseLine(c, temp);  // Utilise le tableau temporaire
            strcpy(rules[i].action, temp[0]);  // Copie le résultat dans rules[i].action
        }

        if (strncmp(c, "preconds:", 9) == 0) {
            rules[i].nb_preconnants = parseLine(c, rules[i].preconnants);  // Stocke les préconditions
        }
        if (strncmp(c, "add:", 4) == 0) {
            rules[i].nb_ajouter = parseLine(c, rules[i].ajouter);  // Stocke les éléments à ajouter
        }
        if (strncmp(c, "delete:", 7) == 0) {
            rules[i].nb_supprimer = parseLine(c, rules[i].supprimer);  // Stocke les éléments à supprimer
        }
    }
    fclose(monflux);
    gettimeofday(&start, NULL);
    // Boucle d'inférence : appliquer les règles jusqu'à atteindre l'objectif
    while (!butAtteint(Debut, nbDebut, Fin, nbFin)) {
        printf("État actuel de Debut avant itération :\n");
        for (int i = 0; i < nbDebut; i++) {
            printf("  %s\n", Debut[i]);
        }

        int regle_appliquee = 0;
        for (int i = 0; i < nbRules; i++) {
            if (regleApplicable(rules[i], Debut, nbDebut)) {
                printf("Application de la règle: %s\n", rules[i].action);
                nbDebut = appliquerRegle(rules[i], Debut, nbDebut);  // Mettre à jour nbDebut
                regle_appliquee = 1;
                rules[i].deja_appliquee=1;
                break;  // On applique une seule règle par itération
            }
        }

        if (!regle_appliquee) {
            printf("Aucune règle applicable, raisonnement bloqué.\n");
            break;
        }
    }
    gettimeofday(&end, NULL);
    double delay = (end.tv_sec - start.tv_sec)*1e6 + (end.tv_usec-start.tv_usec);

    // Vérification du résultat
    if (butAtteint(Debut, nbDebut, Fin, nbFin)) {
        printf("But atteint !\n");
    } else {
        printf("Impossible d'atteindre le but avec les règles fournies.\n");
    }
    printf("%0.0lf microsecondes écoulées\n",delay);

    return 0;
}