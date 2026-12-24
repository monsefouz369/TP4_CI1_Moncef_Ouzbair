#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(
    const std::string& serie, const std::string& marque,
    const std::string& modele, int annee, double prix,
    const std::string& os, int ramGo, const std::string& utilisateur)
    : Equipement(serie, marque, modele, annee, prix),
      os(os), ramGo(ramGo), utilisateur(utilisateur) {
    verifierTexte(os, "Système d’exploitation");
    verifierTexte(utilisateur, "Utilisateur");
    if (ramGo <= 0) {
        throw std::invalid_argument("La RAM doit être positive.");
    }
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    verifierTexte(nom, "Utilisateur");
    utilisateur = nom;
}

const std::string& PosteTravail::getUtilisateur() const { return utilisateur; }

std::string PosteTravail::getCategorie() const { return "Poste de travail"; }

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  OS " << os << " | RAM " << ramGo << " Go | Utilisateur " << utilisateur << '\n';
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return 0.05 * getPrixAchat() + (ramGo > 32 ? 25.0 : 0.0);
}
