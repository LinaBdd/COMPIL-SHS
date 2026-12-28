/* lexer.c : PARTIE D - analyse lexicale ecrite a la main (sous-ensemble SmartHomeScript)
 *
 * Memes regles que shs.l (Flex) :
 *   - les mots-cles sont reconnus avant les identificateurs ;
 *   - identificateur : lettre suivie de lettres, chiffres ou _ (20 caracteres au plus) ;
 *   - entier : au plus 5 chiffres et valeur <= 100 ;   flottant : chiffres . chiffres ;
 *   - erreurs : "malformed float", "invalid identifier", "integer out of range",
 *               "identifier too long", "unterminated string", "unknown character".
 * Apres une erreur lexicale on renvoie un jeton "fictif" pour eviter une cascade
 * d'erreurs de syntaxe.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"
#include "errors.h"

const char *nom_jeton(int type)
{
    return (type >= 0 && type < T_COUNT) ? t_names[type] : "OTHER";
}

#define MAX_ID_LEN  20
#define MAX_INT     100


/* mots-cles. Ceux qui ne sont pas dans le sous-ensemble donnent AUTRE */

static const struct { const char *mot; int type; } mots_cles[] = {
    { "HOME", KW_HOME },       { "VAR", KW_VAR },          { "DEVICE", KW_DEVICE },
    { "IF", KW_IF },           { "THEN", KW_THEN },        { "ELSE", KW_ELSE },
    { "WHILE", KW_WHILE },     { "PRINT", KW_PRINT },      { "TURN_ON", KW_TURN_ON },
    { "TURN_OFF", KW_TURN_OFF },{ "TRUE", KW_TRUE },       { "FALSE", KW_FALSE },
    { "INTEGER", KW_INTEGER }, { "FLOAT", KW_FLOAT },      { "BOOLEAN", KW_BOOLEAN },
    { "LIGHT", KW_LIGHT },     { "HEATER", KW_HEATER },

    { "CONST", AUTRE },  { "SENSOR", AUTRE },  { "READ", AUTRE },   { "LISTEN", AUTRE },
    { "SET", AUTRE },    { "AND", AUTRE },     { "OR", AUTRE },     { "NOT", AUTRE },
    { "STRING", AUTRE }, { "AIR_CONDITIONER", AUTRE }, { "DOOR", AUTRE },
    { "MOTION", AUTRE }, { "TEMPERATURE", AUTRE },     { "HUMIDITY", AUTRE },
};

static int chercher_mot_cle(const char *mot)
{
    for (size_t i = 0; i < sizeof mots_cles / sizeof mots_cles[0]; i++)
        if (strcmp(mot, mots_cles[i].mot) == 0) return mots_cles[i].type;
    return -1;                                   /* pas un mot-cle */
}


typedef struct Entree {
    char name[MAX_ID_LEN + 1];
    int  line;                                   /* ligne de la premiere apparition */
    struct Entree *next;
} Entree;

static Entree *tete = NULL, *queue = NULL;

static void inserer_symbole(const char *nom, int ligne)
{
    for (Entree *s = tete; s; s = s->next)
        if (strcmp(s->name, nom) == 0) return;   /* deja present */

    Entree *s = calloc(1, sizeof *s);
    if (!s) exit(1);
    snprintf(s->name, sizeof s->name, "%s", nom);
    s->line = ligne;
    if (queue) queue->next = s; else tete = s;
    queue = s;
}

void afficher_table_symboles(void)
{
    puts("\nSymbol table");
    printf("%-20s %-5s %-5s %s\n", "Name", "Kind", "Type", "First line");
    for (Entree *s = tete; s; s = s->next)
        printf("%-20s %-5s %-5s %d\n", s->name, "ID", "-", s->line);
}

/* tableau de jetons qui grandit au fur et a mesure  */

static Token *liste;
static int    nb, capacite;

static void emettre(int type, int ligne, int col, const char *debut, int longueur, int fictif)
{
    if (nb == capacite) {
        capacite = capacite ? 2 * capacite : 256;
        liste = realloc(liste, capacite * sizeof *liste);
        if (!liste) exit(1);
    }
    Token *t = &liste[nb++];
    t->type = type;  t->line = ligne;  t->col = col;  t->fictif = fictif;
    if (longueur > (int)sizeof t->text - 1) longueur = (int)sizeof t->text - 1;
    memcpy(t->text, debut, longueur);
    t->text[longueur] = '\0';
}


/* lecture du fichier en memoire */

static char *lire_fichier(const char *nom)
{
    FILE *f = fopen(nom, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long taille = ftell(f);
    rewind(f);
    char *texte = malloc(taille + 1);
    if (!texte) exit(1);
    size_t lu = fread(texte, 1, taille, f);
    texte[lu] = '\0';
    fclose(f);
    return texte;
}


int scanner(const char *chemin, Token **tokens)
{
    char *source = lire_fichier(chemin);
    if (!source) return -1;

    const char *p = source;
    int ligne = 1, col = 1;
    nb = 0;  capacite = 0;  liste = NULL;

    for (;;) {
        char c = *p;

        if (c == '\0') { emettre(END_MARKER, ligne, col, "#", 1, 0); break; }

        if (c == '\n') { ligne++; col = 1; p++; continue; }
        if (c == ' ' || c == '\t' || c == '\r') { col++; p++; continue; }
        if (c == '/' && p[1] == '/') {
            while (*p && *p != '\n') { p++; col++; }
            continue;
        }

        const char *debut = p;                   /* debut du jeton */
        int col_debut = col;


        if (isalpha((unsigned char)c)) {

            while (isalnum((unsigned char)*p) || *p == '_') p++;
            int len = (int)(p - debut);
            col += len;

            char mot[64];
            snprintf(mot, sizeof mot, "%.*s", len, debut);

            int type = chercher_mot_cle(mot);

            if (type >= 0) {

                emettre(type, ligne, col_debut, debut, len, 0);

            } else if (len > MAX_ID_LEN) {

                signaler_erreur_lexicale(ligne, col_debut, "identifier too long");
                emettre(ID, ligne, col_debut, debut, len, 1);

            } else {

                inserer_symbole(mot, ligne);
                emettre(ID, ligne, col_debut, debut, len, 0);

            }
            continue;
        }

        if (isdigit((unsigned char)c)) {

            while (isdigit((unsigned char)*p)) p++;

            if (isalpha((unsigned char)*p)) {

                while (isalnum((unsigned char)*p) || *p == '_') p++;
                signaler_erreur_lexicale(ligne, col_debut, "invalid identifier");
                emettre(ID, ligne, col_debut, debut, (int)(p - debut), 1);

            } else if (*p == '.' && isdigit((unsigned char)p[1])) {

                p++;
                while (isdigit((unsigned char)*p)) p++;
                emettre(FLOAT_CST, ligne, col_debut, debut, (int)(p - debut), 0);

            } else if (*p == '.') {

                p++;
                signaler_erreur_lexicale(ligne, col_debut, "malformed float");
                emettre(FLOAT_CST, ligne, col_debut, debut, (int)(p - debut), 1);

            } else {

                int len = (int)(p - debut);
                char mot[64];
                snprintf(mot, sizeof mot, "%.*s", len, debut);

                if (len > 5 || atol(mot) > MAX_INT) {

                    signaler_erreur_lexicale(ligne, col_debut, "integer out of range");
                    emettre(INT_CST, ligne, col_debut, debut, len, 1);

                } else {

                    emettre(INT_CST, ligne, col_debut, debut, len, 0);
                }

            }

            col += (int)(p - debut);
            continue;
        }

        if (c == '"') {
            p++;

            while (*p && *p != '"' && *p != '\n') p++;

            if (*p == '"') {

                p++;
                emettre(AUTRE, ligne, col_debut, debut, (int)(p - debut), 0);

            } else {

                signaler_erreur_lexicale(ligne, col_debut, "unterminated string");
                emettre(AUTRE, ligne, col_debut, debut, (int)(p - debut), 1);

            }

            col += (int)(p - debut);
            continue;
        }


        if (p[1] == '=' && (c == '=' || c == '!' || c == '<' || c == '>')) {

            int type = (c == '=') ? EQ : (c == '!') ? NEQ : (c == '<') ? LE : GE;
            emettre(type, ligne, col_debut, debut, 2, 0);
            p += 2;  col += 2;
            continue;

        }

        int type = -1;
        switch (c) {
            case '<': type = LT;       break;
            case '>': type = GT;       break;
            case '=': type = ASSIGN;   break;
            case '+': type = PLUS;     break;
            case '-': type = MINUS;    break;
            case '*': type = MUL;      break;
            case '/': type = DIV;      break;
            case '(': type = LPAREN;   break;
            case ')': type = RPAREN;   break;
            case '{': type = LBRACE;   break;
            case '}': type = RBRACE;   break;
            case ';': type = SEMI;     break;
            case ':': type = COLON;    break;
            case '[': case ']': case ',': type = AUTRE; break;
        }

        if (type >= 0) {

            emettre(type, ligne, col_debut, debut, 1, 0);

        } else {

            char msg[48];
            snprintf(msg, sizeof msg, "unknown character '%c'", c);
            signaler_erreur_lexicale(ligne, col_debut, msg);
        }

        p++;  col++;
    }

    free(source);
    *tokens = liste;
    return nb;
}


void afficher_jetons(const Token *tokens, int n)
{
    for (int i = 0; i < n; i++) {
        if (tokens[i].type == END_MARKER || tokens[i].fictif) continue;
        printf("%-14s %-20s (%d:%d)\n", nom_jeton(tokens[i].type), tokens[i].text,
               tokens[i].line, tokens[i].col);
    }
}