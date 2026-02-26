#include "Artifact.h"

Artifact::Artifact(std::string id, std::string name, std::string origin, int age, std::string material)
    : id(id), name(name), origin(origin), age(age), material(material) {}

std::string Artifact::getId() const { return id; }
std::string Artifact::getName() const { return name; }
std::string Artifact::getOrigin() const { return origin; }
int Artifact::getAge() const { return age; }
std::string Artifact::getMaterial() const { return material; }

void Artifact::setName(const std::string& n) { name = n; }
void Artifact::setOrigin(const std::string& o) { origin = o; }
void Artifact::setAge(int a) { age = a; }
void Artifact::setMaterial(const std::string& m) { material = m; }

bool Artifact::operator==(const Artifact& other) const {
    return id == other.id;
}
