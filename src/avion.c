#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtk/gtk.h>
#include "avion.h"

enum
{
    EID,
    EMODELE,
    EETAT,
    ECAPACITE,
    ERESERVEES,
    EHEURES,
    EREVISION,
    EECHEANCE,
    COLUMNS
};

int existe_avion(char *filename, int id)
{
    int tr = 0;
    avion a;
    FILE *f = fopen(filename, "r");
    if (f != NULL)
    {
        while (tr == 0 && fscanf(f, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                      &a.id, a.modele, a.etat, &a.capacite_max, &a.places_reservees, &a.heures_vol,
                      &a.derniere_revision.jour, &a.derniere_revision.mois, &a.derniere_revision.annee,
                      &a.prochaine_echeance.jour, &a.prochaine_echeance.mois, &a.prochaine_echeance.annee) != EOF)
        {
            if (a.id == id)
                tr = 1;
        }
        fclose(f);
    }
    return tr;
}

int controle_saisie_avion(avion a)
{
    if (a.id <= 0) return 0;
    if (strlen(a.modele) == 0) return 0;
    if (strcmp(a.etat, "operationnelle") != 0 && strcmp(a.etat, "maintenance") != 0 &&
        strcmp(a.etat, "hors_service") != 0) return 0;
    if (a.capacite_max <= 0) return 0;
    if (a.places_reservees < 0 || a.places_reservees > a.capacite_max) return 0;
    if (a.heures_vol < 0) return 0;
    if (a.derniere_revision.jour < 1 || a.derniere_revision.jour > 31 ||
        a.derniere_revision.mois < 1 || a.derniere_revision.mois > 12 ||
        a.derniere_revision.annee < 1900) return 0;
    if (a.prochaine_echeance.jour < 1 || a.prochaine_echeance.jour > 31 ||
        a.prochaine_echeance.mois < 1 || a.prochaine_echeance.mois > 12 ||
        a.prochaine_echeance.annee < 1900) return 0;
    return 1;
}

int ajouter_avion(char *filename, avion a)
{
    FILE *f;
    if (controle_saisie_avion(a) == 0) return 0;     /* controle de saisie */
    if (existe_avion(filename, a.id) == 1) return 0; /* unicite */

    f = fopen(filename, "a");
    if (f != NULL)
    {
        fprintf(f, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                a.id, a.modele, a.etat, a.capacite_max, a.places_reservees, a.heures_vol,
                a.derniere_revision.jour, a.derniere_revision.mois, a.derniere_revision.annee,
                a.prochaine_echeance.jour, a.prochaine_echeance.mois, a.prochaine_echeance.annee);
        fclose(f);
        return 1;
    }
    else return 0;
}

int supprimer_avion(char *filename, int id)
{
    int tr = 0;
    avion a;
    char tmp[300];
    FILE *f, *f2;

    strcpy(tmp, filename);
    strcat(tmp, ".tmp");

    f = fopen(filename, "r");
    f2 = fopen(tmp, "w");
    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                      &a.id, a.modele, a.etat, &a.capacite_max, &a.places_reservees, &a.heures_vol,
                      &a.derniere_revision.jour, &a.derniere_revision.mois, &a.derniere_revision.annee,
                      &a.prochaine_echeance.jour, &a.prochaine_echeance.mois, &a.prochaine_echeance.annee) != EOF)
        {
            if (a.id == id)
                tr = 1;
            else
                fprintf(f2, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                        a.id, a.modele, a.etat, a.capacite_max, a.places_reservees, a.heures_vol,
                        a.derniere_revision.jour, a.derniere_revision.mois, a.derniere_revision.annee,
                        a.prochaine_echeance.jour, a.prochaine_echeance.mois, a.prochaine_echeance.annee);
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);

    if (tr == 1)
    {
        remove(filename);
        rename(tmp, filename);
    }
    else
        remove(tmp);
    return tr;
}

int modifier_avion(char *filename, int id, avion nouv)
{
    int tr = 0;
    avion a;
    char tmp[300];
    FILE *f, *f2;

    if (controle_saisie_avion(nouv) == 0) return 0; /* controle de saisie */

    strcpy(tmp, filename);
    strcat(tmp, ".tmp");

    f = fopen(filename, "r");
    f2 = fopen(tmp, "w");
    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                      &a.id, a.modele, a.etat, &a.capacite_max, &a.places_reservees, &a.heures_vol,
                      &a.derniere_revision.jour, &a.derniere_revision.mois, &a.derniere_revision.annee,
                      &a.prochaine_echeance.jour, &a.prochaine_echeance.mois, &a.prochaine_echeance.annee) != EOF)
        {
            if (a.id == id)
            {
                a = nouv;
                tr = 1;
            }
            fprintf(f2, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                    a.id, a.modele, a.etat, a.capacite_max, a.places_reservees, a.heures_vol,
                    a.derniere_revision.jour, a.derniere_revision.mois, a.derniere_revision.annee,
                    a.prochaine_echeance.jour, a.prochaine_echeance.mois, a.prochaine_echeance.annee);
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);

    if (tr == 1)
    {
        remove(filename);
        rename(tmp, filename);
    }
    else
        remove(tmp);
    return tr;
}

int places_disponibles(avion a)
{
    return a.capacite_max - a.places_reservees;
}

int disponible_depuis_check(int etat)
{
    if (etat == 1) return 1;
    else return 0;
}

int critere_depuis_combo(char *texte, char *dest)
{
    if (texte == NULL) return 0;

    if (strcmp(texte, "ID") == 0) strcpy(dest, "id");
    else if (strcmp(texte, "Modele") == 0) strcpy(dest, "modele");
    else if (strcmp(texte, "Etat") == 0) strcpy(dest, "etat");
    else if (strcmp(texte, "Capacite min") == 0) strcpy(dest, "capacite");
    else if (strcmp(texte, "Date de revision") == 0) strcpy(dest, "date");
    else return 0;
    return 1;
}

/* ---------- TreeView ---------- */

void creer_colonnes(GtkWidget *liste)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", EID, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Modele", renderer, "text", EMODELE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Etat", renderer, "text", EETAT, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Capacite max", renderer, "text", ECAPACITE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Places reservees", renderer, "text", ERESERVEES, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Heures de vol", renderer, "text", EHEURES, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Derniere revision", renderer, "text", EREVISION, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Prochaine echeance", renderer, "text", EECHEANCE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
}

int correspond_avion(avion a, char *critere, const char *valeur, date d)
{
    if (strcmp(critere, "id") == 0)
        return (strlen(valeur) == 0 || a.id == atoi(valeur));
    if (strcmp(critere, "modele") == 0)
        return (strlen(valeur) == 0 || strstr(a.modele, valeur) != NULL);
    if (strcmp(critere, "etat") == 0)
        return (strlen(valeur) == 0 || strstr(a.etat, valeur) != NULL);
    if (strcmp(critere, "capacite") == 0)
        return (strlen(valeur) == 0 || a.capacite_max >= atoi(valeur));
    if (strcmp(critere, "date") == 0)
        return (a.derniere_revision.jour == d.jour && a.derniere_revision.mois == d.mois &&
                a.derniere_revision.annee == d.annee);
    return 1;
}

int afficher_filtre(GtkWidget *liste, char *filename, char *etat, int dispo,
                           char *critere, const char *valeur, date d)
{
    GtkTreeIter iter;
    GtkListStore *store;
    avion a;
    char rev[20], ech[20];
    int nb = 0;
    FILE *f;

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));
    if (store == NULL)
        creer_colonnes(liste);

    /* la liste contient 8 colonnes */
    store = gtk_list_store_new(COLUMNS, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT,
                               G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);

    f = fopen(filename, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%d %s %s %d %d %d %d %d %d %d %d %d\n",
                      &a.id, a.modele, a.etat, &a.capacite_max, &a.places_reservees, &a.heures_vol,
                      &a.derniere_revision.jour, &a.derniere_revision.mois, &a.derniere_revision.annee,
                      &a.prochaine_echeance.jour, &a.prochaine_echeance.mois, &a.prochaine_echeance.annee) != EOF)
        {
            if ((strcmp(etat, "") == 0 || strcmp(a.etat, etat) == 0) &&
                (dispo == 0 || places_disponibles(a) > 0) &&
                correspond_avion(a, critere, valeur, d) == 1)
            {
                sprintf(rev, "%d/%d/%d", a.derniere_revision.jour, a.derniere_revision.mois, a.derniere_revision.annee);
                sprintf(ech, "%d/%d/%d", a.prochaine_echeance.jour, a.prochaine_echeance.mois, a.prochaine_echeance.annee);

                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter, EID, a.id, EMODELE, a.modele, EETAT, a.etat,
                                   ECAPACITE, a.capacite_max, ERESERVEES, a.places_reservees,
                                   EHEURES, a.heures_vol, EREVISION, rev, EECHEANCE, ech, -1);
                nb++;
            }
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
    return nb;
}

int afficher_tous(GtkWidget *liste, char *filename, int dispo)
{
    date d = {0, 0, 0};
    return afficher_filtre(liste, filename, "", dispo, "", "", d);
}

int afficher_operationnelle(GtkWidget *liste, char *filename, int dispo)
{
    date d = {0, 0, 0};
    return afficher_filtre(liste, filename, "operationnelle", dispo, "", "", d);
}

int afficher_en_maintenance(GtkWidget *liste, char *filename, int dispo)
{
    date d = {0, 0, 0};
    return afficher_filtre(liste, filename, "maintenance", dispo, "", "", d);
}

int rechercher_avions(GtkWidget *liste, char *filename, char *critere, const char *valeur, date d)
{
    return afficher_filtre(liste, filename, "", 0, critere, valeur, d);
}
