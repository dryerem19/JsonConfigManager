# Qt JSON Config Manager

Простая и удобная библиотека для управления JSON конфигурациями в Qt/C++ проектах.

## Особенности

- 🚀 **Простой API** - всего несколько интуитивно понятных методов
- 📁 **Вложенность** - поддержка параметров любой глубины через разделитель `/`
- 🔧 **Типизация** - автоматическое преобразование типов данных
- ⚡ **Гибкость** - легко добавлять и удалять параметры без изменения кода парсинга
- 💾 **Автосоздание** - автоматическое создание файла конфигурации с значениями по умолчанию
- 📚 **Портативность** - легко интегрируется в любой Qt проект

## Быстрый старт

### Подключение к проекту

1. Добавьте файлы `configmanager.h` и `configmanager.cpp` в ваш проект
2. Включите заголовочный файл:

```cpp
#include "configmanager.h"
```

### Базовое использование

```cpp
// Создаем менеджер конфигураций
JsonConfig::ConfigManager config;

// Регистрируем параметры с путями и значениями по умолчанию
config.registerParam("server/ip", "127.0.0.1");
config.registerParam("server/port", 8080);
config.registerParam("server/timeout", 30);
config.registerParam("filters/f1/enabled", true);
config.registerParam("filters/f1/threshold", 0.75);
config.registerParam("filters/f2/name", "median");

// Устанавливаем файл конфигурации
config.setConfigFile("config.json");

// Загружаем конфигурацию (создаст файл с значениями по умолчанию если не существует)
config.loadConfig();

// Получаем значения параметров
QString ip = config.getParam("server/ip").toString();
int port = config.getParam("server/port").toInt();
double threshold = config.getParam("filters/f1/threshold").toDouble();

// Устанавливаем новые значения
config.setParam("server/ip", "192.168.1.100");
config.setParam("filters/f2/size", 15);

// Сохраняем изменения
config.saveConfig();
```

### Результирующий JSON файл
```json
{
    "filters": {
        "f1": {
            "enabled": true,
            "threshold": 0.75
        },
        "f2": {
            "name": "median",
            "size": 15
        }
    },
    "server": {
        "ip": "192.168.1.100",
        "port": 8080,
        "timeout": 30
    }
}
```

### Лицензия
MIT License - свободное использование в любых проектах.
