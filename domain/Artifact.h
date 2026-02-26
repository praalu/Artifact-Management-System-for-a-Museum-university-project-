#pragma once
#include <string>

class Artifact {
private:
    std::string id, name, origin, material;
    int age;
public:
    Artifact() = default;
    Artifact(std::string id, std::string name, std::string origin, int age, std::string material);

    std::string getId() const;
    std::string getName() const;
    std::string getOrigin() const;
    int getAge() const;
    std::string getMaterial() const;

    void setName(const std::string&);
    void setOrigin(const std::string&);
    void setAge(int);
    void setMaterial(const std::string&);

    bool operator==(const Artifact&) const;
};
