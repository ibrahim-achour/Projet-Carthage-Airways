/*
 * main.c - affiche uniquement la fenetre administrateur.
 */

#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "interface.h"
#include "support.h"
#include "callbacks.h"

int
main (int argc, char *argv[])
{
  GtkWidget *EQwindowAdmin;

#ifdef ENABLE_NLS
  bindtextdomain (GETTEXT_PACKAGE, PACKAGE_LOCALE_DIR);
  bind_textdomain_codeset (GETTEXT_PACKAGE, "UTF-8");
  textdomain (GETTEXT_PACKAGE);
#endif

  gtk_set_locale ();
  gtk_init (&argc, &argv);

  add_pixmap_directory (PACKAGE_DATA_DIR "/" PACKAGE "/pixmaps");

  EQwindowAdmin = create_EQwindowAdmin ();

  /* Remplissage automatique du formulaire quand l'identifiant existe */
  g_signal_connect (lookup_widget (EQwindowAdmin, "ABtextId"), "changed",
                    G_CALLBACK (on_AB_text_id_changed), NULL);

  /* Tableau des passagers : colonnes puis chargement du fichier */
  init_treeview_passagers (EQwindowAdmin);
  rafraichir_passagers (EQwindowAdmin);

  /* Tableau des avions */
  init_avions (EQwindowAdmin);
  gtk_widget_show (EQwindowAdmin);

  gtk_main ();
  return 0;
}
