#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtk/gtk.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "passager.h"
#include "avion.h"


/* Fichier de donnees des passagers (dossier d'execution) */
#define FICHIER_PASSAGERS "passagers.txt"

/* ---------- utilitaires (formulaire passager admin) ---------- */

static const char *champs_passager[] = { "ABtextId", "ABtextMdp", "ABtextNom",
                                         "ABtextPrenom", "ABtextEmail",
                                         "ABtextTel", "ABtextPasseport" };

static void
afficher_message (GtkWidget *parent, GtkMessageType type, const char *texte)
{
  GtkWidget *dlg = gtk_message_dialog_new (GTK_WINDOW (parent),
                                           GTK_DIALOG_MODAL,
                                           type, GTK_BUTTONS_OK,
                                           "%s", texte);
  gtk_dialog_run (GTK_DIALOG (dlg));
  gtk_widget_destroy (dlg);
}

static void
copier_texte (char *dest, size_t taille, GtkWidget *fenetre, const char *nom_widget)
{
  GtkWidget *w = lookup_widget (fenetre, nom_widget);
  g_strlcpy (dest, gtk_entry_get_text (GTK_ENTRY (w)), taille);
  g_strstrip (dest);
}

/* Vrai pendant que le programme remplit lui-meme le formulaire
   (evite que le signal "changed" de ABtextId se relance en boucle) */
static int en_remplissage = 0;

/* Remet a zero les panneaux "Points de fidelite" et "Statut du compte" */
static void
reinitialiser_panneaux (GtkWidget *fenetre)
{
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelPointsAdmin")), "Points : -");
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelNiveauAdmin")), "Niveau : -");
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelRemiseAdmin")), "Remise : -");
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelStatutCompte")),
                      "Aucun passager selectionne.");
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (fenetre, "ABradioActif")), TRUE);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextMotif")), "");
}

static void
vider_formulaire (GtkWidget *fenetre)
{
  unsigned i;
  for (i = 0; i < sizeof champs_passager / sizeof champs_passager[0]; i++)
    gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, champs_passager[i])), "");
  reinitialiser_panneaux (fenetre);
}

/* Remise accordee selon le niveau de fidelite (a adapter a votre cahier des charges) */
static int
remise_niveau (const char *niveau)
{
  if (strcmp (niveau, "Platinum") == 0) return 15;
  if (strcmp (niveau, "Gold") == 0)     return 10;
  if (strcmp (niveau, "Silver") == 0)   return 5;
  return 0;
}

/* Affiche un passager : formulaire, date, points/niveau/remise, statut, motif */
static void
afficher_passager (GtkWidget *fenetre, const passager *p)
{
  char tampon[220];
  char motif[100];
  int i;

  en_remplissage = 1;

  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextId")),       p->id);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextMdp")),      p->login);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextNom")),      p->nom);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextPrenom")),   p->prenom);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextEmail")),    p->email);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextTel")),      p->telephone);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextPasseport")), p->passeport);

  /* Date : jour 1..31, mois 1..12, annee 2026 en descendant (jusqu'a 1906) */
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (fenetre, "ABcomboJour")),  p->jour - 1);
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (fenetre, "ABcomboMois")),  p->mois - 1);
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (fenetre, "ABcomboAnnee")), 2026 - p->annee);

  /* Fidelite */
  snprintf (tampon, sizeof tampon, "Points : %d", p->points);
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelPointsAdmin")), tampon);
  snprintf (tampon, sizeof tampon, "Niveau : %s", p->niveau);
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelNiveauAdmin")), tampon);
  snprintf (tampon, sizeof tampon, "Remise : %d %%", remise_niveau (p->niveau));
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelRemiseAdmin")), tampon);

  /* Statut du compte */
  g_strlcpy (motif, p->motif_blocage, sizeof motif);
  if (strcmp (motif, "-") == 0)
    motif[0] = '\0';
  for (i = 0; motif[i] != '\0'; i++)
    if (motif[i] == '_')
      motif[i] = ' ';

  if (p->compte_status == 1) {
    snprintf (tampon, sizeof tampon, "Passager %s (%s %s) : compte ACTIF",
              p->id, p->nom, p->prenom);
    gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (fenetre, "ABradioActif")), TRUE);
    gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextMotif")), "");
  } else {
    snprintf (tampon, sizeof tampon, "Passager %s (%s %s) : compte BLOQUE",
              p->id, p->nom, p->prenom);
    gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (fenetre, "ABradioBloque")), TRUE);
    gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextMotif")), motif);
  }
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelStatutCompte")), tampon);

  en_remplissage = 0;
}

/* Cree le modele et les colonnes du tableau des passagers (une seule fois) */
void
init_treeview_passagers (GtkWidget *fenetre)
{
  GtkWidget *tree = lookup_widget (fenetre, "ABtreePassagers");
  GtkListStore *store;
  GtkCellRenderer *rendu;
  GtkTreeViewColumn *col;
  int i;
  static const char *titres[] = { "ID", "Nom", "Prenom", "Email", "Telephone",
                                  "Passeport", "Naissance", "Statut", "Points",
                                  "Niveau" };

  if (tree == NULL)
    return;

  if (gtk_tree_view_get_model (GTK_TREE_VIEW (tree)) == NULL) {
    store = gtk_list_store_new (10, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                G_TYPE_STRING);
    gtk_tree_view_set_model (GTK_TREE_VIEW (tree), GTK_TREE_MODEL (store));
    g_object_unref (store);
  }

  if (gtk_tree_view_get_column (GTK_TREE_VIEW (tree), 0) == NULL) {
    for (i = 0; i < 10; i++) {
      rendu = gtk_cell_renderer_text_new ();
      col = gtk_tree_view_column_new_with_attributes (titres[i], rendu,
                                                      "text", i, NULL);
      gtk_tree_view_append_column (GTK_TREE_VIEW (tree), col);
    }
  }
  gtk_tree_view_set_headers_visible (GTK_TREE_VIEW (tree), TRUE);
}

/* 1 si le passager contient le texte recherche (texte deja en minuscules) */
static int
correspond (const passager *p, const char *recherche)
{
  char tout[400];
  char *bas;
  int ok;

  if (recherche[0] == '\0')
    return 1;
  snprintf (tout, sizeof tout, "%s|%s|%s|%s|%s|%s", p->id, p->nom, p->prenom,
            p->email, p->telephone, p->passeport);
  bas = g_ascii_strdown (tout, -1);
  ok = (strstr (bas, recherche) != NULL);
  g_free (bas);
  return ok;
}

/* Recharge le tableau depuis le fichier en appliquant recherche + filtres */
void
rafraichir_passagers (GtkWidget *fenetre)
{
  static passager tab[1000];
  GtkWidget *tree = lookup_widget (fenetre, "ABtreePassagers");
  GtkTreeModel *modele;
  GtkTreeIter iter;
  char *recherche, *niveau;
  int bloques, n, i, affiches = 0;
  char ddn[16], points[16], total[40];

  if (tree == NULL)
    return;
  modele = gtk_tree_view_get_model (GTK_TREE_VIEW (tree));
  if (modele == NULL)
    return;

  recherche = g_strdup (gtk_entry_get_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextRecherche"))));
  g_strstrip (recherche);
  {
    char *bas = g_ascii_strdown (recherche, -1);
    g_free (recherche);
    recherche = bas;
  }

  niveau = gtk_combo_box_get_active_text (GTK_COMBO_BOX (lookup_widget (fenetre, "ABcomboNiveauFiltre")));
  if (gtk_combo_box_get_active (GTK_COMBO_BOX (lookup_widget (fenetre, "ABcomboNiveauFiltre"))) <= 0) {
    g_free (niveau);
    niveau = NULL;                     /* "Tous les niveaux" */
  }
  bloques = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (lookup_widget (fenetre, "ABcheckBloquesSeulement")));

  n = charger (FICHIER_PASSAGERS, tab, 1000);
  gtk_list_store_clear (GTK_LIST_STORE (modele));

  for (i = 0; i < n; i++) {
    if (!correspond (&tab[i], recherche))
      continue;
    if (niveau != NULL && strcmp (tab[i].niveau, niveau) != 0)
      continue;
    if (bloques && tab[i].compte_status != 0)
      continue;

    snprintf (ddn, sizeof ddn, "%02d/%02d/%04d", tab[i].jour, tab[i].mois, tab[i].annee);
    snprintf (points, sizeof points, "%d", tab[i].points);
    gtk_list_store_append (GTK_LIST_STORE (modele), &iter);
    gtk_list_store_set (GTK_LIST_STORE (modele), &iter,
                        0, tab[i].id,
                        1, tab[i].nom,
                        2, tab[i].prenom,
                        3, tab[i].email,
                        4, tab[i].telephone,
                        5, tab[i].passeport,
                        6, ddn,
                        7, (tab[i].compte_status == 1) ? "Actif" : "Bloque",
                        8, points,
                        9, tab[i].niveau,
                        -1);
    affiches++;
  }

  snprintf (total, sizeof total, "%d passager(s)", affiches);
  gtk_label_set_text (GTK_LABEL (lookup_widget (fenetre, "ABlabelTotal")), total);

  g_free (recherche);
  g_free (niveau);
}

/* Remplit automatiquement le formulaire quand l'identifiant tape correspond
   a un passager deja enregistre (branche sur le signal "changed" dans main.c). */
void
on_AB_text_id_changed                  (GtkEditable     *editable,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (editable));
  char id[sizeof ((passager *) 0)->id];
  passager p;

  if (en_remplissage)
    return;

  copier_texte (id, sizeof id, fenetre, "ABtextId");
  if (id[0] == '\0' || a_espace (id)) {
    reinitialiser_panneaux (fenetre);
    return;
  }

  p = chercher (FICHIER_PASSAGERS, id);
  if (strcmp (p.id, id) != 0) {        /* nouveau passager : formulaire intact */
    reinitialiser_panneaux (fenetre);
    return;
  }
  afficher_passager (fenetre, &p);
}

/* =====================================================================
   AVIONS (onglet "Avions" de la fenetre administrateur)
   ===================================================================== */

/* Fichier de donnees des avions (dossier d'execution) */
#define FICHIER_AVIONS "avion.txt"

static int statut_avion = 1;   /* 1 = Tous, 2 = Operationnels, 3 = En maintenance */
static int dispo_avion  = 0;   /* 1 = seulement les avions avec places disponibles */

/* Recharge le tableau des avions selon le radio et la case cochee */
static void
rafraichir_avions (GtkWidget *w)
{
  GtkWidget *liste = lookup_widget (w, "tv_avions");

  if (liste == NULL)
    return;
  if (statut_avion == 2)
    afficher_operationnelle (liste, FICHIER_AVIONS, dispo_avion);
  else if (statut_avion == 3)
    afficher_en_maintenance (liste, FICHIER_AVIONS, dispo_avion);
  else
    afficher_tous (liste, FICHIER_AVIONS, dispo_avion);
}

/* Appele par main.c : affiche les avions existants au lancement */
void
init_avions (GtkWidget *fenetre)
{
  rafraichir_avions (fenetre);
}

/* Lit le formulaire avion dans une structure avion */
static void
lire_avion (GtkWidget *w, avion *a)
{
  int i, choix;

  memset (a, 0, sizeof *a);
  a->id = atoi (gtk_entry_get_text (GTK_ENTRY (lookup_widget (w, "entry_id"))));

  g_strlcpy (a->modele, gtk_entry_get_text (GTK_ENTRY (lookup_widget (w, "entry_modele"))),
             sizeof a->modele);
  g_strstrip (a->modele);
  for (i = 0; a->modele[i] != '\0'; i++)
    if (a->modele[i] == ' ')
      a->modele[i] = '_';              /* le fichier est separe par des espaces */

  /* Etat : le combo propose Operationnel / En_Maintenance / Hors_Service,
     avion.c attend operationnelle / maintenance / hors_service */
  choix = gtk_combo_box_get_active (GTK_COMBO_BOX (lookup_widget (w, "combo_etat")));
  if (choix == 0)      strcpy (a->etat, "operationnelle");
  else if (choix == 1) strcpy (a->etat, "maintenance");
  else if (choix == 2) strcpy (a->etat, "hors_service");
  else                 a->etat[0] = '\0';

  a->capacite_max     = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_capacite")));
  a->places_reservees = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_reservees")));
  a->heures_vol       = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_heures")));
  a->derniere_revision.jour   = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_jour")));
  a->derniere_revision.mois   = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_mois")));
  a->derniere_revision.annee  = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_annee")));
  a->prochaine_echeance.jour  = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_jour")));
  a->prochaine_echeance.mois  = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_mois")));
  a->prochaine_echeance.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_annee")));
}

/* Affiche le nombre de places disponibles */
static void
afficher_places_dispo (GtkWidget *w, avion a)
{
  char txt[20];

  snprintf (txt, sizeof txt, "%d", places_disponibles (a));
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "lbl_places_dispo")), txt);
}

void
on_EQ_window_destroy                   (GtkObject       *object,
                                        gpointer         user_data)
{

}


void
on_EQ_entry_login_mdp_activate         (GtkEntry        *entry,
                                        gpointer         user_data)
{

}


void
on_EQ_btn_connexion_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_AB_btn_ajouter_clicked              (GtkButton       *button,
                                        gpointer         user_data)
{
  /* Les widgets du formulaire, recuperes avec lookup_widget */
  GtkWidget *input_id, *input_login, *input_nom, *input_prenom;
  GtkWidget *input_email, *input_tel, *input_passeport;
  GtkWidget *combo_jour, *combo_mois, *combo_annee;
  GtkWidget *fenetre;
  passager p;
  int i_jour, i_mois, i_annee;

  fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));

  input_id       = lookup_widget (GTK_WIDGET (button), "ABtextId");
  input_login    = lookup_widget (GTK_WIDGET (button), "ABtextMdp");
  input_nom      = lookup_widget (GTK_WIDGET (button), "ABtextNom");
  input_prenom   = lookup_widget (GTK_WIDGET (button), "ABtextPrenom");
  input_email    = lookup_widget (GTK_WIDGET (button), "ABtextEmail");
  input_tel      = lookup_widget (GTK_WIDGET (button), "ABtextTel");
  input_passeport = lookup_widget (GTK_WIDGET (button), "ABtextPasseport");
  combo_jour     = lookup_widget (GTK_WIDGET (button), "ABcomboJour");
  combo_mois     = lookup_widget (GTK_WIDGET (button), "ABcomboMois");
  combo_annee    = lookup_widget (GTK_WIDGET (button), "ABcomboAnnee");

  /* Lire les valeurs saisies et les mettre dans la structure passager */
  memset (&p, 0, sizeof p);
  g_strlcpy (p.id,        gtk_entry_get_text (GTK_ENTRY (input_id)),        sizeof p.id);
  g_strlcpy (p.login,     gtk_entry_get_text (GTK_ENTRY (input_login)),     sizeof p.login);
  g_strlcpy (p.nom,       gtk_entry_get_text (GTK_ENTRY (input_nom)),       sizeof p.nom);
  g_strlcpy (p.prenom,    gtk_entry_get_text (GTK_ENTRY (input_prenom)),    sizeof p.prenom);
  g_strlcpy (p.email,     gtk_entry_get_text (GTK_ENTRY (input_email)),     sizeof p.email);
  g_strlcpy (p.telephone, gtk_entry_get_text (GTK_ENTRY (input_tel)),       sizeof p.telephone);
  g_strlcpy (p.passeport, gtk_entry_get_text (GTK_ENTRY (input_passeport)), sizeof p.passeport);

  i_jour  = gtk_combo_box_get_active (GTK_COMBO_BOX (combo_jour));
  i_mois  = gtk_combo_box_get_active (GTK_COMBO_BOX (combo_mois));
  i_annee = gtk_combo_box_get_active (GTK_COMBO_BOX (combo_annee));

  /* Controles de saisie */
  if (p.id[0] == '\0' || a_espace (p.id)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Identifiant obligatoire, sans espace.");
    return;
  }
  if (p.login[0] == '\0' || a_espace (p.login)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Login obligatoire, sans espace.");
    return;
  }
  if (!nom_valide (p.nom)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Nom invalide (lettres et '-' uniquement).");
    return;
  }
  if (!nom_valide (p.prenom)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Prenom invalide (lettres et '-' uniquement).");
    return;
  }
  if (!email_valide (p.email)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Email invalide.");
    return;
  }
  if (!telephone_valide (p.telephone)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Telephone invalide (8 chiffres).");
    return;
  }
  if (!passeport_valide (p.passeport)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Passeport invalide (6 a 20 lettres/chiffres).");
    return;
  }
  if (i_jour < 0 || i_mois < 0 || i_annee < 0) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Veuillez choisir la date de naissance.");
    return;
  }
  p.jour  = i_jour + 1;
  p.mois  = i_mois + 1;
  p.annee = 2026 - i_annee;
  if (!date_valide (p.jour, p.mois, p.annee)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Date de naissance invalide.");
    return;
  }

  /* Valeurs par defaut d'un nouveau passager */
  p.compte_status = 1;                 /* compte actif */
  strcpy (p.motif_blocage, "-");
  p.points = 0;
  calculer_niveau (&p);                /* niveau "Standard" */

  /* Unicite : identifiant, puis login / email / passeport */
  if (existe (FICHIER_PASSAGERS, p.id)) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "Cet identifiant existe deja.");
    return;
  }
  if (!unicite (FICHIER_PASSAGERS, p, NULL)) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "Login, email ou passeport deja utilise.");
    return;
  }

  /* Ajout dans le fichier (fonction ajouter de passager.c) */
  if (ajouter (FICHIER_PASSAGERS, p)) {
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Passager ajoute avec succes.");
    vider_formulaire (fenetre);
    rafraichir_passagers (fenetre);
  } else {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "Impossible d'ecrire dans le fichier passagers.txt.");
  }
}


void
on_AB_btn_modifier_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{
  /* Les widgets du formulaire, recuperes avec lookup_widget */
  GtkWidget *input_id, *input_login, *input_nom, *input_prenom;
  GtkWidget *input_email, *input_tel, *input_passeport;
  GtkWidget *combo_jour, *combo_mois, *combo_annee;
  GtkWidget *fenetre;
  passager nouv, ancien;
  int i_jour, i_mois, i_annee;

  fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));

  input_id       = lookup_widget (GTK_WIDGET (button), "ABtextId");
  input_login    = lookup_widget (GTK_WIDGET (button), "ABtextMdp");
  input_nom      = lookup_widget (GTK_WIDGET (button), "ABtextNom");
  input_prenom   = lookup_widget (GTK_WIDGET (button), "ABtextPrenom");
  input_email    = lookup_widget (GTK_WIDGET (button), "ABtextEmail");
  input_tel      = lookup_widget (GTK_WIDGET (button), "ABtextTel");
  input_passeport = lookup_widget (GTK_WIDGET (button), "ABtextPasseport");
  combo_jour     = lookup_widget (GTK_WIDGET (button), "ABcomboJour");
  combo_mois     = lookup_widget (GTK_WIDGET (button), "ABcomboMois");
  combo_annee    = lookup_widget (GTK_WIDGET (button), "ABcomboAnnee");

  /* Lire les nouvelles valeurs */
  memset (&nouv, 0, sizeof nouv);
  g_strlcpy (nouv.id,        gtk_entry_get_text (GTK_ENTRY (input_id)),        sizeof nouv.id);
  g_strlcpy (nouv.login,     gtk_entry_get_text (GTK_ENTRY (input_login)),     sizeof nouv.login);
  g_strlcpy (nouv.nom,       gtk_entry_get_text (GTK_ENTRY (input_nom)),       sizeof nouv.nom);
  g_strlcpy (nouv.prenom,    gtk_entry_get_text (GTK_ENTRY (input_prenom)),    sizeof nouv.prenom);
  g_strlcpy (nouv.email,     gtk_entry_get_text (GTK_ENTRY (input_email)),     sizeof nouv.email);
  g_strlcpy (nouv.telephone, gtk_entry_get_text (GTK_ENTRY (input_tel)),       sizeof nouv.telephone);
  g_strlcpy (nouv.passeport, gtk_entry_get_text (GTK_ENTRY (input_passeport)), sizeof nouv.passeport);

  i_jour  = gtk_combo_box_get_active (GTK_COMBO_BOX (combo_jour));
  i_mois  = gtk_combo_box_get_active (GTK_COMBO_BOX (combo_mois));
  i_annee = gtk_combo_box_get_active (GTK_COMBO_BOX (combo_annee));

  /* Controles de saisie (le login peut rester vide : on garde l'ancien) */
  if (nouv.id[0] == '\0' || a_espace (nouv.id)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Identifiant obligatoire, sans espace.");
    return;
  }
  if (a_espace (nouv.login)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Le login ne doit pas contenir d'espace.");
    return;
  }
  if (!nom_valide (nouv.nom)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Nom invalide (lettres et '-' uniquement).");
    return;
  }
  if (!nom_valide (nouv.prenom)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Prenom invalide (lettres et '-' uniquement).");
    return;
  }
  if (!email_valide (nouv.email)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Email invalide.");
    return;
  }
  if (!telephone_valide (nouv.telephone)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Telephone invalide (8 chiffres).");
    return;
  }
  if (!passeport_valide (nouv.passeport)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Passeport invalide (6 a 20 lettres/chiffres).");
    return;
  }
  if (i_jour < 0 || i_mois < 0 || i_annee < 0) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Veuillez choisir la date de naissance.");
    return;
  }
  nouv.jour  = i_jour + 1;
  nouv.mois  = i_mois + 1;
  nouv.annee = 2026 - i_annee;
  if (!date_valide (nouv.jour, nouv.mois, nouv.annee)) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING, "Date de naissance invalide.");
    return;
  }

  /* L'identifiant sert de cle : le passager doit deja exister */
  ancien = chercher (FICHIER_PASSAGERS, nouv.id);
  if (strcmp (ancien.id, nouv.id) != 0) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "Aucun passager avec cet identifiant.");
    return;
  }

  /* On conserve ce qui ne se modifie pas ici */
  if (nouv.login[0] == '\0')
    strcpy (nouv.login, ancien.login);
  nouv.compte_status = ancien.compte_status;
  strcpy (nouv.motif_blocage, ancien.motif_blocage);
  nouv.points = ancien.points;
  strcpy (nouv.niveau, ancien.niveau);

  /* Unicite en ignorant le passager lui-meme */
  if (!unicite (FICHIER_PASSAGERS, nouv, nouv.id)) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR,
                      "Login, email ou passeport deja utilise par un autre passager.");
    return;
  }

  /* Modification dans le fichier (fonction modifier de passager.c) */
  if (modifier (FICHIER_PASSAGERS, nouv.id, nouv)) {
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Passager modifie avec succes.");
    vider_formulaire (fenetre);
    rafraichir_passagers (fenetre);
  } else {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "La modification a echoue.");
  }
}


void
on_AB_btn_supprimer_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));
  char id[sizeof ((passager *) 0)->id];
  GtkWidget *dlg;
  int rep;
  passager p;

  copier_texte (id, sizeof id, fenetre, "ABtextId");
  if (id[0] == '\0') {
    afficher_message (fenetre, GTK_MESSAGE_WARNING,
                      "Saisissez ou selectionnez le passager a supprimer.");
    return;
  }
  p = chercher (FICHIER_PASSAGERS, id);
  if (strcmp (p.id, id) != 0) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR,
                      "Aucun passager avec cet identifiant.");
    return;
  }

  dlg = gtk_message_dialog_new (GTK_WINDOW (fenetre), GTK_DIALOG_MODAL,
                                GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
                                "Supprimer le passager %s (%s %s) ?",
                                p.id, p.nom, p.prenom);
  rep = gtk_dialog_run (GTK_DIALOG (dlg));
  gtk_widget_destroy (dlg);
  if (rep != GTK_RESPONSE_YES)
    return;

  if (supprimer (FICHIER_PASSAGERS, id)) {
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Passager supprime.");
    vider_formulaire (fenetre);
    rafraichir_passagers (fenetre);
  } else {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "La suppression a echoue.");
  }
}


void
on_AB_entry_recherche_activate         (GtkEntry        *entry,
                                        gpointer         user_data)
{
  rafraichir_passagers (gtk_widget_get_toplevel (GTK_WIDGET (entry)));
}


void
on_AB_btn_rechercher_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{
  rafraichir_passagers (gtk_widget_get_toplevel (GTK_WIDGET (button)));
}


void
on_AB_btn_tout_afficher_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));

  gtk_entry_set_text (GTK_ENTRY (lookup_widget (fenetre, "ABtextRecherche")), "");
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (fenetre, "ABcomboNiveauFiltre")), 0);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (fenetre, "ABcheckBloquesSeulement")), FALSE);
  rafraichir_passagers (fenetre);
}


void
on_AB_combo_niveau_filtre_changed      (GtkComboBox     *combobox,
                                        gpointer         user_data)
{
  rafraichir_passagers (gtk_widget_get_toplevel (GTK_WIDGET (combobox)));
}


void
on_AB_btn_tri_croissant_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));

  if (trier_croissant (FICHIER_PASSAGERS))
    rafraichir_passagers (fenetre);
  else
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Aucun passager a trier.");
}


void
on_AB_btn_tri_decroissant_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));

  if (trier_decroissant (FICHIER_PASSAGERS))
    rafraichir_passagers (fenetre);
  else
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Aucun passager a trier.");
}


void
on_AB_check_bloques_seulement_toggled  (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  rafraichir_passagers (gtk_widget_get_toplevel (GTK_WIDGET (togglebutton)));
}


void
on_AB_treeview_passagers_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (treeview));
  GtkTreePath *chemin = NULL;
  GtkTreeModel *modele;
  GtkTreeIter iter;
  gchar *id = NULL;
  passager p;

  gtk_tree_view_get_cursor (treeview, &chemin, NULL);
  if (chemin == NULL)
    return;

  modele = gtk_tree_view_get_model (treeview);
  if (modele != NULL && gtk_tree_model_get_iter (modele, &iter, chemin)) {
    gtk_tree_model_get (modele, &iter, 0, &id, -1);
    if (id != NULL) {
      p = chercher (FICHIER_PASSAGERS, id);
      if (strcmp (p.id, id) == 0)
        afficher_passager (fenetre, &p);
      g_free (id);
    }
  }
  gtk_tree_path_free (chemin);
}


void
on_AB_btn_ajouter_points_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));
  GtkWidget *spin = lookup_widget (fenetre, "ABspinMontant");
  char id[sizeof ((passager *) 0)->id];
  char msg[100];
  int montant, res;
  passager p;

  copier_texte (id, sizeof id, fenetre, "ABtextId");
  if (id[0] == '\0') {
    afficher_message (fenetre, GTK_MESSAGE_WARNING,
                      "Saisissez ou selectionnez un passager.");
    return;
  }
  p = chercher (FICHIER_PASSAGERS, id);
  if (strcmp (p.id, id) != 0) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR,
                      "Aucun passager avec cet identifiant.");
    return;
  }

  gtk_spin_button_update (GTK_SPIN_BUTTON (spin));
  montant = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (spin));

  res = ajouter_points (FICHIER_PASSAGERS, id, montant);
  if (res == -1) {
    afficher_message (fenetre, GTK_MESSAGE_WARNING,
                      "Montant minimum : 10 DT.");
  } else if (res == 1) {
    snprintf (msg, sizeof msg, "%d point(s) ajoute(s).", montant / 10);
    afficher_message (fenetre, GTK_MESSAGE_INFO, msg);
    p = chercher (FICHIER_PASSAGERS, id);
    afficher_passager (fenetre, &p);
    rafraichir_passagers (fenetre);
  } else {
    afficher_message (fenetre, GTK_MESSAGE_ERROR,
                      "L'ajout de points a echoue.");
  }
}


void
on_AB_btn_appliquer_statut_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *fenetre = gtk_widget_get_toplevel (GTK_WIDGET (button));
  char id[sizeof ((passager *) 0)->id];
  char motif[100];
  int veut_bloquer, res;
  passager p;

  copier_texte (id, sizeof id, fenetre, "ABtextId");
  if (id[0] == '\0') {
    afficher_message (fenetre, GTK_MESSAGE_WARNING,
                      "Saisissez ou selectionnez un passager.");
    return;
  }
  p = chercher (FICHIER_PASSAGERS, id);
  if (strcmp (p.id, id) != 0) {
    afficher_message (fenetre, GTK_MESSAGE_ERROR,
                      "Aucun passager avec cet identifiant.");
    return;
  }

  veut_bloquer = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (lookup_widget (fenetre, "ABradioBloque")));
  copier_texte (motif, sizeof motif, fenetre, "ABtextMotif");

  if (veut_bloquer && p.compte_status == 0) {
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Ce compte est deja bloque.");
    return;
  }
  if (!veut_bloquer && p.compte_status == 1) {
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Ce compte est deja actif.");
    return;
  }
  if (veut_bloquer && motif[0] == '\0') {
    afficher_message (fenetre, GTK_MESSAGE_WARNING,
                      "Le motif du blocage est obligatoire.");
    return;
  }

  /* status_compte() bascule le statut : actif -> bloque, bloque -> actif */
  res = status_compte (FICHIER_PASSAGERS, id, motif);
  if (res == 1) {
    afficher_message (fenetre, GTK_MESSAGE_INFO,
                      veut_bloquer ? "Compte bloque." : "Compte reactive.");
    p = chercher (FICHIER_PASSAGERS, id);
    afficher_passager (fenetre, &p);
    rafraichir_passagers (fenetre);
  } else {
    afficher_message (fenetre, GTK_MESSAGE_ERROR,
                      "Le changement de statut a echoue.");
  }
}


void
on_btn_ajouter_clicked                 (GtkButton       *button,
                                        gpointer         user_data)
{
  avion a;
    int i, ok, choix;
    char txt[100];
    GtkWidget *w = GTK_WIDGET(button);
    GtkWidget *entry_id = lookup_widget(w, "entry_id");
    GtkWidget *entry_modele = lookup_widget(w, "entry_modele");
    GtkWidget *combo_etat = lookup_widget(w, "combo_etat");
    GtkWidget *spin_capacite = lookup_widget(w, "spin_capacite");
    GtkWidget *spin_reservees = lookup_widget(w, "spin_reservees");
    GtkWidget *spin_heures = lookup_widget(w, "spin_heures");
    GtkWidget *spin_rj = lookup_widget(w, "spin_revision_jour");
    GtkWidget *spin_rm = lookup_widget(w, "spin_revision_mois");
    GtkWidget *spin_ra = lookup_widget(w, "spin_revision_annee");
    GtkWidget *spin_ej = lookup_widget(w, "spin_echeance_jour");
    GtkWidget *spin_em = lookup_widget(w, "spin_echeance_mois");
    GtkWidget *spin_ea = lookup_widget(w, "spin_echeance_annee");
    GtkWidget *dialog;
    GtkWidget *lbl_places = lookup_widget(w, "lbl_places_dispo");
    GtkWidget *liste = lookup_widget(w, "tv_avions");

    a.id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_id)));

    strncpy(a.modele, gtk_entry_get_text(GTK_ENTRY(entry_modele)), 49);
    a.modele[49] = '\0';
    for (i = 0; a.modele[i] != '\0'; i++)
        if (a.modele[i] == ' ') a.modele[i] = '_';

    choix = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_etat));
    if (choix == 0) strcpy(a.etat, "operationnelle");
    else if (choix == 1) strcpy(a.etat, "maintenance");
    else if (choix == 2) strcpy(a.etat, "hors_service");
    else a.etat[0] = '\0';

    a.capacite_max = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_capacite));
    a.places_reservees = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_reservees));
    a.heures_vol = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_heures));
    a.derniere_revision.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_rj));
    a.derniere_revision.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_rm));
    a.derniere_revision.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_ra));
    a.prochaine_echeance.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_ej));
    a.prochaine_echeance.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_em));
    a.prochaine_echeance.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_ea));

    ok = ajouter_avion(FICHIER_AVIONS, a);

    if (ok == 1)
    {
        sprintf(txt, "Reservees : %d | Disponibles : %d", a.places_reservees, places_disponibles(a));
        gtk_label_set_text(GTK_LABEL(lbl_places), txt);

        if (statut_avion == 2) afficher_operationnelle(liste, FICHIER_AVIONS, dispo_avion);
        else if (statut_avion == 3) afficher_en_maintenance(liste, FICHIER_AVIONS, dispo_avion);
        else afficher_tous(liste, FICHIER_AVIONS, dispo_avion);
    }

    if (ok == 1)
        dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO,
                 GTK_BUTTONS_OK, "Avion ajoute avec succes");
    else
        dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                 GTK_BUTTONS_OK, "Echec : saisie invalide ou ID deja utilise");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}


void
on_btn_modifier_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{
  avion a;
    int i, ok, choix;
    char txt[100];
    GtkWidget *w = GTK_WIDGET(button);
    GtkWidget *entry_id = lookup_widget(w, "entry_id");
    GtkWidget *entry_modele = lookup_widget(w, "entry_modele");
    GtkWidget *combo_etat = lookup_widget(w, "combo_etat");
    GtkWidget *spin_capacite = lookup_widget(w, "spin_capacite");
    GtkWidget *spin_reservees = lookup_widget(w, "spin_reservees");
    GtkWidget *spin_heures = lookup_widget(w, "spin_heures");
    GtkWidget *spin_rj = lookup_widget(w, "spin_revision_jour");
    GtkWidget *spin_rm = lookup_widget(w, "spin_revision_mois");
    GtkWidget *spin_ra = lookup_widget(w, "spin_revision_annee");
    GtkWidget *spin_ej = lookup_widget(w, "spin_echeance_jour");
    GtkWidget *spin_em = lookup_widget(w, "spin_echeance_mois");
    GtkWidget *spin_ea = lookup_widget(w, "spin_echeance_annee");
    GtkWidget *lbl_places = lookup_widget(w, "lbl_places_dispo");
    GtkWidget *liste = lookup_widget(w, "tv_avions");
    GtkWidget *dialog;

    a.id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_id)));

    strncpy(a.modele, gtk_entry_get_text(GTK_ENTRY(entry_modele)), 49);
    a.modele[49] = '\0';
    for (i = 0; a.modele[i] != '\0'; i++)
        if (a.modele[i] == ' ') a.modele[i] = '_';

    choix = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_etat));
    if (choix == 0) strcpy(a.etat, "operationnelle");
    else if (choix == 1) strcpy(a.etat, "maintenance");
    else if (choix == 2) strcpy(a.etat, "hors_service");
    else a.etat[0] = '\0';

    a.capacite_max = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_capacite));
    a.places_reservees = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_reservees));
    a.heures_vol = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_heures));
    a.derniere_revision.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_rj));
    a.derniere_revision.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_rm));
    a.derniere_revision.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_ra));
    a.prochaine_echeance.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_ej));
    a.prochaine_echeance.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_em));
    a.prochaine_echeance.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_ea));

    ok = modifier_avion(FICHIER_AVIONS, a.id, a);

    if (ok == 1)
    {
        sprintf(txt, "%d", places_disponibles(a));
        gtk_label_set_text(GTK_LABEL(lbl_places), txt);

        if (statut_avion == 2) afficher_operationnelle(liste, FICHIER_AVIONS, dispo_avion);
        else if (statut_avion == 3) afficher_en_maintenance(liste, FICHIER_AVIONS, dispo_avion);
        else afficher_tous(liste, FICHIER_AVIONS, dispo_avion);

        dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO,
                 GTK_BUTTONS_OK, "Avion modifie avec succes");
    }
    else
        dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                 GTK_BUTTONS_OK, "Echec : ID introuvable ou saisie invalide");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}


void
on_btn_supprimer_clicked               (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  GtkWidget *fenetre = gtk_widget_get_toplevel (w);
  int id;

  id = atoi (gtk_entry_get_text (GTK_ENTRY (lookup_widget (w, "entry_id"))));

  if (supprimer_avion (FICHIER_AVIONS, id) == 1) {
    rafraichir_avions (w);
    afficher_message (fenetre, GTK_MESSAGE_INFO, "Avion supprime avec succes");
  } else {
    afficher_message (fenetre, GTK_MESSAGE_ERROR, "Echec : ID introuvable");
  }
}


void
on_btn_vider_clicked                   (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (button);

  gtk_entry_set_text (GTK_ENTRY (lookup_widget (w, "entry_id")), "");
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (w, "entry_modele")), "");
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (w, "combo_etat")), -1);

  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_capacite")), 100);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_reservees")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_heures")), 0);

  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_jour")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_mois")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_annee")), 0);

  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_jour")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_mois")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_annee")), 0);

  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "lbl_places_dispo")), "0");
}


void
on_btn_rechercher_clicked              (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  GtkWidget *liste = lookup_widget (w, "tv_avions");
  const gchar *valeur = gtk_entry_get_text (GTK_ENTRY (lookup_widget (w, "entry_recherche")));
  char critere[20] = "";
  gchar *texte;
  date d;

  d.jour  = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_filtre_jour")));
  d.mois  = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_filtre_mois")));
  d.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (w, "spin_filtre_annee")));

  texte = gtk_combo_box_get_active_text (GTK_COMBO_BOX (lookup_widget (w, "combo_critere")));
  if (critere_depuis_combo (texte, critere) == 0)
    strcpy (critere, "");
  if (texte != NULL)
    g_free (texte);

  rechercher_avions (liste, FICHIER_AVIONS, critere, valeur, d);
}


void
on_btn_reinitialiser_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (button);

  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (w, "combo_critere")), -1);
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (w, "entry_recherche")), "");
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_filtre_jour")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_filtre_mois")), 0);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_filtre_annee")), 0);

  statut_avion = 1;
  dispo_avion  = 0;
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (w, "radio_tous")), TRUE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (w, "check_places_dispo")), FALSE);

  rafraichir_avions (w);
}


void
on_radio_etat_toggled                  (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (togglebutton);

  /* Ce signal arrive aussi pour le radio qu'on vient de quitter : on ne traite
     que celui qui devient actif */
  if (!gtk_toggle_button_get_active (togglebutton))
    return;

  if (w == lookup_widget (w, "radio_operationnel"))
    statut_avion = 2;
  else if (w == lookup_widget (w, "radio_maintenance"))
    statut_avion = 3;
  else
    statut_avion = 1;

  rafraichir_avions (w);
}


void
on_check_places_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (togglebutton);

  dispo_avion = disponible_depuis_check (gtk_toggle_button_get_active (togglebutton));
  rafraichir_avions (w);
}


void
on_tv_avions_cursor_changed            (GtkTreeView     *treeview,
                                        gpointer         user_data)
{
  GtkTreeSelection *selection;
  GtkTreeModel *model;
  GtkTreeIter iter;
  GtkWidget *w = GTK_WIDGET (treeview);
  gint id, capacite, reservees, heures;
  gchar *modele, *etat, *rev, *ech;
  int j, m, an, combo;
  char txt[20];

  selection = gtk_tree_view_get_selection (treeview);
  if (gtk_tree_selection_get_selected (selection, &model, &iter)) {
    /* valeurs de la ligne selectionnee */
    gtk_tree_model_get (model, &iter, 0, &id, 1, &modele, 2, &etat, 3, &capacite,
                        4, &reservees, 5, &heures, 6, &rev, 7, &ech, -1);

    snprintf (txt, sizeof txt, "%d", id);
    gtk_entry_set_text (GTK_ENTRY (lookup_widget (w, "entry_id")), txt);
    gtk_entry_set_text (GTK_ENTRY (lookup_widget (w, "entry_modele")), modele);

    if (strcmp (etat, "operationnelle") == 0)    combo = 0;
    else if (strcmp (etat, "maintenance") == 0)  combo = 1;
    else                                         combo = 2;
    gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (w, "combo_etat")), combo);

    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_capacite")), capacite);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_reservees")), reservees);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_heures")), heures);

    sscanf (rev, "%d/%d/%d", &j, &m, &an);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_jour")), j);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_mois")), m);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_revision_annee")), an);

    sscanf (ech, "%d/%d/%d", &j, &m, &an);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_jour")), j);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_mois")), m);
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (w, "spin_echeance_annee")), an);

    snprintf (txt, sizeof txt, "%d", capacite - reservees);
    gtk_label_set_text (GTK_LABEL (lookup_widget (w, "lbl_places_dispo")), txt);

    g_free (modele);
    g_free (etat);
    g_free (rev);
    g_free (ech);
  }
}


void
on_vol_btn_aff_rapide_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_ajouter_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_modifier_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_supprimer_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_vider_clicked               (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_radio_statut_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_vol_tv_cursor_changed               (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_vol_btn_chercher_avions_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_tv_avions_cursor_changed        (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_vol_btn_verifier_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_affecter_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_calculer_impact_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_vol_btn_annuler_cascade_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_calculer_prix_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_enregistrer_reservation_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_annuler_reservation_clicked  (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_calculer_remboursement_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_confirmer_annulation_clicked (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYnotebookAdmin_switch_page         (GtkNotebook     *notebook,
                                        GtkNotebookPage *page,
                                        guint            page_num,
                                        gpointer         user_data)
{

}


void
on_XYcomboFonctionAdmin_changed        (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYcomboBaseAdmin_changed            (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYspinHeuresAdmin_value_changed     (GtkSpinButton   *spinbutton,
                                        gpointer         user_data)
{

}


void
on_XYradioActifAdmin_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYradioInactifAdmin_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYradioCongeAdmin_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYcheckDisponibleAdmin_toggled      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYboutonAjouterAdmin_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonModifierAdmin_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonSupprimerAdmin_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonReinitialiserAdmin_clicked  (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYcomboCritereAdmin_changed         (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYcheckDispoSeulAdmin_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYboutonRechercherAdmin_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonAfficherToutAdmin_clicked   (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYtreePersonnelAdmin_cursor_changed (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_XYtreePersonnelAdmin_row_activated  (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}


void
on_XYcomboFiltreFonctionAff_changed    (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYboutonFiltrerAff_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonToutAfficherAff_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYtreeAffectationsAdmin_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_XYtreeAffectationsAdmin_row_activated
                                        (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}


void
on_XYboutonAnnulerAffAdmin_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonActualiserAffAdmin_clicked  (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYcomboTypeStat_changed             (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYradioStatTableau_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYradioStatGraphique_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYspinTopStat_value_changed         (GtkSpinButton   *spinbutton,
                                        gpointer         user_data)
{

}


void
on_XYcheckDispoStat_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYboutonCalculerStat_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonReinitialiserStat_clicked   (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonExporterStat_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYtreeStatistiques_cursor_changed   (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_XYtreeStatistiques_row_activated    (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}


gboolean
on_XYdrawingGraphiqueStat_expose_event (GtkWidget       *widget,
                                        GdkEventExpose  *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
on_EQ_bouton_deconnexion_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_AB_btn_enregistrer_passager_clicked (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_volp_btn_choisir_date_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_volp_btn_rechercher_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_volp_btn_reinitialiser_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_volp_tv_cursor_changed              (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_button_rechercher_reservation_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_actualiser_reservations_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_modifier_reservation_clicked (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_annuler_depuis_gestion_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_CD_btn_cal_clicked                  (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_CD_btn_rechercher_p_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_CD_btn_reinitialiser_p_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_CD_tv_avions_p_cursor_changed       (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_XYcomboBasePN_changed               (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYradioContactEmailPN_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYradioContactTelPN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYcheckDisponiblePN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYboutonEnregistrerPN_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonAnnulerProfilPN_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYcomboPostePN_changed              (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYcomboDepartPN_changed             (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYcomboDestPN_changed               (GtkComboBox     *combobox,
                                        gpointer         user_data)
{

}


void
on_XYspinDureeMaxPN_value_changed      (GtkSpinButton   *spinbutton,
                                        gpointer         user_data)
{

}


void
on_XYspinPostesLibresPN_value_changed  (GtkSpinButton   *spinbutton,
                                        gpointer         user_data)
{

}


void
on_XYcheckPosteLibrePN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYboutonRechercherPN_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonReinitialiserPN_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonAutoAffecterPN_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYtreeVolsPN_cursor_changed         (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_XYtreeVolsPN_row_activated          (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}


void
on_XYradioPlanTousPN_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYradioPlanAVenirPN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYradioPlanPassesPN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYcheckConfirmesPN_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_XYboutonFiltrerPlanPN_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonActualiserPlanPN_clicked    (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonSeDesaffecterPN_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYboutonImprimerPN_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_XYtreePlanningPN_cursor_changed     (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_XYtreePlanningPN_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}

