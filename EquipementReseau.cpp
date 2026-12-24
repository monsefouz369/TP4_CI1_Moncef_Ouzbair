#include "EquipementReseau.h"

#include <charconv>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
bool ipv4Valide(const std::string& ip) {
    const char* pos = ip.data();
    const char* fin = pos + ip.size();
    for (int i = 0; i < 4; ++i) {
        unsigned octet = 0;
        const auto resultat = std::from_chars(pos, fin, octet);
        if (resultat.ec != std::errc{} || octet > 255 ||
            (resultat.ptr - pos > 1 && *pos == '0')) {
            return false;
        }
        pos = resultat.ptr;
        if (i < 3) {
            if (pos == fin || *pos != '.') return false;
            ++pos;
        }
    }
    return pos == fin;
}
}

EquipementReseau::EquipementReseau(
    const std::string& serie, const std::string& marque,
    const std::string& modele, int annee, double prix,
    int nbPorts, double debitGbps, const std::string& adresseIP)
    : Equipement(serie, marque, modele, annee, prix),
      nbPorts(nbPorts), debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0 || !std::isfinite(debitGbps) || debitGbps <= 0) {
        throw std::invalid_argument("Le nombre de ports et le débit doivent être positifs.");
    }
    if (!ipv4Valide(adresseIP)) {
        throw std::invalid_argument("Adresse IPv4 invalide.");
    }
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Ports " << nbPorts << " | Débit " << debitGbps
              << " Gbps | IP " << adresseIP << '\n';
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    return 0.07 * getPrixAchat() + (debitGbps >= 10 ? 5.0 * nbPorts : 0.0);
}
