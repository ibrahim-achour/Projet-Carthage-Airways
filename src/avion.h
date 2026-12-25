#ifndef AVION_H
#define AVION_H
//test git
#include <gtk/gtk.h>

typedef struct
{
    int jour, mois, annee;
} date;

typedef struct
{
    char modele[50];
    char etat[20];
    int id;
    int capacite_max;
    int places_reservees;
    int heures_vol;
    date derniere_revision;
    date prochaine_echeance;
} avion;

int ajouter_avion(char *filename, avion a);
int modifier_avion(char *filename, int id, avion nouv);
int supprimer_avion(char *filename, int id);
int existe_avion(char *filename, int id); /* unicite */
int controle_saisie_avion(avion a);
int places_disponibles(avion a);
int disponible_depuis_check(int etat);
int critere_depuis_combo(char *texte, char *dest);

int afficher_tous(GtkWidget *liste, char *filename, int dispo);
int afficher_operationnelle(GtkWidget *liste, char *filename, int dispo);
int afficher_en_maintenance(GtkWidget *liste, char *filename, int dispo);
int rechercher_avions(GtkWidget *liste, char *filename, char *critere, const char *valeur, date d);

#endif
