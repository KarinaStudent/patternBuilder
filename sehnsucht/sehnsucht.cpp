#include <iostream>
#include <string>
#include <vector>
using namespace std;

//Паттерны проектирования - билдер

/*  Почему builder лучше конструктора:
Возможность быстрой визуальной разработки интерфейса приложений.
Автоматическая генерация кода программы.
Возможность создавать собственные компоненты.
Доступ к библиотеке визуальных компонентов.
*/

class Burger
{
private:
    string bun;
    int countBun = 0;
    string patty;
    int countPatty = 0;
    string cheese;
    int countCheese = 0;
    string veggies;
    int countVeggies = 0;
    string sauce;
    int countSauce = 0;

    string drink;
public:
    void setBun(const string& bun)
    {
        countBun++;
        this->bun = bun;
        //надо будет сделать проверку на то, что булка одна и та же
    }
    void setPatty(const string& patty)
    {
        countPatty++;
        this->patty = patty;
    }
    void setCheese(const string& cheese)
    {
        countCheese++;
        this->cheese = cheese;
    }
    void setVeggies(const string& veggies)
    {
        countVeggies++;
        this->veggies = veggies;
    }
    void setSauce(const string& sauce)
    {
        countSauce++;
        this->sauce = sauce;
    }

    void setDrink(const string& drink)
    {
        this->drink = drink;
    }


    void showOrder() const 
    {
        cout << "Состав бургера: " << endl;
        cout << "\t- Булочка: " << "x" << countBun << " " << bun << endl;
        cout << "\t- Котлета: " << "x" << countPatty << " " << patty << endl;
        cout << "\t- Сыр: " << "x" << countCheese << " " << cheese << endl;
        cout << "\t- Овощи: " << "x" << countVeggies << " " << veggies << endl;
        cout << "\t- Соус: " << "x" << countSauce << " " << sauce << endl;
        cout << "\t- Напиток: " << drink << endl;
    }




};

class BurgerBuilder 
{
protected:
    Burger* burger = nullptr;   //создаём пустой указатель
public:
    virtual ~BurgerBuilder() {} //виртуальный деструктор
    void createBurger() { if (burger == nullptr) burger = new Burger(); }

    Burger* getBuger() { return burger; }

    virtual void buildBun() = 0;
    virtual void buildPatty() = 0;
    virtual void buildCheese() = 0;
    virtual void buildVeggies() = 0;
    virtual void buildSauce() = 0;

    virtual void buildDrink() = 0;

};


class ClassicBurger : public BurgerBuilder
{
public:
    void buildBun() override { burger->setBun("Классическая булка с кунжутом"); }
    void buildPatty() override { burger->setPatty("Говяжья котлета"); }
    void buildCheese() override { burger->setCheese("Чеддер"); }
    void buildVeggies() override { burger->setVeggies("Салат, помидор, огурец"); }
    void buildSauce() override { burger->setSauce("Майонез и кетчуп"); }

    void buildDrink() override { burger->setDrink("Кола"); }
};

class VeganBurger : public BurgerBuilder
{
public:
    void buildBun() override { burger->setBun("Цельнозерновая булка"); }
    void buildPatty() override { burger->setPatty("Котлета из сои"); }
    void buildCheese() override { burger->setCheese("Веганский сыр"); }
    void buildVeggies() override { burger->setVeggies("Авокадо, шпинат, грибы"); }
    void buildSauce() override { burger->setSauce("Веганский майонез и горчица"); }

    void buildDrink() override { burger->setDrink("Зелёный чай"); }
};

class SpicyBurger : public BurgerBuilder
{
public:
    void buildBun() override { burger->setBun("Острая булка с перцем"); }
    void buildPatty() override { burger->setPatty("Куриная котлета с чили"); }
    void buildCheese() override { burger->setCheese("Пеппер джек"); }
    void buildVeggies() override { burger->setVeggies("Халапеньо, лук, салат"); }
    void buildSauce() override { burger->setSauce("Острый соус"); }

    void buildDrink() override { burger->setDrink("Острый лимонад"); }
};


class Cashier
{
private:
    BurgerBuilder* builder;
public:
    void setBurger(BurgerBuilder* builder) { this->builder = builder; }
    Burger* assemble(bool extraVeggies)
    {
        builder->createBurger();    //создание самого бургера
        builder->buildBun();        //а потом накидываем начинку
        builder->buildPatty();
        builder->buildCheese();
        builder->buildVeggies();
        if(extraVeggies == true) { builder->buildVeggies(); }
        builder->buildSauce();
        
        builder->buildDrink();

        return builder->getBuger();
    }

};


int main()
{
    setlocale(LC_ALL, "ru");

    Cashier cashier;
    ClassicBurger classicBurger;
    cashier.setBurger(&classicBurger);
    Burger* classicBuilder = cashier.assemble(false);
    classicBuilder->showOrder();

    VeganBurger veganBurger;
    cashier.setBurger(&veganBurger);
    Burger* veganBuilder = cashier.assemble(true);  //проверка двойной порции овощей
    veganBuilder->showOrder();

    SpicyBurger spicyBurger;
    cashier.setBurger(&spicyBurger);
    Burger* spicyBuilder = cashier.assemble(false);
    spicyBuilder->showOrder();
    

    delete classicBuilder, veganBuilder;

}
