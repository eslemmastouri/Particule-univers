#ifndef PARTICULES_HXX
#define PARTICULES_HXX
#include<set>
#include <string>
#include<list>
#include<deque>
#include<vector>
#include <iostream>
#include <chrono>
#include <cmath>
using namespace std;


//encapsulation mass est déclaré private et l'accès à masse
//se fait par des méthodes publiques get and set 
struct Vector3D {
 double x;
 double y;
 double z;
};

Vector3D operator+(Vector3D a, Vector3D b);

Vector3D operator*(double c, Vector3D a);

Vector3D operator-(Vector3D a, Vector3D b);

double norm(Vector3D v);

class Particule{
 private:
 double masse; //attribut caché
 int id;
 int category; 
 Vector3D position;
 Vector3D speed;
 Vector3D force;
 

 public:
 Particule(double masse, int id, int category , Vector3D position, Vector3D speed, Vector3D force);
 double getMasse() const;
 Vector3D getPosition() const; 
 Vector3D getSpeed()const; 
 Vector3D getForce() const; 
 int getId() const; 
 int getCategory() const;

 void setMasse(double m);
 void setPosition(Vector3D p);
 void setSpeed(Vector3D s) ;
 void setForce(Vector3D f);
 void setId(int iden);
 void setCategory(int cat);
};

void verletStep(std::vector<Particule>& VectorParticule, double dt);
void calculerForces(std::vector<Particule> &VectorParticule);

#endif
