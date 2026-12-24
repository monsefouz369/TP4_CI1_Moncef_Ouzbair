#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {
using Etat = EtatEquipement;

void chargerExemples(ParcInformatique& parc) {
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu 24.04 LTS", 64));
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "LEN-002", "Lenovo", "ThinkPad E14", 2025, 9000, "Windows 11 Pro", 32, "Sara Amrani"));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-104", "HPE", "ProLiant DL380", 2023, 65000, 32, 8, true));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "DELL-305", "Dell", "PowerEdge R350", 2022, 30000, 8, 4, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "CSCO-09", "Cisco", "Catalyst 9300", 2022, 22000, 48, 10, "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "ARU-024", "Aruba", "Instant On 1930", 2025, 4000, 24, 1, "192.168.10.2"));
}

void bilan(const ParcInformatique& parc) {
    std::ostringstream sortie;
    sortie << std::fixed << std::setprecision(2)
           << "Acquisition totale      " << parc.calculerCoutTotalAcquisition() << " DH\n"
           << "Maintenance annuelle    " << parc.calculerCoutTotalMaintenance() << " DH\n"
           << "Équipements en mémoire  " << Equipement::getNbEquipementsActifs() << '\n';
    std::cout << sortie.str();
}

Equipement& trouver(const ParcInformatique& parc, int id) {
    auto* e = parc.rechercherParId(id);
    if (!e) throw std::invalid_argument("Identifiant introuvable.");
    return *e;
}

PosteTravail& trouverPoste(const ParcInformatique& parc, int id) {
    auto* poste = dynamic_cast<PosteTravail*>(&trouver(parc, id));
    if (!poste) throw std::invalid_argument("Ce matériel n’est pas un poste de travail.");
    return *poste;
}

// Les contrôles restent actifs même avec une compilation qui définit NDEBUG.
int controles = 0;

void verifier(bool condition, const std::string& test) {
    if (!condition) throw std::runtime_error("Échec du contrôle : " + test);
    ++controles;
    std::cout << "[OK] " << test << '\n';
}

template<class Erreur, class Action>
void verifierRejet(const std::string& test, Action action) {
    try {
        action();
    } catch (const Erreur&) {
        verifier(true, test);
        return;
    }
    verifier(false, test);
}

bool proche(double mesure, double attendu) {
    return std::abs(mesure - attendu) < 1e-6;
}

void testerParc() {
    ParcInformatique parc;
    chargerExemples(parc);
    verifier(Equipement::getNbEquipementsActifs() == 6, "Six équipements enregistrés");
    auto& poste = trouverPoste(parc, 1);
    verifier(poste.getUtilisateur() == "Non affecte" && poste.getEtat() == Etat::EN_SERVICE,
             "Recherche par ID et valeurs par défaut");
    verifier(!parc.ajouterEquipement(std::make_unique<PosteTravail>(poste)),
             "Doublon de série DELL-001 refusé");
    verifier(Equipement::getNbEquipementsActifs() == 6, "Copie refusée détruite");
    verifier(parc.rechercherParNumeroSerie("DELL-001") == &poste, "Recherche par série");
    verifier(!parc.rechercherParId(999) && !parc.rechercherParNumeroSerie("INCONNU"),
             "Recherches sans résultat");
    poste.affecterUtilisateur("Yasmine El Idrissi");
    verifier(poste.getUtilisateur() == "Yasmine El Idrissi", "Affectation du poste 1");
    auto& serveur = trouver(parc, 3);
    serveur.changerEtat(Etat::EN_MAINTENANCE);
    verifier(serveur.getEtat() == Etat::EN_MAINTENANCE, "Serveur 3 en maintenance");

    const double couts[] = {725, 450, 6740, 3000, 1780, 280};
    for (int id = 1; id <= 6; ++id) {
        verifier(proche(trouver(parc, id).calculerCoutMaintenance(), couts[id - 1]),
                 "Tarif ID " + std::to_string(id) + " = " +
                 std::to_string(static_cast<int>(couts[id - 1])) + " DH");
    }
    verifier(proche(parc.calculerCoutTotalMaintenance(), 12975), "Total avant réforme");
    auto& reseau = trouver(parc, 5);
    reseau.changerEtat(Etat::HORS_SERVICE);
    verifier(reseau.calculerCoutMaintenance() == 0, "Réseau 5 réformé, coût nul");
    parc.afficherInventaire();
    parc.afficherParEtat(Etat::EN_SERVICE);
    std::cout << "\n=== Avant suppression ===\n";
    bilan(parc);
    verifier(proche(parc.calculerCoutTotalAcquisition(), 144000) &&
             proche(parc.calculerCoutTotalMaintenance(), 11195), "Totaux après réforme");
    verifier(parc.supprimerEquipement(2), "Suppression du poste 2");
    verifier(!parc.supprimerEquipement(2) && !parc.rechercherParNumeroSerie("LEN-002"),
             "Aucune trace du poste supprimé");
    std::cout << "\n=== Après suppression ===\n";
    bilan(parc);
    verifier(Equipement::getNbEquipementsActifs() == 5 &&
             proche(parc.calculerCoutTotalAcquisition(), 135000) &&
             proche(parc.calculerCoutTotalMaintenance(), 10745), "Statistiques actualisées");
}

void testerCycle() {
    std::cout << "\n=== Cycle de vie ===\n";
    std::cout << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    verifier(Equipement::getNbEquipementsActifs() == 0, "Destruction du parc");
    {
        PosteTravail poste("P1", "Dell", "OptiPlex", 2021, 1000, "Linux", 33);
        poste.changerEtat(Etat::EN_MAINTENANCE);
        PosteTravail copie(poste);
        std::unique_ptr<Equipement> serveur =
            std::make_unique<Serveur>("S1", "Dell", "R550", 2024, 1000, 16, 1, true);
        std::cout << "Dans le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
        poste.afficherInfos();
        copie.afficherInfos();
        serveur->afficherInfos();
        verifier(Equipement::getNbEquipementsActifs() == 3 &&
                 poste.getId() != copie.getId() && poste.getNumeroSerie() == copie.getNumeroSerie()
                 && copie.getEtat() == Etat::EN_MAINTENANCE, "Copie indépendante avec nouvel ID");
        verifier(proche(serveur->calculerCoutMaintenance(), 100) &&
                 proche(poste.calculerCoutMaintenance(), 75), "Seuils de 16 cœurs et 33 Go");
        copie.changerEtat(Etat::EN_SERVICE);
        verifier(poste.getEtat() == Etat::EN_MAINTENANCE && copie.getEtat() == Etat::EN_SERVICE,
                 "Retour en service de la copie seule");
        poste.changerEtat(Etat::HORS_SERVICE);
        serveur->changerEtat(Etat::HORS_SERVICE);
        verifier(poste.calculerCoutMaintenance() == 0 && serveur->calculerCoutMaintenance() == 0,
                 "Poste et serveur réformés sans frais");
        for (Etat etat : {Etat::EN_SERVICE, Etat::EN_MAINTENANCE, Etat::HORS_SERVICE}) {
            verifierRejet<std::logic_error>("Réforme définitive, état refusé : " + etatToString(etat),
                                           [&] { poste.changerEtat(etat); });
        }
    }
    std::cout << "Après le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    verifier(Equipement::getNbEquipementsActifs() == 0, "Compteur revenu à zéro");
}

void testerValidations() {
    std::cout << "\n=== Contrôles de validité ===\n";
    using Erreur = std::invalid_argument;
    ParcInformatique vide;
    verifierRejet<Erreur>("Pointeur vide", [&] { vide.ajouterEquipement(nullptr); });
    verifier(vide.calculerCoutTotalAcquisition() == 0 && vide.calculerCoutTotalMaintenance() == 0,
             "Parc vide");
    PosteTravail p("X", "HP", "Z2", 1990, 500, "Linux", 16);
    verifierRejet<Erreur>("Série vide", [] { Serveur s("", "HP", "X", 2024, 500, 1, 1, true); });
    verifierRejet<Erreur>("Prix nul", [&] { p.setPrixAchat(0); });
    verifierRejet<Erreur>("Prix négatif", [&] { p.setPrixAchat(-5); });
    verifierRejet<Erreur>("Année avant 1990", [&] { p.setAnneeAcquisition(1989); });
    verifierRejet<Erreur>("Marque vide", [&] { p.setMarque(" "); });
    verifierRejet<Erreur>("Modèle vide", [&] { p.setModele(""); });
    verifierRejet<Erreur>("Utilisateur vide", [&] { p.affecterUtilisateur(" "); });
    verifier(p.getPrixAchat() == 500 && p.getAnneeAcquisition() == 1990 &&
             p.getMarque() == "HP" && p.getModele() == "Z2", "Données préservées après refus");
    p.setMarque("Dell");
    p.setModele("Precision");
    p.setAnneeAcquisition(2024);
    p.setPrixAchat(10000);
    verifier(p.getMarque() == "Dell" && p.getModele() == "Precision" &&
             p.getAnneeAcquisition() == 2024 && proche(p.calculerCoutMaintenance(), 500),
             "Mises à jour valides");
    verifierRejet<Erreur>("RAM nulle", [] { PosteTravail x("X", "HP", "Z", 2020, 1, "Linux", 0); });
    verifierRejet<Erreur>("OS vide", [] { PosteTravail x("X", "HP", "Z", 2020, 1, "", 8); });
    verifierRejet<Erreur>("CPU nul", [] { Serveur x("X", "HP", "S", 2020, 1, 0, 1, false); });
    verifierRejet<Erreur>("Stockage nul", [] { Serveur x("X", "HP", "S", 2020, 1, 8, 0, true); });
    verifierRejet<Erreur>("Ports nuls", [] {
        EquipementReseau x("X", "HP", "R", 2020, 1, 0, 10, "10.0.0.1");
    });
    verifierRejet<Erreur>("Débit nul", [] {
        EquipementReseau x("X", "HP", "R", 2020, 1, 8, 0, "10.0.0.1");
    });
    verifierRejet<Erreur>("IPv4 incorrecte", [] {
        EquipementReseau x("X", "HP", "R", 2020, 1, 8, 10, "10.0.0.256");
    });
    verifier(Equipement::getNbEquipementsActifs() == 1, "Compteur après échecs de construction");
}

struct FinSaisie {};

std::string lireTexte(const std::string& invite) {
    std::cout << invite << " > ";
    std::string valeur;
    if (!std::getline(std::cin, valeur)) throw FinSaisie{};
    auto debut = valeur.find_first_not_of(" \t\r");
    if (debut == std::string::npos) throw std::invalid_argument("Saisie vide.");
    return valeur.substr(debut, valeur.find_last_not_of(" \t\r") - debut + 1);
}

template<class T = int>
T lireNombre(const std::string& invite) {
    auto texte = lireTexte(invite);
    std::replace(texte.begin(), texte.end(), ',', '.');
    std::istringstream entree(texte);
    T valeur{};
    char reste;
    if (!(entree >> valeur) || (entree >> reste)) {
        throw std::invalid_argument("Valeur numérique incorrecte.");
    }
    return valeur;
}

int choisir(const std::string& invite, int maximum) {
    int choix = lireNombre(invite);
    if (choix < 1 || choix > maximum) throw std::invalid_argument("Choix inconnu.");
    return choix;
}

Etat lireEtat() {
    switch (choisir("1 En service | 2 En maintenance | 3 Hors service", 3)) {
        case 1: return Etat::EN_SERVICE;
        case 2: return Etat::EN_MAINTENANCE;
        default: return Etat::HORS_SERVICE;
    }
}

void ajouter(ParcInformatique& parc) {
    int type = choisir("1 Poste | 2 Serveur | 3 Réseau", 3);
    auto sn = lireTexte("Numéro de série");
    if (parc.rechercherParNumeroSerie(sn)) {
        throw std::invalid_argument("Numéro de série déjà enregistré.");
    }
    auto marque = lireTexte("Marque");
    auto modele = lireTexte("Modèle");
    int annee = lireNombre("Année d’acquisition");
    double prix = lireNombre<double>("Prix en DH");
    std::unique_ptr<Equipement> nouveau;
    if (type == 1) {
        auto os = lireTexte("Système d’exploitation");
        int ram = lireNombre("RAM en Go");
        nouveau = std::make_unique<PosteTravail>(sn, marque, modele, annee, prix, os, ram);
    } else if (type == 2) {
        int cpu = lireNombre("Nombre de cœurs");
        double stockage = lireNombre<double>("Stockage en To");
        bool virtuel = choisir("Virtualisé ? 1 Oui | 2 Non", 2) == 1;
        nouveau = std::make_unique<Serveur>(sn, marque, modele, annee, prix, cpu, stockage, virtuel);
    } else {
        int ports = lireNombre("Nombre de ports");
        double debit = lireNombre<double>("Débit en Gbps");
        auto ip = lireTexte("Adresse IPv4");
        nouveau = std::make_unique<EquipementReseau>(sn, marque, modele, annee, prix, ports, debit, ip);
    }
    int id = nouveau->getId();
    if (parc.ajouterEquipement(std::move(nouveau))) {
        std::cout << "Ajout effectué, ID " << id << '\n';
    }
}

void menu() {
    ParcInformatique parc;
    chargerExemples(parc);
    std::cout << "Six équipements chargés. Les modifications restent en mémoire.\n";
    for (;;) {
        try {
            std::cout << "\n=== Gestion du parc informatique ===\n"
                      << "1  Inventaire          2  Filtrer par état\n"
                      << "3  Recherche par ID    4  Recherche par série\n"
                      << "5  Ajouter             6  Affecter un utilisateur\n"
                      << "7  Changer l’état      8  Bilan financier\n"
                      << "9  Supprimer           0  Quitter\n";
            switch (lireNombre("Votre choix")) {
                case 0: return;
                case 1: parc.afficherInventaire(); break;
                case 2: parc.afficherParEtat(lireEtat()); break;
                case 3: trouver(parc, lireNombre("ID")).afficherInfos(); break;
                case 4: {
                    auto* e = parc.rechercherParNumeroSerie(lireTexte("Numéro de série"));
                    if (e) e->afficherInfos();
                    else std::cout << "Série introuvable.\n";
                    break;
                }
                case 5: ajouter(parc); break;
                case 6: {
                    auto& poste = trouverPoste(parc, lireNombre("ID du poste"));
                    poste.affecterUtilisateur(lireTexte("Nom complet"));
                    poste.afficherInfos();
                    break;
                }
                case 7: {
                    auto& e = trouver(parc, lireNombre("ID"));
                    Etat etat = lireEtat();
                    if (etat == Etat::HORS_SERVICE &&
                        choisir("Réforme définitive. 1 Confirmer | 2 Annuler", 2) != 1) break;
                    e.changerEtat(etat);
                    e.afficherInfos();
                    break;
                }
                case 8: bilan(parc); break;
                case 9: {
                    int id = lireNombre("ID à supprimer");
                    trouver(parc, id).afficherInfos();
                    if (choisir("1 Supprimer | 2 Annuler", 2) == 1 && parc.supprimerEquipement(id)) {
                        std::cout << "Suppression effectuée.\n";
                    }
                    break;
                }
                default: std::cout << "Option inconnue.\n";
            }
        } catch (const FinSaisie&) {
            return;
        } catch (const std::logic_error& erreur) {
            std::cout << "Opération refusée. " << erreur.what() << '\n';
        }
    }
}
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    const auto sortie = GetConsoleOutputCP();
    const auto entree = GetConsoleCP();
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    int resultat = 0;
    try {
        if (argc == 1) {
            menu();
        } else if (argc == 2 && std::string(argv[1]) == "--test") {
            testerParc();
            testerCycle();
            testerValidations();
            verifier(Equipement::getNbEquipementsActifs() == 0, "Aucun équipement restant");
            std::cout << "\nRésultat : " << controles << " contrôles réussis.\n";
        } else {
            std::cerr << "Utilisation : gestion_parc [--test]\n";
            resultat = 2;
        }
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        resultat = 1;
    }
#ifdef _WIN32
    if (entree) SetConsoleCP(entree);
    if (sortie) SetConsoleOutputCP(sortie);
#endif
    return resultat;
}
