#include "Serveur.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

Serveur::Serveur(
    const std::string& serie, const std::string& marque,
    const std::string& modele, int annee, double prix,
    int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(serie, marque, modele, annee, prix),
      nbCoeurs(nbCoeurs), stockageTo(stockageTo), estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0 || !std::isfinite(stockageTo) || stockageTo <= 0) {
        throw std::invalid_argument("Le nombre de cœurs et le stockage doivent être positifs.");
    }
}

std::string Serveur::getCategorie() const { return "Serveur"; }

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  CPU " << nbCoeurs << " cœurs | Stockage " << stockageTo
              << " To | Virtualisé " << (estVirtualise ? "Oui" : "Non") << '\n';
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return 0.10 * getPrixAchat() + 15.0 * std::max(0, nbCoeurs - 16);
}
