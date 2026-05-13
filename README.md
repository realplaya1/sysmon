**SysMon** — это приложение для мониторинга системных ресурсов Linux. 

Стек:
* **Backend:** C++17
* **Frontend:** TypeScript, HTML5, CSS3
* **IPC / GUI:** [webview/webview](https://github.com/webview/webview) (загружается автоматически через CMake)
* **Сериализация:** [nlohmann/json](https://github.com/nlohmann/json) (загружается автоматически через CMake)
* **Сборка:** CMake + FetchContent, npm/tsc

Требования:
Приложение предназначено для работы в среде **Linux**. Для сборки понадобятся следующие системные зависимости:

```bash
# Установка компиляторов, CMake и WebKitGTK (на примере Ubuntu/Debian)
sudo apt update
sudo apt install libwebkit2gtk-4.1-0 libwebkit2gtk-4.1-dev
```
Сборка:
Перед сборкой C++ части необходимо скомпилировать TypeScript-код интерфейса в JavaScript:
```bash
# Переходим в папку frontend
cd frontend

# Инициализируем проект и устанавливаем TypeScript
npm init -y
npm install typescript --save-dev

# Компилируем app.ts в app.js
npx tsc app.ts --target ES6

cd ..
```
Проект использует CMake, который автоматически скачает нужные библиотеки (webview и json) на этапе конфигурации.
```bash
# Создаем папку для сборки
mkdir build
cd build

# Конфигурируем и собираем проект
cmake ..
cmake --build .
```
Запуск:
```bash
./SysMon # в папке build
```