#include "JSONRepository.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

JSONRepository::JSONRepository(const QString& file) : filename(file) {}

std::vector<Artifact> JSONRepository::loadFromFile() const {
    std::vector<Artifact> data;
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return data;

    QByteArray raw = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(raw);
    QJsonArray arr = doc.array();

    for (const QJsonValue& val : arr) {
        QJsonObject obj = val.toObject();
        data.emplace_back(
            obj["id"].toString().toStdString(),
            obj["name"].toString().toStdString(),
            obj["origin"].toString().toStdString(),
            obj["age"].toInt(),
            obj["material"].toString().toStdString()
        );
    }
    return data;
}

void JSONRepository::writeToFile(const std::vector<Artifact>& data) const {
    QJsonArray arr;
    for (const auto& a : data) {
        QJsonObject obj;
        obj["id"] = QString::fromStdString(a.getId());
        obj["name"] = QString::fromStdString(a.getName());
        obj["origin"] = QString::fromStdString(a.getOrigin());
        obj["age"] = a.getAge();
        obj["material"] = QString::fromStdString(a.getMaterial());
        arr.append(obj);
    }
    QJsonDocument doc(arr);
    QFile file(filename);
    file.open(QIODevice::WriteOnly);
    file.write(doc.toJson());
}

void JSONRepository::add(const Artifact& a) {
    auto data = loadFromFile();
    for (const auto& item : data)
        if (item.getId() == a.getId())
            throw std::runtime_error("Duplicate ID.");
    data.push_back(a);
    writeToFile(data);
}

void JSONRepository::remove(const std::string& id) {
    auto data = loadFromFile();
    data.erase(std::remove_if(data.begin(), data.end(),
        [&](const Artifact& a) { return a.getId() == id; }), data.end());
    writeToFile(data);
}

void JSONRepository::update(const Artifact& updated) {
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

Artifact JSONRepository::findById(const std::string& id) const {
    auto data = loadFromFile();
    for (const auto& item : data)
        if (item.getId() == id)
            return item;
    throw std::runtime_error("Artifact not found.");
}

std::vector<Artifact> JSONRepository::getAll() const {
    return loadFromFile();
}
