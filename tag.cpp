#include "tag.h"
#include <QJsonObject>

Tag::Tag(const QString& name) : m_name(name) {}

Tag::~Tag() {}

QString Tag::getName() const {
    return m_name;
}

void Tag::setName(const QString& name) {
    m_name = name;
}

QJsonObject Tag::toJson() const {
    QJsonObject json;
    json["name"] = m_name;
    return json;
}

Tag* Tag::fromJson(const QJsonObject& json) {
    QString name = json["name"].toString();
    return new Tag(name);
}

bool Tag::operator==(const Tag& other) const {
    return m_name == other.m_name;
}

bool Tag::operator<(const Tag& other) const {
    return m_name < other.m_name;
}
