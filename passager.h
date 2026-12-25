#ifndef PASSAGER_H_INCLUDED
#define PASSAGER_H_INCLUDED
#include <stdio.h>

typedef struct
{
    char id[20];
    char login[32];
    char nom[30];
    char prenom[30];
    char email[50];
    char telephone[20];
    char passeport[100];
    int  jour, mois, annee;

    int compte_status;
    char motif_blocage[100];

    int points;
    char niveau[20];

} passager;

/* CRUD */
int ajouter(char *filename, passager p);
int modifier(char *filename, char *id, passager nouv);
int supprimer(char *filename, char *id);
passager chercher(char *filename, char *id);

/* Charger les passagers dans un tableau (treeview) */
int charger(char *filename, passager tab[], int n);

/* Controles de saisie champ par champ (1 = valide, 0 = invalide) :
   permettent d'afficher un message precis dans l'interface */
int a_espace(char *s);
int nom_valide(char *s);
int email_valide(char *s);
int telephone_valide(char *s);
int passeport_valide(char *s);
int date_valide(int j, int m, int a);

/* Unicite et controle de saisie */
int existe(char *filename, char *id);
int unicite(char *filename, passager p, char *id_ignore);
int controle_saisie(passager p);

/* Tri par nom */
int reecrire(char *filename, passager tab[], int n);
int trier_croissant(char *filename);
int trier_decroissant(char *filename);

/* Espace personnel du passager connecte */
/* id = identifiant du passager connecte. Renvoie 1 = ok, 0 = passager introuvable,
   -1 = email ou telephone invalide, -2 = email deja utilise par un autre passager */
int enregistrer_mes_modification(char *filename, char *id, char *email, char *telephone);

/* Blocage / reactiver un compte */
int status_compte(char *filename, char *id, char *motif);

/* Points de fidelite */
int calculer_niveau(passager *p);
int ajouter_points(char *filename, char *id, int montant);

#endif
