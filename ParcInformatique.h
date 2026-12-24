#pragma once

#include "Equipement.h"

#include <memory>
#include <vector>

class ParcInformatique {
private:
    std::vector<std::unique_ptr<Equipement>> equipements;

public:
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);
    // Pointeurs empruntés, valides jusqu’à la suppression de l’objet ou du parc.
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;
    bool supprimerEquipement(int id);
    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;
    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;
};
