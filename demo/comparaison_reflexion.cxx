#include "univers.hxx"

#include <fstream>
#include <iomanip>

int main() {
    const double dt = 0.0001;
    const double tempsFinal = 4.0;
    const int nombrePas = static_cast<int>(tempsFinal / dt);

    Particule particule(
        1.0,
        0,
        0,
        {2.0, 0.0, 0.0},
        {-1.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    );

    Univers universDure(
        1, {particule}, {10.0}, 2.5, 1.0, 1.0
    );

    Univers universPotentiel(
        1, {particule}, {10.0}, 2.5, 1.0, 1.0
    );

    universDure.setConditionsLimites(
        0,
        ConditionLimite::Reflexion,
        ConditionLimite::Reflexion
    );

    universPotentiel.setConditionsLimites(
        0,
        ConditionLimite::ReflexionPotentielle,
        ConditionLimite::ReflexionPotentielle
    );

    std::ofstream fichier("comparaison_reflexion.csv");

    fichier << std::setprecision(15);
    fichier << "temps,x_dure,v_dure,x_potentiel,v_potentiel\n";

    for (int iteration = 0; iteration <= nombrePas; ++iteration) {
        const double temps = iteration * dt;

        const Particule& pDure =
            universDure.getParticules()[0];

        const Particule& pPotentiel =
            universPotentiel.getParticules()[0];

        fichier
            << temps << ","
            << pDure.getPosition().x << ","
            << pDure.getSpeed().x << ","
            << pPotentiel.getPosition().x << ","
            << pPotentiel.getSpeed().x << "\n";

        if (iteration < nombrePas) {
            universDure.evoluer(dt);
            universPotentiel.evoluer(dt);
        }
    }
}