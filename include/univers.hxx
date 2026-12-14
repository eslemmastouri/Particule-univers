#ifndef UNIVERS_HXX
#define UNIVERS_HXX
#include <vector>
#include <string>
#include "particules.hxx"
#include "cellule.hxx"



using namespace std;

enum class ConditionLimite {
    Reflexion,
    Absorption,
    Periodique,
    ReflexionPotentielle
};


class Univers{
    private:
    int dimension;
    std::vector<Particule> particules;
    std::vector<double> longueurs; //longueurs caractéristiques pour chaque dimension
    double rCut;
    double epsilon;
    double sigma;
    std::vector<Cellule> cellules;
    std::vector<std::size_t> cellulesOccupees;
    void ajouterForcesParois();
    
    

    void initialiserCellules();
    void mettreAJourCellules();
    std::size_t indiceCellule(const Vector3D& position) const;

    std::vector<ConditionLimite> conditionsInferieures;
    std::vector<ConditionLimite> conditionsSuperieures;

    bool appliquerConditionsLimites(Particule& particule) const;

    double intensiteGravite = 0.0;
    void ajouterForceGravitationnelle();



    public:
    Univers(int dimension, std::vector<Particule> prt, std::vector<double> longueurs, double rCut, double epsilon=1.0, double sigma=1.0); //contructeur
    int getDimension() const;
    int getNbrParticules() const;
    const std::vector<Cellule>& getCellules() const;
    int getNombreCellules(int d) const;
    const std::vector<Particule>& getParticules() const;
    void avancerParticules(double dt);
    void forcesInteraction();
    void modifierVitesses(double dt);
    void evoluer(double dt);
    void afficherEtat()const;
    void setDimension(int dim);
    void setParticules(std::vector<Particule> prt);
    void sauvegarderVTK(const std::string& nomFichier) const;
    void setConditionsLimites(int axe,ConditionLimite bordInferieur,ConditionLimite bordSuperieur);
    void setGravite(double G);
    double energieCinetique() const;
    void imposerEnergieCinetique(double energieCible);
};




#endif