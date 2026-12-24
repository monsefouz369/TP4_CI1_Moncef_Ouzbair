#pragma once

#include <string>

enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };
std::string etatToString(EtatEquipement etat);

class Equipement {
private:
    static int prochainId;
    static int nbEquipementsActifs;
    static int genererId();

    const int id;
    const std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

protected:
    Equipement(const std::string& serie, const std::string& marque, const std::string& modele,
               int annee, double prix);
    Equipement(const Equipement& autre);
    static void verifierTexte(const std::string& texte, const std::string& champ);

public:
    virtual ~Equipement();
    Equipement& operator=(const Equipement&) = delete;

    static int getNbEquipementsActifs();
    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    void setPrixAchat(double prix);
    void setAnneeAcquisition(int annee);
    void setMarque(const std::string& valeur);
    void setModele(const std::string& valeur);
    void changerEtat(EtatEquipement nouvelEtat);

    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;
};
