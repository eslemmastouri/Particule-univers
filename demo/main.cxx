
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <sstream>
#include <utility>
#include <chrono>

#include "particules.hxx"
#include "univers.hxx"


void sauvegarderSnapshot(const Univers& univers,double t,std::ofstream& fichier) {
    const auto& particules = univers.getParticules();

    for (const auto& p : particules) {
        Vector3D x = p.getPosition();

        fichier << t << ","
                << p.getId() << ","
                << p.getCategory() << ","
                << x.x << ","
                << x.y << ","
                << x.z << "\n";
    }

    fichier.flush();
}


int main() {

    // Parametres physiques
    const double Lx = 250.0;
    const double Ly = 250.0;

    const double epsilon = 5.0;
    const double sigma = 1.0;
    const double masse = 1.0;

    const double rCut = 2.5 * sigma;
    const double dt = 0.00005;
    const double tFinal = 19.5;

    // Distance entre particules
    const double d = std::pow(2.0, 1.0 / 6.0) * sigma;

    std::vector<Particule> particules;
    particules.reserve(8000);

    int id = 0;

    // 1. Rectangle bleu : 160 x 40

    const int largeurBleue = 160;
    const int hauteurBleue = 40;

    const double x0Bleu =
        (Lx - (largeurBleue - 1) * d) / 2.0;

    const double y0Bleu = 50.0;

    for (int j = 0; j < hauteurBleue; ++j) {
        for (int i = 0; i < largeurBleue; ++i) {

            Vector3D position{x0Bleu + i * d,y0Bleu + j * d,0.0};

            particules.emplace_back(masse,id++,0,position,Vector3D{0, 0, 0},Vector3D{0, 0, 0});
        }
    }


    // 2. Carre rouge : 40 x 40


    const int coteRouge = 40;

    const double x0Rouge =(Lx - (coteRouge - 1) * d) / 2.0;

    const double y0Rouge = 120.0;

    for (int j = 0; j < coteRouge; ++j) {
        for (int i = 0; i < coteRouge; ++i) {

            Vector3D position{x0Rouge + i * d,y0Rouge + j * d,0.0};

            particules.emplace_back(masse,id++,1,position,Vector3D{0, -10, 0},Vector3D{0, 0, 0});
        }
    }

    std::cout << "Nombre de particules : "
              << particules.size() << "\n";


    // 3. Creation de l'univers

    std::cerr << "Initialisation de l'univers...\n";

    auto debut = std::chrono::steady_clock::now();

    Univers univers(2, std::move(particules),
                    {Lx, Ly}, rCut, epsilon, sigma);

    auto fin = std::chrono::steady_clock::now();

    std::cerr << "Univers initialise en "
            << std::chrono::duration<double>(fin - debut).count()
            << " secondes.\n";



    // sauvegarde VTK
    std::filesystem::create_directories("resultats");

    const int frequenceVTK = 2000;

    auto enregistrerVTK = [&univers](int pas) {
        std::ostringstream nom;
        nom << "resultats/collision_"
            << std::setfill('0') << std::setw(6)
            << pas << ".vtu";

        univers.sauvegarderVTK(nom.str());
    };

    // Etat initial
    enregistrerVTK(0);



    // 4. Simulation

    const int nbPas =static_cast<int>(std::llround(tFinal / dt));

    const int pas35 =static_cast<int>(std::llround(3.5 / dt));

    std::ofstream fichier("collision_q6.csv");

    if (!fichier) {
        std::cerr << "Erreur ouverture fichier.\n";
        return 1;
    }

    fichier << std::setprecision(15);
    fichier << "temps,id,categorie,x,y,z\n";

    // Sauvegarde de l'etat initial
    sauvegarderSnapshot(univers, 0.0, fichier);

    for (int pas = 1; pas <= nbPas; ++pas) {

        univers.evoluer(dt);
        if (pas % frequenceVTK == 0 || pas == nbPas) {
            enregistrerVTK(pas);
            }

        // Sauvegarde a t = 3.5
        if (pas == pas35) {
            sauvegarderSnapshot(univers, pas * dt, fichier);
        }

        // Sauvegarde a t = 19.5
        if (pas == nbPas) {
            sauvegarderSnapshot(univers, pas * dt, fichier);
        }

        // Affichage de la progression
        if (pas % 100 == 0) {
        auto maintenant = std::chrono::steady_clock::now();

        double elapsed =
            std::chrono::duration<double>(maintenant - debut).count();

        double vitesse = pas / elapsed;

        double estimation =
            (nbPas - pas) / vitesse;

        std::cerr << "Iteration : " << pas
                << " / " << nbPas
                << " | Temps simule : " << pas * dt
                << " | Vitesse : " << vitesse << " iterations/s"
                << " | Temps restant estime : "
                << estimation << " s\n";
    }
    }

    fichier.close();

    std::cout << "Simulation terminee.\n";

    return 0;
}
