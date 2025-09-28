#include "configmanager.h"

int main(void)
{
    // Создаем менеджер конфигураций
    JsonConfig::ConfigManager config;

    // Регистрируем параметры с путями и значениями по умолчанию
    config.registerParam("server/ip", "127.0.0.1");
    config.registerParam("server/port", 8080);
    config.registerParam("server/timeout", 30);
    config.registerParam("filters/f1/enabled", true);
    config.registerParam("filters/f1/threshold", 0.75);
    config.registerParam("filters/f2/name", "median");

    config.setConfigFile("config.json");

    // Загружаем конфигурацию (создаст файл с значениями по умолчанию если не существует)
    config.loadConfig();

    // Получаем значения параметров
    QString ip          = config.getParam("server/ip").toString();
    int     port        = config.getParam("server/port").toInt();
    double  threshold   = config.getParam("filters/f1/threshold").toDouble();

    qDebug() << ip << port << threshold;

    // Устанавливаем новые значения
    config.setParam("server/ip", "192.168.1.100");
    config.setParam("filters/f2/size", 15);

    // Сохраняем изменения
    config.saveConfig();
}
