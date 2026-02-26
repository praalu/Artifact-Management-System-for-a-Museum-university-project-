#include "CSVRepository.h"
#include <sstream>
#include <fstream>
#include <algorithm>
CSVRepository::CSVRepository(const std::string& file) : filename(file) {}

std::vector<Artifact> CSVRepository::loadFromFile() const {
    std::ifstream in(filename);
    std::vector<Artifact> data;
    std::string line;
    while (getline(in, line)) {
        std::stringstream ss(line);
        std::string id, name, origin, ageStr, material;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, origin, ',');
        getline(ss, ageStr, ',');
        getline(ss, material, ',');
        data.emplace_back(id, name, origin, std::stoi(ageStr), material);
    }
    return data;
}

void CSVRepository::writeToFile(const std::vector<Artifact>& data) const {
    std::ofstream out(filename);
    for (const auto& a : data)
        out << a.getId() << "," << a.getName() << "," << a.getOrigin() << ","
            << a.getAge() << "," << a.getMaterial() << "\n";
}

void CSVRepository::add(const Artifact& a) {
    auto data = loadFromFile();
    for (const auto& item : data)
        if (item.getId() == a.getId())
            throw std::runtime_error("Duplicate ID.");
    data.push_back(a);
    writeToFile(data);
}

void CSVRepository::remove(const std::string& id) {
    auto data = loadFromFile();
    data.erase(std::remove_if(data.begin(), data.end(),
               [&](const Artifact& a) { return a.getId() == id; }), data.end());
    writeToFile(data);
}

void CSVRepository::update(const Artifact& updated) {
    auto data = loadFromFile();
    for (auto& item : data) {
        if (item.getId() == updated.getId()) {
            item = updated;
            writeToFile(data);
            return;
        }
    }
    throw std::runtime_error("Artifact not found.");
}

Artifact CSVRepository::findById(const std::string& id) const {
    auto data = loadFromFile();
    for (const auto& item : data)
        if (item.getId() == id)
            return item;
    throw std::runtime_error("Artifact not found.");
}

std::vector<Artifact> CSVRepository::getAll() const {
    return loadFromFile();
}
