#include "particules.hxx"
#include "univers.hxx"
#include <vector>
#include <utility>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <cstddef>
using namespace std;


Univers::Univers(int dimension, std::vector<Particule> prt, std::vector<double> longueurs, double rCut, double epsilon, double sigma): dimension(dimension), particules(prt), longueurs(std::move(longueurs)),rCut(rCut),epsilon(epsilon),sigma(sigma){
    if (dimension < 1 || dimension > 3) {
        throw std::invalid_argument("La dimension doit etre 1, 2 ou 3.");
    }

    if (this->longueurs.size() !=static_cast<std::size_t>(dimension)) {
        throw std::invalid_argument("Le nombre de longueurs doit correspondre a la dimension.");
    }

    for (double L : this->longueurs) {
        if (!std::isfinite(L) || L <= 0.0) {
            throw std::invalid_argument("Les longueurs doivent etre positives.");
        }
    }

    if (!std::isfinite(rCut) || rCut <= 0.0) {
        throw std::invalid_argument("Le rayon de coupure doit etre positif et fini.");
    }
    if (!std::isfinite(epsilon) || epsilon <= 0.0) {
        throw std::invalid_argument("Epsilon doit etre strictement positif et fini.");
    }

    if (!std::isfinite(sigma) || sigma <= 0.0) {
        throw std::invalid_argument("Sigma doit etre strictement positif et fini.");
    }

    conditionsInferieures.assign(dimension,ConditionLimite::Reflexion);
    conditionsSuperieures.assign(dimension,ConditionLimite::Reflexion);

    initialiserCellules();
    forcesInteraction();
}

void Univers::initialiserCellules() {

    std::size_t total = 1;

    std::vector<int> n(3,1);

    for (int d = 0; d < dimension; ++d) {
        n[d] = getNombreCellules(d);

        if (n[d] < 1)
            throw std::invalid_argument("Nombre de cellules invalide");

        total *= static_cast<std::size_t>(n[d]);
    }

    cellules.resize(total);

    // Construction des voisinages
    for (int k = 0; k < (dimension == 3 ? n[2] : 1); ++k) {
        for (int j = 0; j < (dimension >= 2 ? n[1] : 1); ++j) {
            for (int i = 0; i < n[0]; ++i) {

                int indice = i + n[0] * j + n[0] * n[1] * k;

                for (int dz = (dimension == 3 ? -1 : 0);
                     dz <= (dimension == 3 ? 1 : 0); ++dz) {

                    for (int dy = (dimension >= 2 ? -1 : 0);
                         dy <= (dimension >= 2 ? 1 : 0); ++dy) {

                        for (int dx = -1; dx <= 1; ++dx) {

                            int x = i + dx;
                            int y = j + dy;
                            int z = k + dz;

                            if (x < 0 || x >= n[0]) continue;
                            if (y < 0 || y >= n[1]) continue;
                            if (z < 0 || z >= n[2]) continue;

                            int voisin = x + n[0] * y
                                           + n[0] * n[1] * z;

                            cellules[indice].ajouterVoisine(voisin);
                        }
                    }
                }
            }
        }
    }

    mettreAJourCellules();
}

void Univers::mettreAJourCellules() {

    // Vider uniquement les cellules precedemment occupees
    for (std::size_t indice : cellulesOccupees) {
        cellules[indice].viderParticules();
    }

    cellulesOccupees.clear();

    // Reaffecter les particules
    for (std::size_t i = 0; i < particules.size(); ++i) {

        std::size_t indice =
            indiceCellule(particules[i].getPosition());

        // Enregistrer la cellule lors de sa premiere occupation
        if (cellules[indice].getParticules().empty()) {
            cellulesOccupees.push_back(indice);
        }

        cellules[indice].ajouterParticule(i);
    }
}

std::size_t Univers::indiceCellule(const Vector3D& p) const {

    int n[3] = {1, 1, 1};
    int coord[3] = {0, 0, 0};

    double position[3] = {p.x, p.y, p.z};

    for (int d = 0; d < dimension; ++d) {

        n[d] = getNombreCellules(d);

        double largeur = longueurs[d] / n[d];

        coord[d] = static_cast<int>(position[d] / largeur);

        // Gestion de la frontière supérieure
        if (position[d] < 0.0 || position[d] > longueurs[d]) {
        throw std::out_of_range(
            "Particule en dehors du domaine."
        );
    }

    coord[d] = std::min(static_cast<int>(position[d] / largeur),n[d] - 1);
    }

    return coord[0] + n[0] * coord[1]
         + n[0] * n[1] * coord[2];
}

int Univers::getDimension() const {
    return dimension;
}
int Univers::getNbrParticules() const {
    return particules.size();
}
const std::vector<Cellule>& Univers::getCellules() const {
    return cellules;
}
int Univers::getNombreCellules(int d) const {

    if (d < 0 || d >= dimension) {
        throw std::out_of_range("Dimension invalide");
    }

    return std::max(1,static_cast<int>(std::floor(longueurs[d] / rCut)));
}

const std::vector<Particule>& Univers::getParticules() const {
    return particules;
};

void Univers::setDimension(int dim) {
    if (dim < 1 || dim > 3) {
        throw std::invalid_argument(
            "La dimension doit etre 1, 2 ou 3."
        );
    }
    dimension = dim;
}

void Univers::setParticules(std::vector<Particule> prt) {
    particules = std::move(prt); //transférer les ressources de prt 

    mettreAJourCellules();
    forcesInteraction();
}

void Univers::forcesInteraction() {

    for (auto& p : particules)
        p.setForce({0.0, 0.0, 0.0});

    for (std::size_t c : cellulesOccupees) {

        const auto& pc = cellules[c].getParticules();

        for (std::size_t v : cellules[c].getVoisines()) {
            if (v<c) continue;

            const auto& pv = cellules[v].getParticules();
            if (pv.empty()) continue;

            for (std::size_t i : pc) {
                for (std::size_t j : pv) {

                    if (v==c && j <= i) continue;

                    Vector3D rij =particules[j].getPosition()- particules[i].getPosition();

                    double r2 = rij.x * rij.x+ rij.y * rij.y+ rij.z * rij.z;

                    if (!std::isfinite(r2) || r2 == 0.0) {
                        throw std::runtime_error("Deux particules occupent la meme position.");
                    }

                    if (r2 > rCut * rCut) {
                        continue;
                    }

                    double invR2 = 1.0 / r2;
                    double q2 = sigma * sigma * invR2;
                    double q6 = q2 * q2 * q2;

                    double coef =24.0*epsilon*invR2*q6*(1.0 - 2.0*q6);
                    if (!std::isfinite(coef)) {
                        throw std::overflow_error("La force de Lennard-Jones a divergé.");
                    }

                    Vector3D fij = coef * rij;

                    particules[i].setForce(
                        particules[i].getForce() + fij
                    );

                    particules[j].setForce(
                        particules[j].getForce() - fij
                    );
                }
            }
        }
    }
    ajouterForcesParois();
    ajouterForceGravitationnelle();
}


void Univers::avancerParticules(double dt) {
    if (!std::isfinite(dt) || dt <= 0.0) {
        throw std::invalid_argument("Le pas de temps doit etre strictement positif et fini.");
    }

    std::vector<Vector3D> anciennesForces;
    anciennesForces.reserve(particules.size());

    // Sauvegarde des forces
    for (const auto& p : particules) {
        anciennesForces.push_back(p.getForce());
    }

    // Mise à jour des positions
    for (auto& p : particules) {

        double m = p.getMasse();

        Vector3D x = p.getPosition();
        Vector3D v = p.getSpeed();
        Vector3D F = p.getForce();

        x = x + dt * (v + 0.5 * dt / m * F);

        p.setPosition(x);
    }


    // Appliquer les conditions aux limites.
    // La boucle est parcourue à l'envers pour pouvoir supprimer
    // les particules absorbées.
    for (std::size_t i = particules.size(); i-- > 0;) {
        if (!appliquerConditionsLimites(particules[i])) {
            const auto indice =
                static_cast<std::ptrdiff_t>(i);

            particules.erase(
                particules.begin() + indice
            );

            anciennesForces.erase(
                anciennesForces.begin() + indice
            );
        }
    }
    // Mise à jour des cellules (question 5)
    mettreAJourCellules();

    // Nouveau calcul des forces
    forcesInteraction();

    // Mise à jour des vitesses
    for (std::size_t i = 0; i < particules.size(); ++i) {

        double m = particules[i].getMasse();

        Vector3D v = particules[i].getSpeed();
        Vector3D F = particules[i].getForce();

        v = v + dt * 0.5 / m
            * (F + anciennesForces[i]);

        particules[i].setSpeed(v);
    }
}


void Univers::modifierVitesses(double dt) {
    // La mise a jour des vitesses est deja realisee
    // par verletStep().
    // Ne pas la refaire ici pour eviter un double calcul.
    (void)dt;
}


void Univers::evoluer(double dt) {
    // Les forces initiales doivent avoir ete calculees
    // avant le premier appel a evoluer().
    avancerParticules(dt);
}



void Univers::afficherEtat() const {
    std::cout << "Dimension : " << dimension << '\n';
    std::cout << "Nombre de particules : "
              << particules.size() << '\n';

    for (const auto& p : particules) {
        Vector3D position = p.getPosition();
        Vector3D vitesse = p.getSpeed();

        std::cout << "\nParticule " << p.getId()
                  << "\nPosition : "
                  << position.x << " "
                  << position.y << " "
                  << position.z
                  << "\nVitesse : "
                  << vitesse.x << " "
                  << vitesse.y << " "
                  << vitesse.z << '\n';
    }
}


void Univers::setConditionsLimites(int axe,ConditionLimite bordInferieur,ConditionLimite bordSuperieur) {
    if (axe < 0 || axe >= dimension) {
        throw std::out_of_range("Axe invalide");
    }

    const bool inferieurPeriodique =
        bordInferieur == ConditionLimite::Periodique;

    const bool superieurPeriodique =
        bordSuperieur == ConditionLimite::Periodique;

    if (inferieurPeriodique != superieurPeriodique) {
        throw std::invalid_argument(
            "Une condition periodique doit etre appliquee "
            "aux deux bords d'un meme axe."
        );
    }

    conditionsInferieures[axe] = bordInferieur;
    conditionsSuperieures[axe] = bordSuperieur;

    forcesInteraction();
}


bool Univers::appliquerConditionsLimites(Particule& particule) const {
    Vector3D position = particule.getPosition();
    Vector3D vitesse = particule.getSpeed();

    auto traiterAxe =
        [this](double& x, double& v, int axe) -> bool {

        const double L = longueurs[axe];
        const ConditionLimite inferieure =
            conditionsInferieures[axe];
        const ConditionLimite superieure =
            conditionsSuperieures[axe];

        // Condition périodique
        if (inferieure == ConditionLimite::Periodique) {
            x = std::fmod(x, L);

            if (x < 0.0) {
                x += L;
            }

            return true;
        }

        // Réflexion ou absorption
        while (x < 0.0 || x > L) {
            if (x < 0.0) {
                if (inferieure == ConditionLimite::Absorption) {
                    return false;
                }

                x = -x;
                v = -v;
            } else {
                if (superieure == ConditionLimite::Absorption) {
                    return false;
                }

                x = 2.0 * L - x;
                v = -v;
            }
        }

        return true;
    };

    if (!traiterAxe(position.x, vitesse.x, 0)) {
        return false;
    }

    if (dimension >= 2 &&
        !traiterAxe(position.y, vitesse.y, 1)) {
        return false;
    }

    if (dimension == 3 &&
        !traiterAxe(position.z, vitesse.z, 2)) {
        return false;
    }

    particule.setPosition(position);
    particule.setSpeed(vitesse);

    return true;
}


void Univers::ajouterForcesParois() {
    const double coupureMur =
        std::pow(2.0, 1.0 / 6.0) * sigma;

    auto intensiteForce = [this, coupureMur](double distanceBord) {
        const double distanceMiroir = 2.0 * distanceBord;

        if (distanceBord <= 0.0 ||
            distanceMiroir >= coupureMur) {
            return 0.0;
        }

        const double q = sigma / distanceMiroir;
        const double q2 = q * q;
        const double q6 = q2 * q2 * q2;

        return -24.0 * epsilon / distanceMiroir
             * q6 * (1.0 - 2.0 * q6);
    };

    for (auto& particule : particules) {
        const Vector3D position = particule.getPosition();
        Vector3D force = particule.getForce();

        const double coordonnees[3] = {
            position.x,
            position.y,
            position.z
        };

        for (int axe = 0; axe < dimension; ++axe) {
            double contribution = 0.0;

            if (conditionsInferieures[axe] ==
                ConditionLimite::ReflexionPotentielle) {
                contribution += intensiteForce(coordonnees[axe]);
            }

            if (conditionsSuperieures[axe] ==
                ConditionLimite::ReflexionPotentielle) {
                contribution -= intensiteForce(
                    longueurs[axe] - coordonnees[axe]
                );
            }

            if (axe == 0) {
                force.x += contribution;
            } else if (axe == 1) {
                force.y += contribution;
            } else {
                force.z += contribution;
            }
        }

        particule.setForce(force);
    }
}

void Univers::ajouterForceGravitationnelle() {
    for (auto& particule : particules) {
        Vector3D force = particule.getForce();

        force.y += particule.getMasse() * intensiteGravite;

        particule.setForce(force);
    }
}

void Univers::setGravite(double G) {
    intensiteGravite = G;

    // Recalcul nécessaire avant le prochain pas de Verlet.
    forcesInteraction();
}

double Univers::energieCinetique() const {
    double energie = 0.0;

    for (const auto& particule : particules) {
        const Vector3D vitesse = particule.getSpeed();
        energie += 0.5 * particule.getMasse() * (vitesse.x * vitesse.x + vitesse.y * vitesse.y + vitesse.z * vitesse.z);
    }

    return energie;
}



void Univers::imposerEnergieCinetique(double energieCible) {

    const double energieActuelle = energieCinetique();

    if (!std::isfinite(energieActuelle) || energieActuelle <= 0.0) {
        throw std::runtime_error("Impossible de normaliser une energie cinetique nulle ou invalide.");
    }

    const double beta = std::sqrt(energieCible / energieActuelle);

    for (auto& particule : particules) {
        const Vector3D vitesse = particule.getSpeed();
        particule.setSpeed(beta * vitesse);
    }
}