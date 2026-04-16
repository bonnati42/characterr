#include "character.h"
#include <cmath>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Реализация класса Characteristics
Characteristics::Characteristics() : strength(15), dexterity(14), constitution(13),
wisdom(12), intelligence(10), charisma(8), armorClass(12) {
}

Characteristics::Characteristics(int _strength, int _dexterity, int _constitution,
	int _wisdom, int _intelligence, int _charisma, int _armorClass)
{
	strength = _strength;
	dexterity = _dexterity;
	constitution = _constitution;
	wisdom = _wisdom;
	intelligence = _intelligence;
	charisma = _charisma;
	armorClass = _armorClass;
}

int Characteristics::CountModificator(int characteristic)
{
	return floor((characteristic - 10) / 2);
}

void Characteristics::PrintCharacteristics()
{
	cout << "---- Ваши текущие характеристики ----" << endl;
	cout << "Сила: " << strength << endl;
	cout << "Ловкость: " << dexterity << endl;
	cout << "Телосложение: " << constitution << endl;
	cout << "Интеллект: " << intelligence << endl;
	cout << "Мудрость: " << wisdom << endl;
	cout << "Харизма: " << charisma << endl;
	cout << "Класс доспехов: " << armorClass << endl;
}

// Конструкторы класса Character
Character::Character()
{
	name = "Безымянный";
	health = 10;
	maxHealth = health;
	healthFlasks = 3;
	damageFace = 4;
	specialCooldown = 0;
	gold = 10;
	uniqueAbilityDifficulty = 10;
	minion = nullptr;
	minionSpawned = false;
	appearance.skinColor = "Не выбран";
	appearance.hairColor = "Не выбран";
}

Character::Character(string _name, int _health, int _damageFace, int _specialCooldown,
	int _startGold, Character& _minion, int _uniqueAbilityDifficulty)
{
	name = _name;
	health = _health;
	damageFace = _damageFace;
	maxHealth = health;
	healthFlasks = 3;
	specialCooldown = _specialCooldown;
	minion = &_minion;
	uniqueAbilityDifficulty = _uniqueAbilityDifficulty;
	gold = _startGold;
	minionSpawned = false;
}

Character::Character(string _name, int _health, int _damageFace, int _specialCooldown,
	int _startGold)
{
	name = _name;
	health = _health;
	damageFace = _damageFace;
	maxHealth = health;
	healthFlasks = 3;
	specialCooldown = _specialCooldown;
	gold = _startGold;
	minion = nullptr;
	minionSpawned = false;
	appearance.skinColor = "Не выбран";
	appearance.hairColor = "Не выбран";
}

// GET методы
string Character::GetName() const { return name; }
int Character::GetHealth() const { return health; }
int Character::GetMaxHealth() const { return maxHealth; }
int Character::GetGold() const { return gold; }
int Character::GetDamageFace() const { return damageFace; }
int Character::GetSpecialCooldown() const { return specialCooldown; }
int Character::GetHealthFlasks() const { return healthFlasks; }
int Character::GetUniqueAbilityDifficulty() const { return uniqueAbilityDifficulty; }
Character* Character::GetMinion() const { return minion; }
bool Character::IsMinionSpawned() const { return minionSpawned; }
string Character::GetSkinColor() const { return appearance.skinColor; }
string Character::GetHairColor() const { return appearance.hairColor; }

// SET методы
void Character::SetHealth(int value)
{
	if (value >= 0 && value <= maxHealth)
		health = value;
	else if (value < 0)
		health = 0;
	else if (value > maxHealth)
		health = maxHealth;
}

void Character::SetGold(int value)
{
	if (value >= 0)
		gold = value;
	else
		gold = 0;
}

void Character::SetDamageFace(int value) { damageFace = value; }
void Character::SetSpecialCooldown(int value) { specialCooldown = value; }
void Character::SetHealthFlasks(int value)
{
	if (value >= 0)
		healthFlasks = value;
	else
		healthFlasks = 0;
}

void Character::SetUniqueAbilityDifficulty(int value) { uniqueAbilityDifficulty = value; }
void Character::SetMinion(Character* value) { minion = value; }
void Character::SetMinionSpawned(bool value) { minionSpawned = value; }
void Character::SetSkinColor(const string& color) { appearance.skinColor = color; }
void Character::SetHairColor(const string& color) { appearance.hairColor = color; }

// Публичные методы
void Character::PrintStatus()
{
	cout << name << " — HP: " << health << "/" << maxHealth;
	cout << " | Золото: " << gold << endl;
	cout << "На данный момент у " << name << " " << healthFlasks << " зелий лечения" << endl;
}

void Character::AddGold(int amount)
{
	if (amount > 0)
	{
		gold += amount;
		cout << name << " получает " << amount << " золота!" << endl;
	}
}

void Character::RemoveGold(int amount)
{
	if (amount > 0 && gold >= amount)
	{
		gold -= amount;
	}
	else if (amount > 0 && gold < amount)
	{
		cout << "Недостаточно золота для снятия!" << endl;
	}
}

bool Character::BuyItem(int cost)
{
	if (gold >= cost && cost > 0)
	{
		gold -= cost;
		cout << name << " купил предмет за " << cost << " золота!" << endl;
		return true;
	}
	else
	{
		cout << "Недостаточно золота! Нужно: " << cost << ", есть: " << gold << endl;
		return false;
	}
}

void Character::IncreaseHealth(int amount)
{
	if (amount > 0)
	{
		health += amount;
		if (health > maxHealth) health = maxHealth;
	}
}

void Character::DecreaseHealth(int amount)
{
	if (amount > 0)
	{
		health -= amount;
		if (health < 0) health = 0;
	}
}

int Character::RollDice(int faces)
{
	return rand() % faces + 1;
}

void Character::BasicAttack(Character& other)
{
	cout << name << " атакует " << other.GetName() << "..." << endl;
	int damageRoll = RollDice(damageFace);
	other.DecreaseHealth(damageRoll);
	cout << other.GetName() << " получает " << damageRoll << " урона!" << endl;
}

void Character::SpecialAttack()
{
	cout << name << " использует специальную атаку!" << endl;
}

void Character::ShowInventory()
{
	if (inventory.empty())
	{
		cout << "В инвентаре нет предметов!" << endl;
		return;
	}

	for (size_t i = 0; i < inventory.size(); i++)
	{
		cout << i + 1 << ". " << inventory[i].name << endl;
	}
}

void Character::Heal(int difficulty)
{
	if (healthFlasks <= 0)
	{
		cout << "У " << name << " нет зелий лечения!" << endl;
		return;
	}
	healthFlasks--;
	IncreaseHealth(maxHealth / 3);
	cout << name << " восстанавливает здоровье!" << endl;
}

bool Character::Flee(Character& other)
{
	int healthPercent = int((double(other.GetHealth()) / double(other.GetMaxHealth())) * 100);
	cout << name << " пытается убежать от " << other.GetName() << "..." << endl;
	return healthPercent < 50;
}

bool Character::CheckFleeSuccess(int difficulty)
{
	return true;
}