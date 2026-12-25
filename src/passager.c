#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "passager.h"



int ajouter(char *filename, passager p)
{
    FILE *f = fopen(filename, "a");
    if (f != NULL)
    {
        fprintf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                p.jour, p.mois, p.annee,
                p.compte_status, p.motif_blocage, p.points, p.niveau);
        fclose(f);
        return 1;
    }
    else return 0;
}

int modifier(char *filename, char *id, passager nouv)
{
    int tr = 0;
    passager p;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                      &p.jour, &p.mois, &p.annee,
                      &p.compte_status, p.motif_blocage, &p.points, p.niveau) != EOF)
        {
            if (strcmp(p.id, id) == 0)
            {
                p = nouv;
                tr = 1;
            }
            fprintf(f2, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                    p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                    p.jour, p.mois, p.annee,
                    p.compte_status, p.motif_blocage, p.points, p.niveau);
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);
    remove(filename);
    rename("tmp.txt", filename);
    return tr;
}

int supprimer(char *filename, char *id)
{
    int tr = 0;
    passager p;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("tmp.txt", "w");
    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                      &p.jour, &p.mois, &p.annee,
                      &p.compte_status, p.motif_blocage, &p.points, p.niveau) != EOF)
        {
            if (strcmp(p.id, id) == 0)
                tr = 1;
            else
                fprintf(f2, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                        p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                        p.jour, p.mois, p.annee,
                        p.compte_status, p.motif_blocage, p.points, p.niveau);
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);
    remove(filename);
    rename("tmp.txt", filename);
    return tr;
}

/* Si le passager n'existe pas : p.id = "-1" */
passager chercher(char *filename, char *id)
{
    passager p;
    int tr = 0;
    FILE *f = fopen(filename, "r");
    if (f != NULL)
    {
        while (tr == 0 && fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                      &p.jour, &p.mois, &p.annee,
                      &p.compte_status, p.motif_blocage, &p.points, p.niveau) != EOF)
        {
            if (strcmp(p.id, id) == 0)
                tr = 1;
        }
        fclose(f);
    }
    if (tr == 0)
        strcpy(p.id, "-1");
    return p;
}

int charger(char *filename, passager tab[], int n)
{
    int i = 0;
    FILE *f = fopen(filename, "r");
    if (f != NULL)
    {
        while (i < n && fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      tab[i].id, tab[i].login, tab[i].nom, tab[i].prenom, tab[i].email,
                      tab[i].telephone, tab[i].passeport,
                      &tab[i].jour, &tab[i].mois, &tab[i].annee,
                      &tab[i].compte_status, tab[i].motif_blocage, &tab[i].points,
                      tab[i].niveau) != EOF)
        {
            i++;
        }
        fclose(f);
    }
    return i;
}


int existe(char *filename, char *id)
{
    passager p = chercher(filename, id);
    return (strcmp(p.id, id) == 0);
}

int unicite(char *filename, passager p, char *id_ignore)
{
    passager q;
    int ok = 1;
    FILE *f = fopen(filename, "r");
    if (f != NULL)
    {
        while (ok && fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      q.id, q.login, q.nom, q.prenom, q.email, q.telephone, q.passeport,
                      &q.jour, &q.mois, &q.annee,
                      &q.compte_status, q.motif_blocage, &q.points, q.niveau) != EOF)
        {
            if (id_ignore != NULL && strcmp(q.id, id_ignore) == 0)
                continue;
            if (strcmp(q.id, p.id) == 0 || strcmp(q.login, p.login) == 0 ||
                strcmp(q.email, p.email) == 0 || strcmp(q.passeport, p.passeport) == 0)
                ok = 0;
        }
        fclose(f);
    }
    return ok;
}


int a_espace(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (isspace((unsigned char)s[i]))
            return 1;
    return 0;
}

int nom_valide(char *s)   /* lettres (accents compris) et '-' uniquement */
{
    int i;
    if (strlen(s) == 0) return 0;
    for (i = 0; s[i] != '\0'; i++)
        if (!isalpha((unsigned char)s[i]) && (unsigned char)s[i] < 0x80 && s[i] != '-')
            return 0;
    return 1;
}

int email_valide(char *s)
{
    char *arobase, *point;
    if (strlen(s) < 5 || a_espace(s)) return 0;
    arobase = strchr(s, '@');
    if (arobase == NULL || arobase == s || strchr(arobase + 1, '@') != NULL) return 0;
    point = strrchr(arobase, '.');
    if (point == NULL || point == arobase + 1 || *(point + 1) == '\0') return 0;
    return 1;
}

int telephone_valide(char *s)   /* 8 chiffres */
{
    int i;
    if (strlen(s) != 8) return 0;
    for (i = 0; i < 8; i++)
        if (!isdigit((unsigned char)s[i]))
            return 0;
    return 1;
}

int passeport_valide(char *s)   /* 6 a 20 lettres/chiffres */
{
    int i;
    if (strlen(s) < 6 || strlen(s) > 20) return 0;
    for (i = 0; s[i] != '\0'; i++)
        if (!isalnum((unsigned char)s[i]))
            return 0;
    return 1;
}

int date_valide(int j, int m, int a)
{
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (a < 1900 || a > 2100 || m < 1 || m > 12 || j < 1) return 0;
    if (m == 2 && ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0))
        return j <= 29;
    return j <= jours[m - 1];
}

/* 1 si tous les champs sont valides, 0 sinon */
int controle_saisie(passager p)
{
    if (strlen(p.id) == 0 || a_espace(p.id)) return 0;
    if (strlen(p.login) == 0 || a_espace(p.login)) return 0;
    if (!nom_valide(p.nom)) return 0;
    if (!nom_valide(p.prenom)) return 0;
    if (!email_valide(p.email)) return 0;
    if (!telephone_valide(p.telephone)) return 0;
    if (!passeport_valide(p.passeport)) return 0;
    if (!date_valide(p.jour, p.mois, p.annee)) return 0;
    if (p.compte_status != 0 && p.compte_status != 1) return 0;
    if (p.points < 0) return 0;
    return 1;
}


/* Reecrit tout le tableau dans le fichier */
int reecrire(char *filename, passager tab[], int n)
{
    int i;
    FILE *f = fopen(filename, "w");
    if (f == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                tab[i].id, tab[i].login, tab[i].nom, tab[i].prenom, tab[i].email,
                tab[i].telephone, tab[i].passeport,
                tab[i].jour, tab[i].mois, tab[i].annee,
                tab[i].compte_status, tab[i].motif_blocage, tab[i].points, tab[i].niveau);
    fclose(f);
    return 1;
}

/* Tri a bulles par nom (puis prenom), ordre croissant */
int trier_croissant(char *filename)
{
    passager tab[1000];
    passager tmp;
    int n, i, j, r;

    n = charger(filename, tab, 1000);
    if (n == 0) return 0;

    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
        {
            r = strcmp(tab[j].nom, tab[j + 1].nom);
            if (r == 0)
                r = strcmp(tab[j].prenom, tab[j + 1].prenom);
            if (r > 0)
            {
                tmp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = tmp;
            }
        }
    return reecrire(filename, tab, n);
}

/* Tri a bulles par nom (puis prenom), ordre decroissant */
int trier_decroissant(char *filename)
{
    passager tab[1000];
    passager tmp;
    int n, i, j, r;

    n = charger(filename, tab, 1000);
    if (n == 0) return 0;

    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
        {
            r = strcmp(tab[j].nom, tab[j + 1].nom);
            if (r == 0)
                r = strcmp(tab[j].prenom, tab[j + 1].prenom);
            if (r < 0)
            {
                tmp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = tmp;
            }
        }
    return reecrire(filename, tab, n);
}

int enregistrer_mes_modification(char *filename, char *id, char *email, char *telephone)
{
    passager p, test;

    if (!email_valide(email) || !telephone_valide(telephone) || strlen(email) >= sizeof(p.email))
        return -1;

    p = chercher(filename, id);
    if (strcmp(p.id, id) != 0)
        return 0;

    test = p;
    strcpy(test.email, email);
    if (!unicite(filename, test, id))      /* email deja pris par un autre passager */
        return -2;

    strcpy(p.email, email);
    strcpy(p.telephone, telephone);
    return modifier(filename, id, p);
}

int status_compte(char *filename, char *id, char *motif)
{
    int tr = 0, i;
    passager p;
    FILE *f, *f2;

    /* controle du motif avant d'ouvrir les fichiers */
    passager cible = chercher(filename, id);
    if (strcmp(cible.id, id) == 0 && cible.compte_status == 1 &&
        (motif == NULL || strlen(motif) == 0))
        return -1;

    f = fopen(filename, "r");
    f2 = fopen("tmp.txt", "w");
    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                      &p.jour, &p.mois, &p.annee,
                      &p.compte_status, p.motif_blocage, &p.points, p.niveau) != EOF)
        {
            if (strcmp(p.id, id) == 0)
            {
                if (p.compte_status == 1)
                {
                    p.compte_status = 0;
                    strncpy(p.motif_blocage, motif, sizeof(p.motif_blocage) - 1);
                    p.motif_blocage[sizeof(p.motif_blocage) - 1] = '\0';
                    for (i = 0; p.motif_blocage[i] != '\0'; i++)
                        if (p.motif_blocage[i] == ' ')
                            p.motif_blocage[i] = '_';
                }
                else
                {
                    p.compte_status = 1;
                    strcpy(p.motif_blocage, "-");
                }
                tr = 1;
            }
            fprintf(f2, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                    p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                    p.jour, p.mois, p.annee,
                    p.compte_status, p.motif_blocage, p.points, p.niveau);
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);
    remove(filename);
    rename("tmp.txt", filename);
    return tr;
}

int calculer_niveau(passager *p)
{
    if (p->points >= 2000)      strcpy(p->niveau, "Platinum");
    else if (p->points >= 1000) strcpy(p->niveau, "Gold");
    else if (p->points >= 500)  strcpy(p->niveau, "Silver");
    else                        strcpy(p->niveau, "Standard");
    return 1;
}


/* montant en DT : 1 point par tranche de 10 DT (250 DT -> 25 points) */
int ajouter_points(char *filename, char *id, int montant)
{
    int tr = 0;
    passager p;
    FILE *f, *f2;

    if (montant < 10)
        return -1;

    f = fopen(filename, "r");
    f2 = fopen("tmp.txt", "w");
    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                      p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                      &p.jour, &p.mois, &p.annee,
                      &p.compte_status, p.motif_blocage, &p.points, p.niveau) != EOF)
        {
            if (strcmp(p.id, id) == 0)
            {
                p.points += montant / 10;
                calculer_niveau(&p);
                tr = 1;
            }
            fprintf(f2, "%s %s %s %s %s %s %s %d %d %d %d %s %d %s\n",
                    p.id, p.login, p.nom, p.prenom, p.email, p.telephone, p.passeport,
                    p.jour, p.mois, p.annee,
                    p.compte_status, p.motif_blocage, p.points, p.niveau);
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);
    remove(filename);
    rename("tmp.txt", filename);
    return tr;
}
