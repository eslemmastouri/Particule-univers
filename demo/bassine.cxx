#include "univers.hxx"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <utility>

std::vector<Particule> creerBassine(int nombre, double Lx, double sigma, double masse) {
    std::vector<Particule> particules;
    particules.reserve(nombre);

    const double distance = std::pow(2.0, 1.0 / 6.0) * sigma;
    const int nombreParLigne = static_cast<int>(std::floor(Lx / distance));
    int id = 0;

    for (int ligne = 0; particules.size() < static_cast<std::size_t>(nombre); ++ligne) {
        const int restant = nombre - static_cast<int>(particules.size());
        const int nombreSurLigne = std::min(nombreParLigne, restant);
        const double xInitial = (Lx - (nombreSurLigne - 1) * distance) / 2.0;
        const double y = distance + ligne * distance;

        for (int colonne = 0; colonne < nombreSurLigne; ++colonne) {
            const Vector3D position{xInitial + colonne * distance, y, 0.0};
            particules.emplace_back(masse, id++, 0, position, Vector3D{0.0, 0.0, 0.0}, Vector3D{0.0, 0.0, 0.0});
        }
    }

    return particules;
}

struct CandidatGoutte {
    Vector3D position;
    double rayon2;
};

std::vector<Particule> creerGoutte(int nombre, int premierId, double centreX, double centreY, double sigma, double masse) {
    std::vector<CandidatGoutte> candidats;
    const double distance = std::pow(2.0, 1.0 / 6.0) * sigma;
    const int demiLargeur = 20;

    candidats.reserve(static_cast<std::size_t>((2 * demiLargeur + 1) * (2 * demiLargeur + 1)));

    for (int j = -demiLargeur; j <= demiLargeur; ++j) {
        for (int i = -demiLargeur; i <= demiLargeur; ++i) {
            const double dx = i * distance;
            const double dy = j * distance;
            candidats.push_back({{centreX + dx, centreY + dy, 0.0}, dx * dx + dy * dy});
        }
    }

    std::sort(candidats.begin(), candidats.end(), [](const CandidatGoutte& a, const CandidatGoutte& b) { return a.rayon2 < b.rayon2; });

    std::vector<Particule> goutte;
    goutte.reserve(nombre);

    for (int i = 0; i < nombre; ++i) {
        goutte.emplace_back(masse, premierId + i, 1, candidats[i].position, Vector3D{0.0, 0.0, 0.0}, Vector3D{0.0, 0.0, 0.0});
    }

    return goutte;
}

std::string nomVTK(int pas) {
    std::ostringstream nom;
    nom << "resultats_bassine/bassine_" << std::setfill('0') << std::setw(6) << pas << ".vtu";
    return nom.str();
}
std::string nomVTKCollision(int pas) {
    std::ostringstream nom;
    nom << "resultats_collision/collision_" << std::setfill('0') << std::setw(6) << pas << ".vtu";
    return nom.str();
}

int main() {
    const double L1 = 250.0;
    const double L2 = 180.0;
    const double epsilon = 1.0;
    const double sigma = 1.0;
    const double masse = 1.0;
    const double gravite = -12.0;
    const double rCut = 2.5 * sigma;
    const double dt = 0.0005;
    const double t1 = 15.0;
    const int N1 = 395;
    const int N2 = 17227;
    const int frequenceControle = 1000;
    const int nombrePas = static_cast<int>(std::llround(t1 / dt));
    const double energieCible = 0.005 * (N1 + N2);
    const double t3 = 29.5;
    const int frequenceVTKCollision = 200;
    const int nombrePasCollision = static_cast<int>(std::llround((t3 - t1) / dt));

    //Phase 1: Simulation sans goutte

    std::vector<Particule> particules = creerBassine(N2, L1, sigma, masse);
    Univers univers(2, std::move(particules), {L1, L2}, rCut, epsilon, sigma);

    univers.setConditionsLimites(0, ConditionLimite::ReflexionPotentielle, ConditionLimite::ReflexionPotentielle);
    univers.setConditionsLimites(1, ConditionLimite::ReflexionPotentielle, ConditionLimite::ReflexionPotentielle);
    univers.setGravite(gravite);

    std::filesystem::create_directories("resultats_bassine");
    univers.sauvegarderVTK(nomVTK(0));

    for (int pas = 1; pas <= nombrePas; ++pas) {
        univers.evoluer(dt);

        if (pas % frequenceControle == 0) {
            const double energieAvant = univers.energieCinetique();
            univers.imposerEnergieCinetique(energieCible);
            univers.sauvegarderVTK(nomVTK(pas));
            std::cout << "Iteration " << pas << "/" << nombrePas << " | t = " << pas * dt << " | Ec avant = " << energieAvant << " | Ec apres = " << univers.energieCinetique() << '\n';

        }
    }

    std::cout << "Simulation de la bassine terminee a t = " << t1 << '\n';
    //Phase 2: ajout de la goutte

    std::vector<Particule> toutesParticules = univers.getParticules();
    std::vector<Particule> goutte = creerGoutte(N1, N2, L1 / 2.0, 135.0, sigma, masse);

    toutesParticules.insert(toutesParticules.end(), goutte.begin(), goutte.end());
    univers.setParticules(std::move(toutesParticules));

    std::cout << "Nombre de particules apres ajout de la goutte : " << univers.getNbrParticules() << '\n';
    //Phase 3: simulation avec la goutte

    std::filesystem::create_directories("resultats_collision");
    univers.sauvegarderVTK(nomVTKCollision(0));

    for (int pas = 1; pas <= nombrePasCollision; ++pas) {
        univers.evoluer(dt);

        if (pas % frequenceVTKCollision == 0 || pas == nombrePasCollision) {
            univers.sauvegarderVTK(nomVTKCollision(pas));
            const double temps = t1 + pas * dt;
            std::cout << "Collision : " << pas << "/" << nombrePasCollision << " | t = " << temps << " | Ec = " << univers.energieCinetique() << '\n';
        }
    }

    std::cout << "Simulation terminee a t = " << t3 << '\n';
    return 0;
}