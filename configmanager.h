#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QObject>
#include <QVariant>
#include <QJsonObject>

namespace JsonConfig
{
    /**
     * @brief Структура параметра конфигурации
     */
    struct ConfigParam
    {
        QString     path;           ///< Путь параметра (например: "server/ip")
        QVariant    defaultValue;   ///< Значение по умолчанию

        ConfigParam(const QString& p, const QVariant& def)
            : path(p), defaultValue(def) {}
    };

    /**
     * @brief Класс для управления JSON конфигурациями
     *
     * Простой и удобный API для работы с конфигурационными файлами в формате JSON.
     * Поддерживает вложенные параметры любой глубины через разделитель '/'.
     *
     * @example
     * // Пример использования:
     *
     * // Создаем менеджер конфигураций
     * JsonConfig::ConfigManager config;
     *
     * // Регистрируем параметры с путями и значениями по умолчанию
     * config.registerParam("server/ip", "127.0.0.1");
     * config.registerParam("server/port", 8080);
     * config.registerParam("server/timeout", 30);
     * config.registerParam("filters/f1/enabled", true);
     * config.registerParam("filters/f1/threshold", 0.75);
     * config.registerParam("filters/f2/name", "median");
     *
     * config.setConfigFile("config.json");
     *
     * // Загружаем конфигурацию (создаст файл с значениями по умолчанию если не существует)
     * config.loadConfig();
     *
     * // Получаем значения параметров
     * QString ip          = config.getParam("server/ip").toString();
     * int     port        = config.getParam("server/port").toInt();
     * double  threshold   = config.getParam("filters/f1/threshold").toDouble();
     *
     * qDebug() << ip << port << threshold;
     *
     * // Устанавливаем новые значения
     * config.setParam("server/ip", "192.168.1.100");
     * config.setParam("filters/f2/size", 15);
     *
     * // Сохраняем изменения
     * config.saveConfig();
     *
     * @example
     * // Результирующий JSON файл (config.json):
     *
     * {
     *     "filters": {
     *         "f1": {
     *             "enabled": true,
     *             "threshold": 0.75
     *         },
     *         "f2": {
     *             "name": "median",
     *             "size": 15
     *         }
     *     },
     *     "server": {
     *         "ip": "192.168.1.100",
     *         "port": 8080,
     *         "timeout": 30
     *     }
     * }
     */
    class ConfigManager final : public QObject
    {
        Q_OBJECT
    public:
        explicit ConfigManager(QObject* parent = nullptr);

        /**
         * @brief Загружает конфигурацию из файла
         * @param filename Имя файла конфигурации
         * @return true если загрузка успешна, false в случае ошибки
         */
        bool loadConfig(const QString& filename = "");

        /**
         * @brief Сохраняет конфигурацию в файл
         * @param filename Имя файла для сохранения (если пустое, используется текущий файл)
         * @return true если сохранение успешно, false в случае ошибки
         */
        bool saveConfig(const QString& filename = "");

        /**
         * @brief Устанавливает значение параметра
         * @param path Путь к параметру (например: "server/ip")
         * @param value Новое значение параметра
         */
        void setParam(const QString& path, const QVariant& value);

        /**
         * @brief Получает значение параметра
         * @param path Путь к параметру (например: "server/ip")
         * @return Значение параметра или пустой QVariant если параметр не найден
         */
        QVariant getParam(const QString& path) const;

        /**
         * @brief Регистрирует параметр (автоматическое определение типа)
         * @param path Путь к параметру
         * @param defaultValue Значение по умолчанию
         */
        void registerParam(const QString& path, const QVariant& defaultValue);

        /**
         * @brief Регистрирует параметр через структуру ConfigParam
         * @param param Структура с параметрами
         */
        void registerParam(const ConfigParam& param);

        /**
         * @brief Регистрирует несколько параметров
         * @param params Список параметров
         */
        void registerParams(const QList<ConfigParam>& params);

        /**
         * @brief Проверяет существование параметра
         * @param path Путь к параметру
         * @return true если параметр существует, false в противном случае
         */
        bool hasParam(const QString& path) const;

        /**
         * @brief Получает список всех зарегистрированных параметров
         * @return Список зарегистрированных параметров
         */
        QList<ConfigParam> getRegisteredParams() const;

        /**
         * @brief Устанавливает файл конфигурации
         * @param filename Имя файла конфигурации
         */
        void setConfigFile(const QString& filename);

        /**
         * @brief Получает JSON объект всей конфигурации
         * @return JSON объект конфигурации
         */
        QJsonObject getConfigObject() const;

    private:
        QJsonObject         config_;
        QString             configFile_;
        QList<ConfigParam>  registeredParams_;

        // Вспомогательные методы
        QVariant    getValueFromJson(const QJsonObject& obj, const QString& path) const;
        void        setValueToJson(QJsonObject& obj, const QString& path, const QVariant& value);
        QStringList splitPath(const QString& path) const;
    };
}

#endif // CONFIGMANAGER_H
