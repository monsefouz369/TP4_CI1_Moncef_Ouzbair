#include "Equipement.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE: return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE: return "Hors service";
    }
    throw std::invalid_argument("État inconnu.");
}

int Equipement::genererId() {
    if (prochainId == std::numeric_limits<int>::max()) {
        throw std::overflow_error("Identifiants épuisés.");
    }
    return prochainId++;
}

void Equipement::verifierTexte(const std::string& texte, const std::string& champ) {
    if (texte.find_first_not_of(" \t\r\n\v\f") == std::string::npos) {
        throw std::invalid_argument(champ + " obligatoire.");
    }
}

Equipement::Equipement(const std::string& serie, const std::string& marque,
                       const std::string& modele, int annee, double prix)
    : id(genererId()), numeroSerie(serie), marque(marque), modele(modele),
      anneeAcquisition(annee), prixAchat(prix), etat(EtatEquipement::EN_SERVICE) {
    verifierTexte(serie, "Numéro de série");
    verifierTexte(marque, "Marque");
    verifierTexte(modele, "Modèle");
    setAnneeAcquisition(annee);
    setPrixAchat(prix);
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(genererId()), numeroSerie(autre.numeroSerie), marque(autre.marque),
      modele(autre.modele), anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat), etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement::~Equipement() { --nbEquipementsActifs; }

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setPrixAchat(double prix) {
    if (!std::isfinite(prix) || prix <= 0) {
        throw std::invalid_argument("Le prix doit être fini et strictement positif.");
    }
    prixAchat = prix;
}

void Equipement::setAnneeAcquisition(int annee) {
    if (annee < 1990) {
        throw std::invalid_argument("L’année doit être supérieure ou égale à 1990.");
    }
    anneeAcquisition = annee;
}

void Equipement::setMarque(const std::string& valeur) {
    verifierTexte(valeur, "Marque");
    marque = valeur;
}

void Equipement::setModele(const std::string& valeur) {
    verifierTexte(valeur, "Modèle");
    modele = valeur;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    // La réforme est définitive, même une nouvelle demande de réforme est rejetée.
    if (etat == EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Un équipement hors service ne peut plus changer d’état.");
    }
    etatToString(nouvelEtat); // Rejette aussi une valeur hors énumération.
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    const auto flags = std::cout.flags();
    const auto precision = std::cout.precision();
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN " << numeroSerie
              << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
              << "  " << etatToString(etat) << std::fixed << std::setprecision(2)
              << " | Achat " << prixAchat << " DH | Maintenance/an "
              << calculerCoutMaintenance() << " DH\n";
    std::cout.flags(flags);
    std::cout.precision(precision);
}
