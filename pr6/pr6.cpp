#include <iostream>
#include <string>

struct EventSystem
{
    void (*handlers[100])();
    int count = 0;
};
void registerHandler(EventSystem& system, void(*handler)()) 
{
    if (system.count < 100) 
    {
        system.handlers[system.count] = handler;
        system.count++;
    }
}
void triggerEvent(const EventSystem& system) {
    for (int i = 0; i < system.count; i++)
    {
        system.handlers[i]();
    }
}
void onUserLogin() 
{
    std::cout << "Пользователь вошел в систему" << std::endl;
}
void onUserLogout()
{
    std::cout << "Пользователь вышел из системы" << std::endl;
}
void onError()
{
    std::cout << "Произошла ошибка" << std::endl;
}
int main() {
    setlocale(0, "rus");
    EventSystem system;
    registerHandler(system, onUserLogin);
    registerHandler(system, onUserLogout);
    registerHandler(system, onError);
    triggerEvent(system);
    std::cout << "-------------------" << std::endl;
    registerHandler(system, onUserLogin);
    registerHandler(system, onUserLogout);
    triggerEvent(system);
}