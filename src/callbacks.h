#include <gtk/gtk.h>


void
on_EQ_window_destroy                   (GtkObject       *object,
                                        gpointer         user_data);

void
on_EQ_entry_login_mdp_activate         (GtkEntry        *entry,
                                        gpointer         user_data);

void
on_EQ_btn_connexion_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_ajouter_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_modifier_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_supprimer_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_entry_recherche_activate         (GtkEntry        *entry,
                                        gpointer         user_data);

void
on_AB_btn_rechercher_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_tout_afficher_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_combo_niveau_filtre_changed      (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_AB_btn_tri_croissant_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_tri_decroissant_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_check_bloques_seulement_toggled  (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_AB_treeview_passagers_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_AB_btn_ajouter_points_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_appliquer_statut_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_ajouter_clicked                 (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_modifier_clicked                (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_supprimer_clicked               (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_vider_clicked                   (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_rechercher_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_reinitialiser_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_radio_etat_toggled                  (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_check_places_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_tv_avions_cursor_changed            (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_vol_btn_aff_rapide_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_ajouter_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_modifier_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_supprimer_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_vider_clicked               (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_radio_statut_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_vol_tv_cursor_changed               (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_vol_btn_chercher_avions_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_tv_avions_cursor_changed        (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_vol_btn_verifier_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_affecter_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_calculer_impact_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_vol_btn_annuler_cascade_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_calculer_prix_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_enregistrer_reservation_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_annuler_reservation_clicked  (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_calculer_remboursement_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_confirmer_annulation_clicked (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYnotebookAdmin_switch_page         (GtkNotebook     *notebook,
                                        GtkNotebookPage *page,
                                        guint            page_num,
                                        gpointer         user_data);

void
on_XYcomboFonctionAdmin_changed        (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYcomboBaseAdmin_changed            (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYspinHeuresAdmin_value_changed     (GtkSpinButton   *spinbutton,
                                        gpointer         user_data);

void
on_XYradioActifAdmin_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYradioInactifAdmin_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYradioCongeAdmin_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYcheckDisponibleAdmin_toggled      (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYboutonAjouterAdmin_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonModifierAdmin_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonSupprimerAdmin_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonReinitialiserAdmin_clicked  (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYcomboCritereAdmin_changed         (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYcheckDispoSeulAdmin_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYboutonRechercherAdmin_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonAfficherToutAdmin_clicked   (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYtreePersonnelAdmin_cursor_changed (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_XYtreePersonnelAdmin_row_activated  (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_XYcomboFiltreFonctionAff_changed    (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYboutonFiltrerAff_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonToutAfficherAff_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYtreeAffectationsAdmin_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_XYtreeAffectationsAdmin_row_activated
                                        (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_XYboutonAnnulerAffAdmin_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonActualiserAffAdmin_clicked  (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYcomboTypeStat_changed             (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYradioStatTableau_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYradioStatGraphique_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYspinTopStat_value_changed         (GtkSpinButton   *spinbutton,
                                        gpointer         user_data);

void
on_XYcheckDispoStat_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYboutonCalculerStat_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonReinitialiserStat_clicked   (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonExporterStat_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYtreeStatistiques_cursor_changed   (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_XYtreeStatistiques_row_activated    (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

gboolean
on_XYdrawingGraphiqueStat_expose_event (GtkWidget       *widget,
                                        GdkEventExpose  *event,
                                        gpointer         user_data);

void
on_EQ_bouton_deconnexion_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_AB_btn_enregistrer_passager_clicked (GtkButton       *button,
                                        gpointer         user_data);

void
on_volp_btn_choisir_date_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_volp_btn_rechercher_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_volp_btn_reinitialiser_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_volp_tv_cursor_changed              (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_button_rechercher_reservation_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_actualiser_reservations_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_modifier_reservation_clicked (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_annuler_depuis_gestion_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_CD_btn_cal_clicked                  (GtkButton       *button,
                                        gpointer         user_data);

void
on_CD_btn_rechercher_p_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_CD_btn_reinitialiser_p_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_CD_tv_avions_p_cursor_changed       (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_XYcomboBasePN_changed               (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYradioContactEmailPN_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYradioContactTelPN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYcheckDisponiblePN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYboutonEnregistrerPN_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonAnnulerProfilPN_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYcomboPostePN_changed              (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYcomboDepartPN_changed             (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYcomboDestPN_changed               (GtkComboBox     *combobox,
                                        gpointer         user_data);

void
on_XYspinDureeMaxPN_value_changed      (GtkSpinButton   *spinbutton,
                                        gpointer         user_data);

void
on_XYspinPostesLibresPN_value_changed  (GtkSpinButton   *spinbutton,
                                        gpointer         user_data);

void
on_XYcheckPosteLibrePN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYboutonRechercherPN_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonReinitialiserPN_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonAutoAffecterPN_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYtreeVolsPN_cursor_changed         (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_XYtreeVolsPN_row_activated          (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_XYradioPlanTousPN_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYradioPlanAVenirPN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYradioPlanPassesPN_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYcheckConfirmesPN_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_XYboutonFiltrerPlanPN_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonActualiserPlanPN_clicked    (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonSeDesaffecterPN_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYboutonImprimerPN_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_XYtreePlanningPN_cursor_changed     (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_XYtreePlanningPN_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_AB_text_id_changed                  (GtkEditable     *editable,
                                        gpointer         user_data);

void
init_treeview_passagers                (GtkWidget       *fenetre);

void
rafraichir_passagers                   (GtkWidget       *fenetre);

void
init_avions                            (GtkWidget       *fenetre);
