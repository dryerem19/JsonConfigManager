#include "configmanager.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

JsonConfig::ConfigManager::ConfigManager(QObject *parent)
    : QObject(parent)
{

}

bool JsonConfig::ConfigManager::loadConfig(const QString &filename)
{
    if (!filename.isEmpty()) {
        configFile_ = filename;
    }

    if (configFile_.isEmpty()) {
        return false;
    }

    QFile file(configFile_);
    if (!file.open(QIODevice::ReadOnly))
    {
        // Создание конфига с параметрами по умолчанию
        foreach (const ConfigParam& param, registeredParams_) {
            setParam(param.path, param.defaultValue);
        }

        return saveConfig();
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        return false;
    }

    config_ = doc.object();

    // Читаем параметры из конфига
    foreach (const ConfigParam& param, registeredParams_)
    {
        if (!hasParam(param.path)) {
            setParam(param.path, param.defaultValue);
        } else {
            QVariant currentValue = getParam(param.path);
            setParam(param.path, currentValue);
        }
    }

    return true;
}

bool JsonConfig::ConfigManager::saveConfig(const QString &filename)
{
    QString saveFile = filename.isEmpty() ? configFile_ : filename;

    if (saveFile.isEmpty()) {
        return false;
    }

    QFile file(saveFile);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    QJsonDocument doc(config_);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

void JsonConfig::ConfigManager::setParam(const QString &path, const QVariant &value)
{
    setValueToJson(config_, path, value);
}

QVariant JsonConfig::ConfigManager::getParam(const QString &path) const
{
    return getValueFromJson(config_, path);
}

void JsonConfig::ConfigManager::registerParam(const QString &path, const QVariant &defaultValue)
{
    registerParam(ConfigParam(path, defaultValue));
}

void JsonConfig::ConfigManager::registerParam(const ConfigParam &param)
{
    for (int i = 0; i < registeredParams_.size(); ++i) {
        if (registeredParams_[i].path == param.path) {
            registeredParams_[i] = param;
            return;
        }
    }

    registeredParams_.append(param);
}

void JsonConfig::ConfigManager::registerParams(const QList<ConfigParam> &params)
{
    foreach (const ConfigParam& param, params) {
        registerParam(param);
    }
}

bool JsonConfig::ConfigManager::hasParam(const QString &path) const
{
    QVariant value = getValueFromJson(config_, path);
    return !value.isNull();
}

void JsonConfig::ConfigManager::setConfigFile(const QString &filename)
{
    configFile_ = filename;
}

QJsonObject JsonConfig::ConfigManager::getConfigObject() const
{
    return config_;
}

QList<JsonConfig::ConfigParam> JsonConfig::ConfigManager::getRegisteredParams() const
{
    return registeredParams_;
}

QVariant JsonConfig::ConfigManager::getValueFromJson(const QJsonObject &obj, const QString &path) const
{
    QStringList keys            = splitPath(path);
    QJsonObject currentObject   = obj;

    for (int i = 0; i < keys.size() - 1; ++i)
    {
        QString currentKey = keys[i];


        if (!currentObject.contains(currentKey) || !currentObject[currentKey].isObject()) {
            return QVariant();
        }

        currentObject = currentObject[currentKey].toObject();
    }

    QString lastKey = keys.last();
    if (!currentObject.contains(lastKey)) {
        return QVariant();
    }

    QJsonValue value = currentObject[lastKey];

    if (value.isString())   return value.toString();
    if (value.isDouble())   return value.toDouble();
    if (value.isBool())     return value.toBool();
    if (value.isArray())    return value.toArray();
    if (value.isObject())   return value.toObject();

    return QVariant();
}

void JsonConfig::ConfigManager::setValueToJson(QJsonObject &obj, const QString &path, const QVariant &value)
{
    QStringList keys = splitPath(path);
    if (keys.isEmpty()) {
        return;
    }

    // Если путь состоит из одного элемента
    if (keys.size() == 1) {
        obj[keys[0]] = QJsonValue::fromVariant(value);
        return;
    }

    // Для вложенных путей используем рекурсивный подход
    std::function<void(QJsonObject&, int)> setValue;
    setValue = [&](QJsonObject& currentObj, int depth)
    {
        QString currentKey = keys[depth];

        if (depth == keys.size() - 1) {
            currentObj[currentKey] = QJsonValue::fromVariant(value);
        } else {
            QJsonObject nestedObj;
            if (currentObj.contains(currentKey) && currentObj[currentKey].isObject()) {
                nestedObj = currentObj[currentKey].toObject();
            }

            // Рекурсивно обрабатываем следующий уровень
            setValue(nestedObj, depth + 1);

            // Сохраняем измененный вложенный объект
            currentObj[currentKey] = nestedObj;
        }
    };

    setValue(obj, 0);
}

QStringList JsonConfig::ConfigManager::splitPath(const QString &path) const
{
    return path.split('/', Qt::SkipEmptyParts);
}
