/* main.c : PARTIE E - programme principal de l'analyseur manuel
 *
 * Utilisation :  ./analyseur [options] fichier.shs
 *   -g  grammaire    -d  DEBUT/SUIVANT    -s  selection    -m  table M
 *   -l  jetons       -t  trace de l'analyse
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grammar.h"
#include "first_follow.h"          /* partie B */
#include "table_m.h"               /* partie C */
#include "errors.h"
#include "lexer.h"                 /* partie D */
#include "parser.h"

int main(int argc, char **argv)
{
    const char *fichier = NULL;
    int opt_grammaire = 0, opt_debut = 0, opt_selection = 0, opt_table = 0;
    int opt_jetons = 0, opt_trace = 0;

    /* ---- 1. lire les options de la ligne de commande ---- */
    for (int i = 1; i < argc; i++) {
        if      (strcmp(argv[i], "-g") == 0) opt_grammaire = 1;
        else if (strcmp(argv[i], "-d") == 0) opt_debut = 1;
        else if (strcmp(argv[i], "-s") == 0) opt_selection = 1;
        else if (strcmp(argv[i], "-m") == 0) opt_table = 1;
        else if (strcmp(argv[i], "-l") == 0) opt_jetons = 1;
        else if (strcmp(argv[i], "-t") == 0) opt_trace = 1;
        else                                 fichier = argv[i];
    }
    (void)opt_selection;

    /* ---- 2. partie A : la grammaire ---- */
    initializeGrammar();
    if (opt_grammaire) {            /* verification et affichage seulement avec -g */
        if (!verifyGrammar()) return 2;
        printf("\n"); printGrammar(); printf("\n");
    }

    /* ---- 3. partie B : ANNULABLE, DEBUT et SUIVANT ---- */
    computeNullable();
    computeFirst();
    computeFollow();
    if (opt_debut) {
        char nom[64];
        for (int i = 0; i < NT_COUNT; i++) {
            snprintf(nom, sizeof nom, "DEBUT(%s)", nt_names[i]);
            printSet(nom, debut[i]);
        }
        printf("\n");
        for (int i = 0; i < NT_COUNT; i++) {
            snprintf(nom, sizeof nom, "SUIVANT(%s)", nt_names[i]);
            printSet(nom, suivant[i]);
        }
        printf("\n");
    }

    /* ---- partie C : table M ---- */
    initializeTable();
    int conflits = remplirTable();
    if (conflits > 0) {
        fprintf(stderr, "La grammaire n'est pas LL(1) : %d conflit(s) dans la table M.\n", conflits);
        return 2;
    }
    if (opt_table) printTable();
    /* -s (ensembles de selection) : pas encore de fonction d'affichage dans la partie C */

    if (fichier == NULL) {
        if (!(opt_grammaire || opt_debut || opt_selection || opt_table))
            fprintf(stderr, "Usage : %s [options] fichier.shs\n", argv[0]);
        return 0;
    }

    /* ---- 4. partie D : analyse lexicale puis analyse syntaxique ---- */
    nom_fichier = fichier;          /* pour File "..." dans les messages */
    Token *tokens = NULL;
    int n = scanner(fichier, &tokens);
    if (n < 0) { perror(fichier); return 1; }

    if (opt_jetons) {
        afficher_jetons(tokens, n);
    } else {
        trace_actif = opt_trace;
        analyser(tokens, n);
    }

    /* ---- 5. bilan ---- */
    int echec = (erreurs_lexicales > 0 || erreurs_syntaxiques > 0);
    if (echec)
        fprintf(stderr, "\n%d lexical error(s), %d syntax error(s).\n",
                erreurs_lexicales, erreurs_syntaxiques);
    else if (!opt_jetons)
        puts("Syntax OK.");

    afficher_table_symboles();
    free(tokens);
    return echec ? 1 : 0;           /* 0 = correct, 1 = erreurs */
}