
#include<vector>
#include <iostream>
#include <chrono>
#include <cmath>
#include <stdexcept>
#include "particules.hxx"
using namespace std;


namespace {
    bool vecteurFini(const Vector3D& v) { 
        return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); 
        }
}

Vector3D operator+(Vector3D a, Vector3D b) {
    return {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

Vector3D operator*(double c, Vector3D a) {
    return {
        c * a.x,
        c * a.y,
        c * a.z
    };
}

Vector3D operator-(Vector3D a, Vector3D b) {
    return {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

double norm(Vector3D v) {
    return std::sqrt(
        v.x * v.x +
        v.y * v.y +
        v.z * v.z
    );
}


Particule::Particule(double masse, int id, int category,Vector3D position, Vector3D speed, Vector3D force): masse(masse),id(id),category(category),position(position),speed(speed),force(force){
    if (!std::isfinite(masse) || masse <= 0.0) {
        throw std::invalid_argument("La masse d'une particule doit etre strictement positive et finie.");
    }

    if (!vecteurFini(position) || !vecteurFini(speed) || !vecteurFini(force)) {
        throw std::invalid_argument("Les données vectorielles d'une particule doivent être finies.");
    }
}

double Particule::getMasse() const {
    return masse;
}

Vector3D Particule::getPosition() const {
    return position;
}

Vector3D Particule::getSpeed() const {
    return speed;
}

Vector3D Particule::getForce() const {
    return force;
}

int Particule::getId() const {
    return id;
}

int Particule::getCategory() const {
    return category;
}

void Particule::setMasse(double m) {
    if (!std::isfinite(m) || m <= 0.0) {
        throw std::invalid_argument("La masse d'une particule doit etre strictement positive et finie.");
    }
    masse = m;
}

void Particule::setPosition(Vector3D p) {
    position = p;
}

void Particule::setSpeed(Vector3D s) {
    speed = s;
}

void Particule::setForce(Vector3D f) {
    force = f;
}

void Particule::setId(int iden) {
    id = iden;
}

void Particule::setCategory(int cat) {
    category = cat;
}


void verletStep(std::vector<Particule>& VectorParticule, double dt) {
    std::vector<Vector3D> oldForces;
    for (const auto& p : VectorParticule) {
        oldForces.push_back(p.getForce());
    }
    
    //xi=xi+dt*(vi+0.5/mi*Fi*dt)
    for (auto& p : VectorParticule) {
        double m=p.getMasse();

        Vector3D x=p.getPosition();
        Vector3D v=p.getSpeed();
        Vector3D F=p.getForce();

        x=x+dt*(v+0.5*dt/m*F);

        p.setPosition(x);

    }

    calculerForces(VectorParticule);

    for (size_t i=0; i<VectorParticule.size(); ++i) {
        double m=VectorParticule[i].getMasse();

        Vector3D v=VectorParticule[i].getSpeed();
        Vector3D F=VectorParticule[i].getForce();
        Vector3D oldForce=oldForces[i];

        v=v+dt*0.5/m*(F+oldForce);
        VectorParticule[i].setSpeed(v);

    }

}
void calculerForces(std::vector<Particule> &VectorParticule) {
 for (auto& p : VectorParticule) { //initialisation des forces initiales à 0 pour toutes les particules
    p.setForce({0.0, 0.0, 0.0});
 }
 for (size_t i = 0; i < VectorParticule.size(); ++i) {

    for (size_t j = i + 1; j < VectorParticule.size(); ++j) {

        Vector3D xi = VectorParticule[i].getPosition();
        Vector3D xj = VectorParticule[j].getPosition();

        // r_ij = x_j - x_i
        Vector3D rij = xj - xi; //vecteur xi et xj

        double distance = norm(rij);
        if (!std::isfinite(distance) || distance == 0.0) {
            throw std::runtime_error("Deux particules occupent la meme position, ou sont éloignées d'une distance infinie.");
        }

        double mi = VectorParticule[i].getMasse();
        double mj = VectorParticule[j].getMasse();
        double coefficient = mi * mj / (distance * distance * distance);

        Vector3D fij = coefficient * rij; //force appliquée par i sur j

 // Principe Action / Réaction
        VectorParticule[i].setForce(VectorParticule[i].getForce() + fij);

        VectorParticule[j].setForce(VectorParticule[j].getForce() - fij);
 }

 }

}





