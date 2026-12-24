#include "ParcInformatique.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement) throw std::invalid_argument("Équipement absent.");
    if (rechercherParNumeroSerie(equipement->getNumeroSerie())) return false;
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& e : equipements) {
        if (e->getId() == id) return e.get();
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& e : equipements) {
        if (e->getNumeroSerie() == sn) return e.get();
    }
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    auto it = std::find_if(equipements.begin(), equipements.end(),
                           [id](const auto& e) { return e->getId() == id; });
    if (it == equipements.end()) return false;
    equipements.erase(it);
    return true;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "\n=== Inventaire complet ===\n";
    if (equipements.empty()) std::cout << "Le parc est vide.\n";
    for (const auto& e : equipements) e->afficherInfos();
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "\n=== Filtre | " << etatToString(etat) << " ===\n";
    bool trouve = false;
    for (const auto& e : equipements) {
        if (e->getEtat() == etat) {
            e->afficherInfos();
            trouve = true;
        }
    }
    if (!trouve) std::cout << "Aucun équipement dans cet état.\n";
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0;
    for (const auto& e : equipements) total += e->getPrixAchat();
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0;
    for (const auto& e : equipements) total += e->calculerCoutMaintenance();
    return total;
}
