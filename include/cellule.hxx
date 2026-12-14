
#ifndef CELLULE_HXX
#define CELLULE_HXX

#include <vector>
#include <cstddef>

class Cellule
{
private:
    std::vector<std::size_t> particules;
    std::vector<std::size_t> voisines;

public:
    void ajouterParticule(std::size_t indice);
    void viderParticules();

    const std::vector<std::size_t>& getParticules() const;
    const std::vector<std::size_t>& getVoisines() const;

    void ajouterVoisine(std::size_t indice);
};

#endif
