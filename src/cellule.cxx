#include "cellule.hxx"




void Cellule::ajouterParticule(std::size_t indice)
{
    particules.push_back(indice);
}

void Cellule::viderParticules()
{
    particules.clear();
}

const std::vector<std::size_t>& Cellule::getParticules() const
{
    return particules;
}

const std::vector<std::size_t>& Cellule::getVoisines() const
{
    return voisines;
}

void Cellule::ajouterVoisine(std::size_t indice)
{
    voisines.push_back(indice);
}