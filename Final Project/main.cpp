#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <Windows.h>
#pragma comment(lib, "Winmm.lib")

struct Item
{
	char ItemName[50];
	char itemDescription[100];
	int type;
	int value;
	int price;
	int quantity;
	int duration;
	int ammoType;
	Item* next;

};

struct Enemy
{
	char name[50];
	int health;
	int maxHealth;
	int physicalAttack;
	int soulAttack;
	int defense;
	int experienceReward;
	int goldReward;
	int level;
	bool isBoss;
	bool wasBalanced;
};

struct Player
{
	char name[50];
	int health;
	int maxHealth;
	int sanity;
	int attack;
	int defense;
	int soulDefense;
	int experience;
	int experienceToLevelUp;
	int level;
	int coins;
	bool isInCombat;
	bool canFaceFinalBoss;
	Item* inventory;

	Item* equippedWeapon;
	Item* equippedFireWeapon;
	Item* equippedArmor;
	Item* equippedSanityArmor;
};

struct Song
{
	char alias[50];
	char filename[200];
};

Song songs[20];
int songCount = 0;
char currentAlias[100] = "";
int currentPosition = 0;

Enemy enemyBases[45] = 
{
	// normal Enemies
	{"Ghost", 40, 40, 0, 8, 3, 30, 15, 1, false,false},
	{"Skeleton", 50, 50, 10, 0, 5, 20, 20, 1, false,false},
	{"Zombie", 50, 50, 12, 0, 7, 25, 25, 1, false,false},
	{"Freak", 53, 53, 9, 4, 6, 40, 30, 1, false,false},
	{"Stalker", 45, 45, 8, 3, 4, 35, 18, 1, false,false},
	{"Wailer", 35, 35, 0, 10, 2, 28, 20, 1, false,false},
	{"Crawler", 48, 48, 11, 0, 6, 26, 23, 1, false,false},
	{"Bloated", 60, 60, 13, 0, 8, 30, 25, 1, false,false},
	{"Scorched", 38, 38, 9, 5, 3, 33, 21, 1, false,false},
	{"Bleeder", 42, 42, 10, 2, 4, 30, 19, 1, false,false},
	{"Shambler", 55, 55, 18, 1, 6, 36, 24, 1, false,false},
	{"Leech", 40, 40, 7, 3, 3, 28, 20, 1, false,false},
	{"Lurker", 50, 50, 9, 2, 5, 32, 22, 1, false,false},
	{"Ghoul", 47, 47, 16, 0, 6, 30, 23, 1, false,false},
	{"Crawler Bride", 52, 52, 10, 1, 5, 35, 26, 1, false,false},
	{"Burned Woman", 44, 44, 8, 4, 4, 31, 20, 1, false,false},
	{"Shadow Man", 43, 43, 6, 6, 4, 29, 18, 1, false,false},
	{"Banshee", 41, 41, 0, 9, 3, 34, 22, 1, false,false},
	{"Disfigured", 58, 58, 13, 0, 7, 38, 27, 1, false,false},
	{"Crawler Nurse", 49, 49, 9, 3, 5, 32, 20, 1, false,false},
	{"Snatcher", 46, 46, 8, 4, 4, 31, 22, 1, false,false},
	{"Twisted Child", 37, 37, 6, 5, 3, 27, 17, 1, false,false},
	{"Dollface", 40, 40, 9, 2, 4, 30, 19, 1, false,false},
	{"Eyeless", 42, 42, 10, 1, 5, 33, 20, 1, false,false},
	{"Gravedigger", 56, 56, 12, 0, 6, 36, 24, 1, false,false},
	{"Faceless", 39, 39, 7, 5, 3, 29, 19, 1, false,false},
	{"Parasite Host", 54, 54, 11, 2, 7, 35, 25, 1, false,false},
	{"Mad Patient", 43, 43, 8, 3, 4, 30, 20, 1, false,false},
	{"Veiled Lady", 46, 46, 0, 7, 4, 33, 22, 1, false,false},
	{"Spiked Torso", 52, 52, 12, 0, 5, 35, 23, 1, false,false},

	// Mini-Bosses (10)
	{"The Grinner", 90, 90, 14, 4, 7, 60, 40, 3, false,false},
	{"Puppet Master", 100, 100, 10, 8, 6, 70, 50, 3, false,false},
	{"Bone Sorcerer", 85, 85, 6, 14, 5, 65, 45, 3, false,false},
	{"Butchered Giant", 110, 110, 18, 0, 9, 75, 55, 4, false,false},
	{"The Screamer", 95, 95, 8, 12, 6, 70, 48, 4, false,false},
	{"Parasite Queen", 100, 100, 13, 5, 7, 72, 53, 4, false,false},
	{"Mannequin", 90, 90, 11, 7, 6, 65, 42, 3, false,false},
	{"Broken Statue", 105, 105, 15, 0, 10, 78, 60, 4, false,false},
	{"Cursed Armor", 92, 92, 12, 4, 8, 68, 47, 3, false,false},
	{"Possessed Doctor", 98, 98, 13, 6, 7, 70, 50, 4, false,false},

	// Bosses (5)
	{"The Possessed", 150, 150, 20, 10, 10, 120, 100, 6, true,false},
	{"The Forgotten", 170, 170, 16, 14, 12, 130, 110, 6, true,false},
	{"The Watcher", 160, 160, 18, 12, 11, 125, 105, 6, true,false},
	{"Mother of Shadows", 180, 180, 15, 15, 13, 135, 115, 6, true,false},
	{"The First Patient", 200, 200, 22, 8, 14, 150, 120, 6, true,false}
};

Item* itemDatabase = nullptr;

struct Room
{
	char name[50];
	bool hasBeenCleared;
	Enemy enemy;
	int typeOfRoom; // 0 = empty room | 1 = enemy | 2 = store | 3 = loot | 4 = Lore | 5 = Boss

};

struct Map
{
	Room** rooms;
	int gamemode;
	int width;
	int height;
	int playerX;
	int playerY;
};

void SavePlayer(FILE* file, Player* player)
{
	fwrite(player->name, sizeof(char), 50, file);
	fwrite(&player->health, sizeof(int), 1, file);
	fwrite(&player->maxHealth, sizeof(int), 1, file);
	fwrite(&player->sanity, sizeof(int), 1, file);
	fwrite(&player->attack, sizeof(int), 1, file);
	fwrite(&player->defense, sizeof(int), 1, file);
	fwrite(&player->soulDefense, sizeof(int), 1, file);
	fwrite(&player->experience, sizeof(int), 1, file);
	fwrite(&player->experienceToLevelUp, sizeof(int), 1, file);
	fwrite(&player->level, sizeof(int), 1, file);
	fwrite(&player->coins, sizeof(int), 1, file);
	fwrite(&player->isInCombat, sizeof(bool), 1, file);
	fwrite(&player->canFaceFinalBoss, sizeof(bool),1, file);

	int inventoryCount = 0;
	Item* current = player->inventory;
	while (current != nullptr)
	{
		inventoryCount++;
		current = current->next;
	}
	fwrite(&inventoryCount, sizeof(int), 1, file);

	current = player->inventory;
	while (current != nullptr)
	{
		fwrite(current->ItemName, sizeof(char), 50, file);
		fwrite(current->itemDescription, sizeof(char), 100, file);
		fwrite(&current->type, sizeof(int), 1, file);
		fwrite(&current->value, sizeof(int), 1, file);
		fwrite(&current->price, sizeof(int), 1, file);
		fwrite(&current->quantity, sizeof(int), 1, file);
		fwrite(&current->duration, sizeof(int), 1, file);
		fwrite(&current->ammoType, sizeof(int), 1, file);
		current = current->next;
	}
	char emptyName[50] = { 0 };

	if (player->equippedWeapon != nullptr)
	{
		fwrite(player->equippedWeapon->ItemName, sizeof(char), 50, file);
	}
	else
	{
		fwrite(emptyName, sizeof(char), 50, file);
	}
	if (player->equippedFireWeapon != nullptr)
	{
		fwrite(player->equippedFireWeapon->ItemName, sizeof(char), 50, file);
	}
	else
	{
		fwrite(emptyName, sizeof(char), 50, file);
	}
	if (player->equippedArmor != nullptr)
	{
		fwrite(player->equippedArmor->ItemName, sizeof(char), 50, file);
	}
	else
	{
		fwrite(emptyName, sizeof(char), 50, file);
	}
	if (player->equippedSanityArmor != nullptr)
	{
		fwrite(player->equippedSanityArmor->ItemName, sizeof(char), 50, file);
	}
	else
	{
		fwrite(emptyName, sizeof(char), 50, file);
	}
}

void LoadPlayer(FILE* file, Player* player)
{
	fread(player->name, sizeof(char), 50, file);
	fread(&player->health, sizeof(int), 1, file);
	fread(&player->maxHealth, sizeof(int), 1, file);
	fread(&player->sanity, sizeof(int), 1, file);
	fread(&player->attack, sizeof(int), 1, file);
	fread(&player->defense, sizeof(int), 1, file);
	fread(&player->soulDefense, sizeof(int), 1, file);
	fread(&player->experience, sizeof(int), 1, file);
	fread(&player->experienceToLevelUp, sizeof(int), 1, file);
	fread(&player->level, sizeof(int), 1, file);
	fread(&player->coins, sizeof(int), 1, file);
	fread(&player->isInCombat, sizeof(bool), 1, file);
	fread(&player->canFaceFinalBoss, sizeof(bool), 1, file);

	int inventoryCount;
	fread(&inventoryCount, sizeof(int), 1, file);

	player->inventory = nullptr;
	Item* last = nullptr;

	for (int i = 0; i < inventoryCount; i++)
	{
		Item* newItem = (Item*)malloc(sizeof(Item));
		fread(newItem->ItemName, sizeof(char), 50, file);
		fread(newItem->itemDescription, sizeof(char), 100, file);
		fread(&newItem->type, sizeof(int), 1, file);
		fread(&newItem->value, sizeof(int), 1, file);
		fread(&newItem->price, sizeof(int), 1, file);
		fread(&newItem->quantity, sizeof(int), 1, file);
		fread(&newItem->duration, sizeof(int), 1, file);
		fread(&newItem->ammoType, sizeof(int), 1, file);
		newItem->next = nullptr;

		if (last == nullptr)
		{
			player->inventory = newItem;
		}
		else
		{
			last->next = newItem;
		}
		last = newItem;
	}

	char equippedName[50];

	fread(equippedName, sizeof(char), 50, file);
	player->equippedWeapon = nullptr;
	if (equippedName[0] != '\0')
	{
		Item* current = player->inventory;
		while (current)
		{
			if (strcmp(current->ItemName, equippedName) == 0)
			{
				player->equippedWeapon = current;
				break;
			}
			current = current->next;
		}
	}

	fread(equippedName, sizeof(char), 50, file);
	player->equippedFireWeapon = nullptr;
	if (equippedName[0] != '\0')
	{
		Item* current = player->inventory;
		while (current)
		{
			if (strcmp(current->ItemName, equippedName) == 0)
			{
				player->equippedFireWeapon = current;
				break;
			}
			current = current->next;
		}
	}

	fread(equippedName, sizeof(char), 50, file);
	player->equippedArmor = nullptr;
	if (equippedName[0] != '\0')
	{
		Item* current = player->inventory;
		while (current)
		{
			if (strcmp(current->ItemName, equippedName) == 0)
			{
				player->equippedArmor = current;
				break;
			}
			current = current->next;
		}
	}

	fread(equippedName, sizeof(char), 50, file);
	player->equippedSanityArmor = nullptr;
	if (equippedName[0] != '\0')
	{
		Item* current = player->inventory;
		while (current)
		{
			if (strcmp(current->ItemName, equippedName) == 0)
			{
				player->equippedSanityArmor = current;
				break;
			}
			current = current->next;
		}
	}
}

void SaveGame(Player* player, Map* map)
{
	FILE* file;
	fopen_s(&file, "SaveGame.txt", "wb");
	if (!file)
	{
		printf("Error saving game.\n");
		return;
	}

	fwrite(&map->playerX, sizeof(int), 1, file);
	fwrite(&map->playerY, sizeof(int), 1, file);

	fwrite(&map->gamemode, sizeof(int), 1, file);

	for (int i = 0; i < map->height; i++)
	{
		for (int j = 0; j < map->width; j++)
		{
			fwrite(&map->rooms[i][j], sizeof(Room), 1, file);
		}
	}

	SavePlayer(file, player);
	fclose(file);
	printf("Game saved successfully.\n");
	system("pause");
}

int Distance(int x1, int y1, int x2, int y2)
{
	return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance calculation

}

int IsStoreNearby(Map map, int x, int y)
{
	for (int i = 0; i < map.height; i++)
	{
		for (int j = 0; j < map.width; j++)
		{
			if (map.rooms[i][j].typeOfRoom == 2)
			{
				if (Distance(x, y, j, i) < 5)
				{
					return 1;
				}
			}
		}
	}
	return 0;
}

Map CreateMap(int width, int height)
{
	Map map;
	map.width = width;
	map.height = height;
	map.playerX = 0;
	map.playerY = 0;

	map.rooms = (Room**)malloc(height * sizeof(struct Room*));

	for (int y = 0; y < height; y++)
	{
		map.rooms[y] = (Room*)malloc(width * sizeof(struct Room));

		for (int x = 0; x < width; x++)
		{
			strcpy_s(map.rooms[y][x].name, sizeof(map.rooms[y][x].name), "Unknown Room");
			map.rooms[y][x].hasBeenCleared = false;
			map.rooms[y][x].typeOfRoom = 0;
		}
	}

	return map;


}

Map LoadGame(Player* player)
{
	FILE* file;
	fopen_s(&file, "SaveGame.txt", "rb");

	Map map = { 0 };
	if (!file)
	{
		printf("Error loading game.\n");
		return map;
	}

	int playerX, playerY;
	fread(&playerX, sizeof(int), 1, file);
	fread(&playerY, sizeof(int), 1, file);

	int gamemode;
	fread(&gamemode, sizeof(int), 1, file);

	if (gamemode == 1)
	{
		map = CreateMap(5, 5);
	}	
	else if (gamemode == 2)
	{
		map = CreateMap(11, 11);
	}
	else if (gamemode == 3)
	{
		map = CreateMap(21, 21);
	}
	else
	{
		printf("Invalid game mode in save file!\n");
		fclose(file);
		return map;
	}

	map.gamemode = gamemode;
	map.playerX = playerX;
	map.playerY = playerY;

	for (int i = 0; i < map.height; i++)
	{
		for (int j = 0; j < map.width; j++)
		{
			fread(&map.rooms[i][j], sizeof(Room), 1, file);
		}
	}

	LoadPlayer(file, player);
	fclose(file);
	printf("Game loaded successfully.\n");
	system("pause");

	return map;
}

void GenerateMapContent(Map* map)
{
	bool storeExists = false;

	for (int y = 0; y < map->height; y++)
	{
		for (int x = 0; x < map->width; x++)
		{
			// Sala do boss
			if (x == map->width / 2 && y == map->height / 2)
			{
				map->rooms[y][x].typeOfRoom = 5;
				strcpy_s(map->rooms[y][x].name, sizeof(map->rooms[y][x].name), "The Sealed Chamber");
				Enemy BossEnemy = enemyBases[40 + (rand() % 5)];
				BossEnemy.isBoss = true;
				map->rooms[y][x].enemy = BossEnemy;
				continue; // doesnt let the other if statments happen
			}

			int chance = rand() % 100;

			if (chance < 60)
			{
				map->rooms[y][x].typeOfRoom = 1; // Sala dos inimigos
				strcpy_s(map->rooms[y][x].name, sizeof(map->rooms[y][x].name), "Hostile Zone");
				int roll = rand() % 100;
				Enemy enemy;

				if (roll < 85)
				{
					enemy = enemyBases[rand() % 30];
				}
				else
				{
					enemy = enemyBases[30 + rand() % 10];
				}
				map->rooms[y][x].enemy = enemy;
			}
			else if (chance < 80 && !IsStoreNearby(*map, x, y))
			{
				map->rooms[y][x].typeOfRoom = 2; // Sala da Store
				strcpy_s(map->rooms[y][x].name, sizeof(map->rooms[y][x].name), "Dim Spirit Store");
				storeExists = true;
			}
			else if (chance < 90)
			{
				map->rooms[y][x].typeOfRoom = 3; // Sala de Loot
				strcpy_s(map->rooms[y][x].name, sizeof(map->rooms[y][x].name), "Forgotten Supply Room");
			}
			else if (chance < 100)
			{
				map->rooms[y][x].typeOfRoom = 4; // Sala com Lore
				strcpy_s(map->rooms[y][x].name, sizeof(map->rooms[y][x].name), "Chamber of Whispers");
			}
		}
	}

	if (storeExists != true)
	{
		int x;
		int y;
		do
		{
			x = rand() % map->width;
			y = rand() % map->height;

		} while (map->rooms[y][x].typeOfRoom == 5);

		map->rooms[y][x].typeOfRoom = 2;
		strcpy_s(map->rooms[y][x].name, sizeof(map->rooms[y][x].name), "Dim Spirit Store");
	}


}

void CleanBuffer() 
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

void PressToContinue()
{
	system("pause>nul");
}

bool CanPlaceStore(Map* map, int x, int y)
{
	for (int dy = -2; dy <= 2; dy++)
	{
		for (int dx = -2; dx <= 2; dx++)
		{
			int nx = x + dx;
			int ny = y + dy;
			if (nx >= 0 && ny >= 0 && nx < map->width && ny < map->height)
			{
				if (map->rooms[ny][nx].typeOfRoom == 2)
				{
					return false;
				}
			}
		}
	}
	return true;
}

int LoadSongsFromFile(const char* filename)
{
	FILE* file = nullptr;
	if (fopen_s(&file, filename, "r") != 0)
	{
		printf("Failed to open %s\n", filename);
		return 0;
	}

	songCount = 0;
	while (songCount < 20)
	{
		char alias[100];
		char path[150];

		if (fgets(alias, sizeof(alias), file) == nullptr)
		{
			break;
		}
		alias[strcspn(alias, "\r\n")] = 0;

		if (fgets(path, sizeof(path), file) == nullptr)
		{
			break;
		}
		path[strcspn(path, "\r\n")] = 0;

		strcpy_s(songs[songCount].alias, alias);
		strcpy_s(songs[songCount].filename, path);
		songCount++;
	}

	fclose(file);
	return songCount;
}

int GetCurrentMusicPosition()
{
	if (strlen(currentAlias) == 0)
		return 0;

	char cmd[128];
	char buffer[128];
	sprintf_s(cmd, "status %s position", currentAlias);
	mciSendStringA(cmd, buffer, sizeof(buffer), NULL);
	return atoi(buffer);
}

void PlayMusicFromAliasAtPosition(const char* alias, int position)
{
	for (int i = 0; i < songCount; i++)
	{
		if (strcmp(songs[i].alias, alias) == 0)
		{
			char cmd[300];


			if (strlen(currentAlias) > 0)
			{
				sprintf_s(cmd, "stop %s", currentAlias);
				mciSendStringA(cmd, NULL, 0, NULL);
				sprintf_s(cmd, "close %s", currentAlias);
				mciSendStringA(cmd, NULL, 0, NULL);
			}

			// Abre e toca a música da posição informada
			sprintf_s(cmd, "open \"%s\" type mpegvideo alias %s", songs[i].filename, songs[i].alias);
			mciSendStringA(cmd, NULL, 0, NULL);
			sprintf_s(cmd, "play %s from %d repeat", songs[i].alias, position);
			mciSendStringA(cmd, NULL, 0, NULL);

			strcpy_s(currentAlias, songs[i].alias);
			currentPosition = position;
			return;
		}
	}
	printf("Alias '%s' not found.\n", alias);
}

void PlayMusicByAlias(const char* alias)
{
	for (int i = 0; i < songCount; i++)
	{
		if (strcmp(songs[i].alias, alias) == 0)
		{
			char cmd[300];

			// Stop and close current music if playing
			if (strlen(currentAlias) > 0)
			{
				sprintf_s(cmd, "stop %s", currentAlias);
				mciSendStringA(cmd, NULL, 0, NULL);
				sprintf_s(cmd, "close %s", currentAlias);
				mciSendStringA(cmd, NULL, 0, NULL);
			}

			// Open and play new music
			sprintf_s(cmd, "open \"%s\" type mpegvideo alias %s", songs[i].filename, songs[i].alias);
			mciSendStringA(cmd, NULL, 0, NULL);
			sprintf_s(cmd, "play %s repeat", songs[i].alias);
			mciSendStringA(cmd, NULL, 0, NULL);

			strcpy_s(currentAlias, sizeof(currentAlias), songs[i].alias);
			currentPosition = 0;
			return;
		}
	}

	printf("Alias '%s' not found.\n", alias);
}

void StopMusic() 
{
	PlaySound(NULL, 0, 0);
}

Item* CreateItem(char itemName[], char description[], int type, int value, int price, int quantity, int duration, int ammoType)
{
	Item* newItem = (Item*)malloc(sizeof(Item));;
	if (newItem != nullptr)
	{
		strcpy_s(newItem->ItemName, itemName);
		strcpy_s(newItem->itemDescription, description);
		newItem->type = type;
		newItem->value = value;
		newItem->price = price;
		newItem->quantity = quantity;
		newItem->duration = duration;
		newItem->ammoType = ammoType;
		newItem->next = nullptr;
	}

	return newItem;

}

Item* FindItemInDatabase(const char* itemName)
{
	Item* current = itemDatabase;
	while (current != nullptr)
	{
		if (strcmp(current->ItemName, itemName) == 0)
		{
			Item* newItem = CreateItem(current->ItemName,current->itemDescription,current->type,current->value,current->price,1,current->duration,current->ammoType);
			return newItem;
		}
		current = current->next;
	}
	return nullptr;
}

Item* LoadItemDatabase(const char* filename)
{
	FILE* file = nullptr;
	int errorCode = fopen_s(&file, filename, "r");
	if (errorCode != 0)
	{
		printf("Failed to open item database file.\n");
		return nullptr;
	}

	Item* head = nullptr;
	Item* tail = nullptr;

	char line[256];

	while (fgets(line, sizeof(line), file) != nullptr)
	{
		char itemName[50], description[100];
		int type, value, price, quantity, duration, ammoType;

		line[strcspn(line, "\n")] = '\0';

		int scanned = sscanf_s(line, " %49[^,],%99[^,],%d,%d,%d,%d,%d,%d",itemName, (unsigned)50,description, (unsigned)100,&type, &value, &price, &quantity, &duration, &ammoType);
		if (scanned == 8)
		{
			Item* newItem = CreateItem(itemName, description, type, value, price, quantity, duration, ammoType);

			if (head == nullptr)
			{
				head = newItem;
				tail = newItem;
			}
			else
			{
				tail->next = newItem;
				tail = newItem;
			}
		}
		else
		{
			printf("Invalid line format in item database: %s\n", line);
		}
	}

	fclose(file);
	return head;
}

void AddNewItemToInventory(Item** inventory, Item* newItem)
{
	if (newItem == nullptr)
		return;

	Item* current = *inventory;
	while (current != nullptr)
	{
		if (strcmp(current->ItemName, newItem->ItemName) == 0 && current->type == newItem->type)
		{
			current->quantity += newItem->quantity;
			free(newItem);
			return;
		}
		current = current->next;
	}
	newItem->next = nullptr;
	if (*inventory == nullptr)
	{
		*inventory = newItem;
	}
	else
	{
		current = *inventory;
		while (current->next != nullptr)
		{
			current = current->next;
		}
		current->next = newItem;
	}
}

Player CreatePlayer(char name[])
{
	Player newPlayer;
	strcpy_s(newPlayer.name, name);
	newPlayer.attack = 12;
	newPlayer.defense = 6;
	newPlayer.soulDefense = 0;
	newPlayer.experience = 0;
	newPlayer.experienceToLevelUp = 10;
	newPlayer.coins = 25;
	newPlayer.health = 40;
	newPlayer.maxHealth = 40;
	newPlayer.sanity = 100;
	newPlayer.level = 1;
	newPlayer.inventory = nullptr;
	newPlayer.equippedFireWeapon = nullptr;
	newPlayer.equippedWeapon = nullptr;
	newPlayer.equippedArmor = nullptr;
	newPlayer.equippedSanityArmor = nullptr;
	newPlayer.isInCombat = false;
	newPlayer.canFaceFinalBoss = false;

	return newPlayer;

}

void GameOver()
{
	exit(0);
}

void RemoveZeroQuantityItems(Player* player)
{
	Item** head = &player->inventory;

	if (head == nullptr || *head == nullptr)
	{
		return;
	}

	while (*head != nullptr && (*head)->quantity == 0)
	{
		Item* temp = *head;
		*head = (*head)->next;
		free(temp);
	}

	Item* current = *head;

	while (current != nullptr && current->next != nullptr)
	{
		if (current->next->quantity == 0)
		{
			Item* temp = current->next;
			current->next = current->next->next;
			free(temp);
		}
		else
		{
			current = current->next;
		}
	}
}

void UseCombatItem(Player* player, Item* item, Enemy* enemy)
{
	if (item->type != 8 || item->quantity <= 0)
	{
		printf("This item can't be used!\n");
		return;
	}

	printf("You used %s!\n", item->ItemName);
	int damage = item->value;
	printf("The enemy took %d damage!\n", damage);

	enemy->health -= damage;
	if (enemy->health < 0) enemy->health = 0;

	item->quantity--;

	if (item->quantity == 0)
	{
		printf("You used your last %s.\n", item->ItemName);
		RemoveZeroQuantityItems(player);
	}
}

int calculateFireWeaponDamage(Player* player)
{
	printf("\n");
	if (player->equippedFireWeapon == nullptr)
	{
		printf("You don't have a firearm equipped!\n");
		return 0;
	}

	Item* fireWeapon = player->equippedFireWeapon;
	int ammoType = fireWeapon->ammoType;

	Item* current = player->inventory;
	while (current != nullptr)
	{
		if (current->type == 10 && current->ammoType == ammoType && current->quantity > 0)
		{
			break;
		}
		current = current->next;
	}

	if (current == nullptr)
	{
		printf("No compatible ammo for your firearm!\n");
		return 0;
	}

	int roll = (rand() % 100) + 1;
	float critMultiplier = 0.0f;

	if (roll <= 5)
	{
		printf("You missed the shot!\n");
		return 0;
	}
	else if (roll <= 15)
	{
		critMultiplier = 3.0f;
		printf("Critical hit! You shot the enemy in the head!\n");
	}
	else if (roll <= 35)
	{
		critMultiplier = 2.0f;
		printf("Critical hit! You shot the enemy in a vital spot!\n");
	}
	else if (roll <= 70)
	{
		critMultiplier = 1.5f;
		printf("You hit the enemy's torso!\n");
	}
	else
	{
		critMultiplier = 1.1f;
		printf("You hit the enemy's limb!\n");
	}

	current->quantity--;
	printf("Ammo used: 1. Remaining: %d\n", current->quantity);
	if (current->quantity == 0)
	{
		RemoveZeroQuantityItems(player);
	}

	int baseDamage = fireWeapon->value;
	int damage = 0;

	if (ammoType == 1) // Normal Pistol
	{
		damage = (int)(baseDamage * critMultiplier);
	}
	else if (ammoType == 2) // Magnum
	{
		damage = (int)(baseDamage * 1.4f * critMultiplier);
		printf("The Magnum's roar breaks the silence, devastating your target!\n");
	}
	else if (ammoType == 3) // Shotgun
	{
		damage = (int)((baseDamage + (rand() % 10)) * critMultiplier);
		printf("You unleash a powerful blast!\n");
	}
	else if (ammoType == 4) // Sniper
	{
		damage = (int)(baseDamage * 1.2f * critMultiplier);
		printf("You hear the echo of your deadly shot... It's a clean and lethal strike.\n");
	}
	else
	{
		damage = (int)(baseDamage * critMultiplier);
	}

	return damage;
}

int calculateDamage(int baseDamage, int baseDefense, bool isCritical)
{
	if (isCritical == true)
	{
		return baseDamage;
	}
	int finalDamage = baseDamage - baseDefense;
	if (finalDamage < 0)
	{
		finalDamage = 1;
	}
	return finalDamage;
}

Enemy BalanceEnemyPower(Enemy enemy, Player player)
{
	int health;
	if (enemy.health != enemy.maxHealth)
	{
		health = enemy.health;
	}
	Enemy BalancedEnemy = enemy;
	int levelDiference = player.level - BalancedEnemy.level;

	if (levelDiference > 3)
	{
		levelDiference = 3;
	}
	else if (levelDiference < -2)
	{
		levelDiference = -2;
	}

	BalancedEnemy.level += levelDiference;
	if (BalancedEnemy.level < 1)
	{
		BalancedEnemy.level = 1;
	}
	float scale = 1.0f + 0.1f * player.level;

	if (scale > 2)
	{
		scale = 2;
	}


	BalancedEnemy.maxHealth = (int)(BalancedEnemy.maxHealth * scale);
	BalancedEnemy.health = BalancedEnemy.maxHealth;
	BalancedEnemy.physicalAttack = (int)(BalancedEnemy.physicalAttack * scale);
	BalancedEnemy.soulAttack = (int)(BalancedEnemy.soulAttack * scale);
	BalancedEnemy.defense = (int)(BalancedEnemy.defense * scale);
	BalancedEnemy.experienceReward = (int)(BalancedEnemy.experienceReward * scale);
	BalancedEnemy.goldReward = (int)(BalancedEnemy.goldReward * scale);


	if (BalancedEnemy.isBoss == true)
	{
		// Buff fixo extra para chefes
		BalancedEnemy.maxHealth += 25;
		BalancedEnemy.health = BalancedEnemy.maxHealth;
		BalancedEnemy.physicalAttack += 7;
		BalancedEnemy.soulAttack += 7;
		BalancedEnemy.defense += 4;
		BalancedEnemy.experienceReward += 40;
		BalancedEnemy.goldReward += 25;
	}

	if (enemy.health != enemy.maxHealth)
	{
		BalancedEnemy.health = health;
	}
	return BalancedEnemy;
}

void printBar(int current, int max, int barSize) 
{
	int filled = (current * barSize) / max;
	for (int i = 0; i < barSize; i++) 
	{
		if (i < filled)
		{
			printf("#");
		}
		else
		{
			printf(" ");
		}
	}
}

Item* EquipItem(Player* player, Item* itemToEquip)
{
	if (itemToEquip == nullptr)
	{
		return nullptr;
	}

	Item* oldEquipped = nullptr;

	if (itemToEquip->type == 1)
	{
		oldEquipped = player->equippedWeapon;
		if (oldEquipped != nullptr)
		{
			player->attack -= oldEquipped->value;
		}
		player->equippedWeapon = itemToEquip;
		player->attack += itemToEquip->value;
			
	}
	else if (itemToEquip->type == 2)
	{
		oldEquipped = player->equippedFireWeapon;
		player->equippedFireWeapon = itemToEquip;
	}
	else if (itemToEquip->type == 6)
	{
		oldEquipped = player->equippedArmor;
		if (oldEquipped != nullptr)
		{
			player->defense -= oldEquipped->value;
		}
		player->equippedArmor = itemToEquip;
		player->defense += itemToEquip->value;
	}
	else if (itemToEquip->type == 7)
	{
		oldEquipped = player->equippedSanityArmor;
		if (oldEquipped != nullptr)
		{
			player->soulDefense -= oldEquipped->value;
		}
		player->equippedSanityArmor = itemToEquip;
		player->soulDefense += itemToEquip->value;
	}
	else
	{
		return nullptr;
	}

	if (oldEquipped != nullptr)
	{
		printf("Unequipped item: %s\n", oldEquipped->ItemName);
	}


	printf("Item: %s was equipped\n", itemToEquip->ItemName);
	return oldEquipped;

}

void DisplayPlayer(Player player)
{
	printf("======== %s ========\n", player.name);
	printf("Level: %i\n", player.level);
	printf("Health: %i / %i [", player.health, player.maxHealth);
	printBar(player.health, player.maxHealth, 20);
	printf("]\n");
	printf("Sanity: %i / 100 [", player.sanity);
	printBar(player.sanity, 100, 20);
	printf("]\n");
	printf("Attack: %i\n", player.attack);
	printf("Def: %i\n", player.defense);
	printf("Soul Def: %i\n", player.soulDefense);
	printf("XP: %i / %i\n", player.experience, player.experienceToLevelUp);
	printf("Coins: %i\n", player.coins);

	printf("Equipped Weapon: %s\n", player.equippedWeapon ? player.equippedWeapon->ItemName : "None");
	printf("Equipped FireWeapon: %s\n", player.equippedFireWeapon ? player.equippedFireWeapon->ItemName : "None");
	printf("Equipped Armor: %s\n", player.equippedArmor ? player.equippedArmor->ItemName : "None");
	printf("Equipped Soul Armor: %s\n", player.equippedSanityArmor ? player.equippedSanityArmor->ItemName : "None");
	

}

void EndGame(Player* player, Enemy* enemy)
{
	StopMusic();
	PlayMusicByAlias("ENDGAME");
	printf("The moment %s fell to the ground, everything stopped...\n", enemy->name);
	PressToContinue();
	printf("All evil from the house had been instantly banished to the paranomal realm...\n");
	PressToContinue();
	printf("The world had been saved....\n");
	PressToContinue();
	printf("For now......\n");
	PressToContinue();


	DisplayPlayer(*player);
}

void LevelUpPlayer(Player* player)
{
	player->level += 1;
	player->maxHealth += 5;
	player->health = player->maxHealth;
	if (player->experience > player->experienceToLevelUp)
	{
		player->experience -= player->experienceToLevelUp;
	}
	else
	{
		player->experience = 0;
	}
	player->attack += 2;
	player->defense += 1;
	player->experienceToLevelUp += ((player->level / 10) * 5) + 5;
	printf("\n========== LEVEL UP! ==========\n");
	DisplayPlayer(*player);
}

void HealPlayer(Player* player, Item* healingItem)
{
	if (healingItem->type == 3)
	{
		if (player->health + healingItem->value > player->maxHealth)
		{
			player->health = player->maxHealth;
		}
		else
		{
			player->health += healingItem->value;
		}
		printf("Healed: %i HP\n", healingItem->value);
		printf("HP: %i/%i\n", player->health, player->maxHealth);
	}
	else if (healingItem->type == 4)
	{
		if (player->sanity + healingItem->value > 100)
		{
			player->sanity = 100;
		}
		else
		{
			player->sanity += healingItem->value;
		}
		printf("Sanity healed: %i SP\n", player->sanity);
		printf("SP: %i/100\n", player->sanity);
	}

	healingItem->quantity--;
	if (healingItem->quantity <= 0)
	{
		printf("The item %s was used up and removed from your inventory.\n", healingItem->ItemName);
		RemoveZeroQuantityItems(player);
	}
}

void PrintInventory(Player* player)
{

	if (player->inventory == nullptr)
	{
		printf("Inventory is empty.\n");
		PressToContinue();
		system("cls");
		return;
	}

	Item* current = player->inventory;
	int itemNumber = 1;

	printf("========= INVENTORY =========\n");
	while (current != nullptr)
	{
		if (current->type == 1 || current->type == 2)
		{
			printf("%i: %s | %s | Damage: %i\n", itemNumber, current->ItemName, current->itemDescription, current->value);
		}
		else if (current->type == 3)
		{
			printf("%i: %s | %s | Quantity: %i | Heal aumount: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, current->value);
		}
		else if (current->type == 4)
		{
			printf("%i: %s | %s | Quantity: %i | Sanity heal aumount: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, current->value);
		}
		else if (current->type == 5)
		{
			printf("%i: %s | %s\n", itemNumber, current->ItemName, current->itemDescription);
		}
		else if (current->type == 6)
		{
			printf("%i: %s | %s | Armor protection: %i\n", itemNumber, current->ItemName, current->itemDescription, current->value);
		}
		if (current->type == 7)
		{
			printf("%i: %s | %s | Soul protection: %i\n", itemNumber, current->ItemName, current->itemDescription, current->value);
		}
		else if (current->type == 8)
		{
			printf("%i: %s | %s | Quantity: %i |Damage: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, current->value);
		}
		else if (current->type == 9)
		{
			printf("%i: %s | %s | Quantity: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity);
		}
		else if (current->type == 10)
		{
			char ammoType[30] = "";
			if (current->ammoType == 1)
			{
				strcpy_s(ammoType, "Handgun");
			}
			else if (current->ammoType == 2)
			{
				strcpy_s(ammoType, "Flare Bullets");
			}
			else if (current->ammoType == 3)
			{
				strcpy_s(ammoType, "Shotgun");
			}
			else if (current->ammoType == 4)
			{
				strcpy_s(ammoType, "Sniper Rifle");
			}
			printf("%i: %s | %s | Quantity: %i | Gun type: %s\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, ammoType);
		}
		current = current->next;
		itemNumber++;
	}


	int chosenItem;
	do
	{
		printf("Chose an item to interact (chosing 0 will return)\n");
		scanf_s("%i", &chosenItem);
		if (chosenItem == 0)
		{
			printf("Returning...\n");
			PressToContinue();
			system("cls");
			return;
		}
		current = player->inventory;
		int count = 1;
		while (current != nullptr && count < chosenItem)
		{
			current = current->next;
			count++;
		}

		if (current == nullptr)
		{
			printf("Invalid item!\n");
		}

	} while (chosenItem < 0 || current == nullptr);



	int input = 0;
	do
	{
		printf("You selected: %s\n", current->ItemName);
		printf("1: Equip an Item\n");
		printf("2: Use an Item\n");
		printf("3: Return\n");
		scanf_s("%i", &input);
		if (input > 3 || input < 1)
		{
			printf("Command unavailable\n");
		}
	} while (input > 3 || input < 1);

	if (input == 1)
	{
		if (current->type == 1 || current->type == 2 || current->type == 6 || current->type == 7)
		{
			EquipItem(player, current);
			PressToContinue();
		}
		else
		{
			printf("This item can't be equipped! Returning....\n");
			system("pause");
			PressToContinue();
			system("cls");
			return;
		}
	}
	else if (input == 2)
	{
		if (current->type == 3 || current->type == 4)
		{
			HealPlayer(player, current);
			PressToContinue();
		}
		else if (current->type == 5)
		{
			printf("Special Items can't be used!\n");
			PressToContinue();
		}
		else if (current->type == 8)
		{

			printf("This item can only be used in combat!\n");
			PressToContinue();
		}
		else if (current->type == 9)
		{

		}
		else if (current->type == 10)
		{
			printf("You can't use the ammunition by itself!\n");
			PressToContinue();
		}
		else if (player->sanity < 20 && current->type == 2)
		{
			int endEverything = 0;
			printf("This is a painless end....\n");
			PressToContinue();
			printf("End everything?\n");
			PressToContinue();
			printf("1: Yes\n");
			printf("2: No");
			scanf_s("%i", &endEverything);
			while (endEverything > 2 || endEverything < 1)
			{
				printf("Invalid option.... try again\n");
				scanf_s("%i", &endEverything);
			}
			if (endEverything == 1)
			{
				printf("The weight of your actions finally caught to you....\n");
				PressToContinue();
				printf("You can't see the light in the end of the tunnel, there is no salvation anymore...\n");
				PressToContinue();
				printf("The only option remaining is to end it all...\n");
				PressToContinue();
				printf("You get your trustworthy gun and a bullet you find in the ground to...\n");
				PressToContinue();
				GameOver();
			}
			else if (endEverything == 2)
			{
				system("pause");
				PressToContinue();
				system("cls");
				return;

			}
		}
		else
		{
			printf("This item can't be used!\n");
			PressToContinue();
		}
	}
	else if (input == 3)
	{
		printf("Returning....\n");
		PressToContinue();
		system("cls");
		return;
	}


}

void PrintInventoryInCombat(Player* player, Enemy* enemy)
{

	if (player->inventory == nullptr)
	{
		printf("Inventory is empty.\n");
		return;
	}

	Item* current = player->inventory;
	int itemNumber = 1;

	printf("========= INVENTORY =========\n");
	while (current != nullptr)
	{
		if (current->type == 1 || current->type == 2)
		{
			printf("%i: %s | %s | Damage: %i\n", itemNumber, current->ItemName, current->itemDescription, current->value);
		}
		else if (current->type == 3)
		{
			printf("%i: %s | %s | Quantity: %i | Heal aumount: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, current->value);
		}
		else if (current->type == 4)
		{
			printf("%i: %s | %s | Quantity: %i | Sanity heal aumount: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, current->value);
		}
		else if (current->type == 5)
		{
			printf("%i: %s | %s\n", itemNumber, current->ItemName, current->itemDescription);
		}
		else if (current->type == 6)
		{
			printf("%i: %s | %s | Armor protection: %i\n", itemNumber, current->ItemName, current->itemDescription, current->value);
		}
		if (current->type == 7)
		{
			printf("%i: %s | %s | Soul protection: %i\n", itemNumber, current->ItemName, current->itemDescription, current->value);
		}
		else if (current->type == 8)
		{
			printf("%i: %s | %s | Quantity: %i |Damage: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, current->value);
		}
		else if (current->type == 9)
		{
			printf("%i: %s | %s | Quantity: %i\n", itemNumber, current->ItemName, current->itemDescription, current->quantity);
		}
		else if (current->type == 10)
		{
			char ammoType[30] = "";
			if (current->ammoType == 1)
			{
				strcpy_s(ammoType, "Handgun");
			}
			else if (current->ammoType == 2)
			{
				strcpy_s(ammoType, "Shotgun");
			}
			else if (current->ammoType == 3)
			{
				strcpy_s(ammoType, "Sniper");
			}
			else if (current->ammoType == 4)
			{
				strcpy_s(ammoType, "Machine Gun");
			}
			printf("%i: %s | %s | Quantity: %i | Gun type: %s\n", itemNumber, current->ItemName, current->itemDescription, current->quantity, ammoType);
		}
		current = current->next;
		itemNumber++;
	}


	int chosenItem;
	do
	{
		printf("Chose an item to interact (chosing 0 will return)\n");
		scanf_s("%i", &chosenItem);
		if (chosenItem == 0)
		{
			printf("Returning...\n");
			return;
		}
		current = player->inventory;
		int count = 1;
		while (current != nullptr && count < chosenItem)
		{
			current = current->next;
			count++;
		}

		if (current == nullptr)
		{
			printf("Invalid item!\n");
		}

	} while (chosenItem < 0 || current == nullptr);



	int input = 0;
	do
	{
		printf("You selected: %s\n", current->ItemName);
		printf("1: Equip an Item\n");
		printf("2: Use an Item\n");
		printf("3: Return\n");
		scanf_s("%i", &input);
		if (input > 3 || input < 1)
		{
			printf("Command unavailable\n");
		}
	} while (input > 3 || input < 1);

	if (input == 1)
	{
		if (current->type == 1 || current->type == 2 || current->type == 6 || current->type == 7)
		{
			EquipItem(player, current);
		}
		else
		{
			printf("This item can't be equipped! Returning....\n");
			return;
		}
	}
	else if (input == 2)
	{
		if (current->type == 3 || current->type == 4)
		{
			HealPlayer(player, current);
		}
		else if (current->type == 5)
		{
			printf("Special Items can't be used!\n");
		}
		else if (current->type == 8)
		{
			UseCombatItem(player, current, enemy);
		}
		else if (current->type == 9)
		{
			printf("This item can only be used out of combat!\n");
		}
		else if (current->type == 10)
		{
			printf("You can't use the ammunition by itself!\n");
		}
		else if (player->sanity < 20 && current->type == 2)
		{
			int endEverything = 0;
			printf("This is a painless end....\n");
			printf("End everything?\n");
			printf("1: Yes\n");
			printf("2: No");
			scanf_s("%i", &endEverything);
			while (endEverything > 2 || endEverything < 1)
			{
				printf("Invalid option.... try again\n");
				scanf_s("%i", &endEverything);
			}
			if (endEverything == 1)
			{
				printf("The weight of your actions finally caught to you....\n");
				printf("You can't see the light in the end of the tunnel, there is no salvation anymore...\n");
				printf("The only option remaining is to end it all...\n");
				printf("You get your trustworthy gun and a bullet you find in the ground to...\n");
				GameOver();
			}
			else if (endEverything == 2)
			{
				return;
			}
		}
		else
		{
			printf("This item can't be used!\n");
		}
	}
	else if (input == 3)
	{
		printf("Returning....\n");
		return;
	}


}

void CombatPlay(Player* player, Enemy* enemy)
{
	if (enemy->wasBalanced == false)
	{
		*enemy = BalanceEnemyPower(*enemy, *player);
		enemy->wasBalanced = true;
	}

	if (enemy->health < 0)
	{
		enemy->health = enemy->maxHealth;
	}

	bool escaped = false;
	player->isInCombat = true;
	if (enemy->isBoss == false)
	{
		StopMusic();
		PlayMusicByAlias("FIGHT");
	}
	else if (enemy->isBoss == true)
	{
		StopMusic();
		PlayMusicByAlias("FINALFIGHT");
	}
	
	printf("=========== A FIGHT HAS STARTED! ===========\n\n");

	do
	{
		system("pause");
		system("cls");
		int input;
		printf("You: %s\n", player->name);
		printf("Health: %i / %i | Sanity: %i / 100\n", player->health, player->maxHealth, player->sanity);
		printf("Enemy: %s\n", enemy->name);
		printf("Health: %i / %i\n\n", enemy->health, enemy->maxHealth);

		do
		{
			printf("Choose your action:\n");
			printf("1: Melee attack\n");
			printf("2: Ranged attack\n");
			printf("3: Access inventory\n");
			printf("4: Try to Run\n");
			scanf_s("%i", &input);
			if (input > 4 || input < 1)
			{
				printf("Invalid input!\n");
			}
		} while (input < 1 || input > 5);

		if (input == 1)
		{
			int attackEffectiveness = (rand() % 100) + 1;
			bool isCritical = false;

			if (attackEffectiveness <= 5)
			{
				printf("You missed the attack!\n\n");
			}
			else if (attackEffectiveness <= 10)
			{
				isCritical = true;
				printf("Your attack landed a critical hit at the target!\n");
				int damage = calculateDamage(player->attack * 2, enemy->defense, isCritical);
				printf("Damage: %i\n\n", damage);
				enemy->health -= damage;
			}
			else
			{
				printf("Your attack landed the target!\n");
				int damage = calculateDamage(player->attack, enemy->defense, isCritical);
				printf("Damage: %i\n\n", damage);
				enemy->health -= damage;
			}
		}
		else if (input == 2)
		{
			int damage = calculateFireWeaponDamage(player);
			if (damage > 0)
			{
				printf("Damage: %i\n\n", damage);
				enemy->health -= damage;
			}
		}
		else if (input == 3)
		{
			PrintInventoryInCombat(player, enemy);
		}
		else if (input == 4)
		{
			if (enemy->isBoss == true)
			{
				printf("You try to escape, but his powerful aura doesn't let you!\n");
			}
			else
			{
				int wasAbleToEscape = (rand() % 100) + 1;
				if (wasAbleToEscape < 65)
				{
					escaped = true;
					break;
				}
				else
				{
					printf("You weren't able to escape!\n");
				}
			}
		}

		if (enemy->health <= 0)
		{
			break;
		}

		bool isCriticalEnemyAttack = false;
		int enemyAttackEffectiveness = (rand() % 100) + 1;
		if (enemyAttackEffectiveness <= 5)
		{
			printf("%s missed his attack!\n\n", enemy->name);
		}
		else if (enemyAttackEffectiveness <= 10)
		{
			isCriticalEnemyAttack = true;
			printf("%s landed a critical attack at you!\n", enemy->name);
			int enemyDamage = calculateDamage(enemy->physicalAttack * 2, player->defense, isCriticalEnemyAttack);
			int enemySoulDamage = calculateDamage(enemy->soulAttack * 2, player->soulDefense, isCriticalEnemyAttack);
			printf("Physical Damage: %i\n", enemyDamage);
			printf("Sanity Damage: %i\n\n", enemySoulDamage);
			player->health -= enemyDamage;
			player->sanity -= enemySoulDamage;
		}
		else
		{
			printf("%s landed his attack at you!\n", enemy->name);
			int enemyDamage = calculateDamage(enemy->physicalAttack, player->defense, isCriticalEnemyAttack);
			int enemySoulDamage = calculateDamage(enemy->soulAttack, player->soulDefense, isCriticalEnemyAttack);
			printf("Physical Damage: %i\n", enemyDamage);
			printf("Sanity Damage: %i\n\n", enemySoulDamage);
			player->health -= enemyDamage;
			player->sanity -= enemySoulDamage;
		}

		if (player->health < 0)
		{
			player->health = 0;
		}	
		if (player->sanity < 0)
		{
			player->sanity = 0;
		}
		if (enemy->health < 0)
		{
			enemy->health = 0;
		}

	} while (player->health > 0 && player->sanity > 0 && enemy->health > 0 && escaped != true);

	player->isInCombat = false;
	StopMusic();

	if (player->health <= 0)
	{
		PlayMusicByAlias("HDEATH");
		printf("You Died.....\n");
		printf("=========== GAME OVER ===========\n");
		GameOver();
	}
	else if (player->sanity <= 0)
	{
		StopMusic();
		PlayMusicByAlias("SDEATH");
		printf("The weight of your actions finally caught to you....\n");
		PressToContinue();
		printf("You can't see the light in the end of the tunnel, there is no salvation anymore...\n");
		PressToContinue();
		printf("The only option remaining is to end it all...\n");
		PressToContinue();
		printf("You get your trustworthy gun and a bullet you find in the ground to...\n");
		PressToContinue();
		GameOver();
	}
	else if (enemy->health <= 0 && enemy->isBoss == true)
	{
		EndGame(player, enemy);
	}
	else if (enemy->health <= 0)
	{

		printf("%s died leaving resources for your journey....\n", enemy->name);
		printf("Coins obtained: %i\n", enemy->goldReward);
		player->coins += enemy->goldReward;
		printf("XP obtained: %i\n", enemy->experienceReward);
		player->experience += enemy->experienceReward;
		while (player->experience >= player->experienceToLevelUp)
		{
			LevelUpPlayer(player);
		}
	}
	else if (escaped == true)
	{
		printf("You were able to escape, but you didn't receive any rewards....\n");
	}
}

void PrintItemDetails(Item* item, int index)
{
	char ammoTypeName[30] = "";
	if (item->type == 10)
	{
		if (item->ammoType == 1)
		{
			strcpy_s(ammoTypeName, sizeof(ammoTypeName), "Handgun");
		}
		else if (item->ammoType == 2)
		{
			strcpy_s(ammoTypeName, sizeof(ammoTypeName), "Flare");
		}
		else if(item->ammoType == 3)
		{
			strcpy_s(ammoTypeName, sizeof(ammoTypeName), "Shotgun");
		}
		else if (item->ammoType == 4)
		{
			strcpy_s(ammoTypeName, sizeof(ammoTypeName), "Sniper Rifle");
		}
	}

	if (item->type == 1)
	{
		printf("%d: %s | %s | Damage: %d | Price: %d\n", index, item->ItemName, item->itemDescription, item->value, item->price);
	}
	else if (item->type == 2)
	{
		printf("%d: %s | %s | Damage: %d | Ammo Type: %s | Price: %d\n", index, item->ItemName, item->itemDescription, item->value, ammoTypeName, item->price);
	}
	else if (item->type == 3 || item->type == 4)
	{
		printf("%d: %s | %s | Heal value: %d | Quantity: %d | Price: %d\n", index, item->ItemName, item->itemDescription, item->value, item->quantity, item->price);
	}
	else if (item->type == 6 || item->type == 7)
	{
		printf("%d: %s | %s | Armor value: %d | Price: %d\n", index, item->ItemName, item->itemDescription, item->value, item->price);
	}
	else if (item->type == 8 || item->type == 9)
	{
		printf("%d: %s | %s | Quantity: %d | Price: %d\n", index, item->ItemName, item->itemDescription, item->quantity, item->price);
	}
	else
	{
		printf("%d: %s | %s | Quantity: %i |Price: %d\n", index, item->ItemName, item->itemDescription, item->quantity,item->price);
	}
}

int GetItemCategory(int type)
{
	if (type == 1)
	{
		return 1;
	}
	else if (type == 2)
	{
		return 2;
	}
	else if (type == 10)
	{
		return 3;
	}
	else if (type == 3)
	{
		return 4;
	}
	else if (type == 4)
	{
		return 5;
	}
	else if (type == 6)
	{
		return 6;
	}
	else if (type == 7)
	{
		return 7;
	}
	else if (type == 8)
	{
		return 8;
	}
	else
	{
		return 9;
	}
	
}

Item* CreateStoreInventory()
{
	Item* storeInventory = nullptr;
	Item* newItem;

	newItem = FindItemInDatabase("Bandages");
	if (newItem != nullptr)
	{
		newItem->quantity = 3;
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Antidepressants");
	if (newItem != nullptr)
	{
		newItem->quantity = 4;
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Paranormal Grenade");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Handgun Bullets");
	if (newItem != nullptr)
	{
		newItem->quantity = 5;
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Rusty Knife");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Butcher's Cleaver");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Spectral Dagger");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Magnum");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Tactical Shotgun");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Magnum Bullets");
	if (newItem != nullptr)
	{
		newItem->quantity = 5;
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Shotgun Bullets");
	if (newItem != nullptr)
	{
		newItem->quantity = 5;
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Medkit");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Adrenaline Shot");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Music Box");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Crucifix");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Good lucking suit");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Big Bomb");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Antique Sigyls");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Mist Remover");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Tranquilizer");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Sniper Rifle");
	if (newItem != nullptr)
	{
		AddNewItemToInventory(&storeInventory, newItem);
	}

	newItem = FindItemInDatabase("Sniper Bullets");
	if (newItem != nullptr)
	{
		newItem->quantity = 5;
		AddNewItemToInventory(&storeInventory, newItem);
	}

	return storeInventory;
}

bool HasItem(Player* player, const char* itemName)
{
	Item* current = player->inventory;
	while (current != nullptr)
	{
		if (strcmp(current->ItemName, itemName) == 0)
			return true;
		current = current->next;
	}
	return false;
}

void CheckSpiritStore(Player* player)
{
	Item* storeInventory;
	int wantsToLeave = 2;
	int choice;
	StopMusic();
	PlayMusicByAlias("STORE");
	storeInventory = CreateStoreInventory();
	printf("Old Female Spirit: Welcome to the store!\n");
	printf("Old Female Spirit: What will be for you today?\n");


	do
	{
		printf("=== Dim Spirit Store ===\n");
		printf("%s's Coins: %d\n", player->name, player->coins);
		printf("Select a category:\n");
		printf("1 - Melee Weapons\n");
		printf("2 - Firearms\n");
		printf("3 - Ammunition\n");
		printf("4 - Healing Items\n");
		printf("5 - Sanity Items\n");
		printf("6 - Armor\n");
		printf("7 - Spectral Armor\n");
		printf("8 - Throwables\n");
		printf("9 - Miscellaneous\n");
		printf("0 - Exit Store\n");
		scanf_s("%i", &choice);
		while (choice > 9 || choice < 0)
		{
			printf("Invalid input!\n");
			scanf_s("%i", &choice);
		}
		if (choice == 0)
		{
			printf("Old Female Spirit: Come back anytime...\n");
			return;
		}
		Item* current = storeInventory;
		Item* options[100];
		int count = 0;
		int index = 1;
		system("cls");
		printf("Items in category:\n");
		while (current != nullptr)
		{
			if (GetItemCategory(current->type) == choice)
			{
				PrintItemDetails(current, index);
				options[index - 1] = current;
				index++;
				count++;
			}
			current = current->next;
		}
		if (count == 0)
		{
			printf("No items available in this category.\n");
			system("pause");
			continue;
		}

		int selected;
		printf("\nChoose the item number to buy (0 to return): ");
		scanf_s("%d", &selected);

		if (selected <= 0 || selected > count)
		{
			printf("Returning to category menu...\n");
			system("pause");
			continue;
		}

		Item* chosenItem = options[selected - 1];

		if (player->coins >= chosenItem->price)
		{
			player->coins -= chosenItem->price;
			Item* itemBought = FindItemInDatabase(chosenItem->ItemName);
			itemBought->quantity = chosenItem->quantity;
			AddNewItemToInventory(&player->inventory, itemBought);
			printf("You bought: %s!\n", chosenItem->ItemName);
			if (!player->canFaceFinalBoss && HasItem(player, "Mist Remover"))
			{
				player->canFaceFinalBoss = true;
				printf("\nOld Female Spirit: Oh? That item... I see.... Good luck....\n");
				printf("You feel a strange force acknowledging your progress...\n");
				printf("You are now able to face the final boss.\n");
			}
		}
		else
		{
			printf("Old Female Spirit: You don't have enough coins!\n");
		}
		printf("Do you want to leave the store?\n");
		printf("1: Yes\n");
		printf("2: No\n");
		scanf_s("%i", &wantsToLeave);
		while (wantsToLeave > 2 || wantsToLeave < 1)
		{
			printf("Invalid input!\n");
			scanf_s("%i", &wantsToLeave);
		}

	} while (wantsToLeave == 2);

}

void PrintRandomLore(Player* player)
{
	int randomLore = rand() % 5;

	printf("\nYou sense an ancient presence...\n\n");

	if (randomLore == 0)
	{
		printf("You find a torn journal page...\n");
		printf("Day 47: The mist is alive. It watches, it whispers. I fear the walls are no longer keeping it out.\n");
	}
	else if (randomLore == 1)
	{
		printf("Etched on the wall in dried blood, you read:\n");
		printf("We came here seeking answers. Only madness answered back.\n");
	}
	else if (randomLore == 2)
	{
		printf("A carved message glows faintly on the floor:\n");
		printf("The one in the fog cannot be harmed by man alone. Seek the gem forged in sorrow.\n");
	}
	else if (randomLore == 3)
	{
		printf("Scratched onto a metal plate:\n");
		printf("She waits beyond the veil, offering tools... at a price.\n");
	}
	else if (randomLore == 4)
	{
		printf("You discover old photos nailed to the wall... People with their eyes scratched out.\n");
		printf("A note below reads: None of them left. Neither will you.\n");
	}

	int xpGained = 15 + rand() % 11;
	printf("\nYou feel a faint energy surrounding you... +%i XP\n", xpGained);
	player->experience += xpGained;

	while (player->experience >= player->experienceToLevelUp)
	{
		LevelUpPlayer(player);
	}
}

Item* CloneItem(Item* original)
{
	Item* copy = (Item*)malloc(sizeof(Item));
	if (!copy)
	{
		return nullptr;
	}

	strcpy_s(copy->ItemName, original->ItemName);
	strcpy_s(copy->itemDescription, original->itemDescription);
	copy->type = original->type;
	copy->value = original->value;
	copy->price = original->price;
	copy->quantity = original->quantity;
	copy->duration = original->duration;
	copy->ammoType = original->ammoType;
	copy->next = nullptr;

	return copy;
}

void GetRandomLoot(Player* player)
{
	Item* base = nullptr;
	Item* newItem = nullptr;
	int randomItem = (rand() % 11) + 1;

	if (randomItem == 1)
	{
		base = FindItemInDatabase("Bandages");
		newItem = CloneItem(base);
		newItem->quantity = 3;
	}
	else if (randomItem == 2)
	{
		base = FindItemInDatabase("Handgun Bullets");
		newItem = CloneItem(base);
		newItem->quantity = 5;
	}
	else if (randomItem == 3)
	{
		base = FindItemInDatabase("Paranormal Grenade");
		newItem = CloneItem(base);
	}
	else if (randomItem == 4)
	{
		base = FindItemInDatabase("Magnum Bullets");
		newItem = CloneItem(base);
		newItem->quantity = 3;
	}
	else if (randomItem == 5)
	{
		base = FindItemInDatabase("Shotgun Bullets");
		newItem = CloneItem(base);
		newItem->quantity = 2;
	}
	else if (randomItem == 6)
	{
		base = FindItemInDatabase("Medkit");
		newItem = CloneItem(base);
	}
	else if (randomItem == 7)
	{
		base = FindItemInDatabase("Adrenaline Shot");
		newItem = CloneItem(base);
	}
	else if (randomItem == 8)
	{
		base = FindItemInDatabase("Music Box");
		newItem = CloneItem(base);
	}
	else if (randomItem == 9)
	{
		base = FindItemInDatabase("Big Bomb");
		newItem = CloneItem(base);
	}
	else if (randomItem == 10)
	{
		base = FindItemInDatabase("Tranquilizer");
		newItem = CloneItem(base);
	}
	else if (randomItem == 11)
	{
		base = FindItemInDatabase("Sniper Bullets");
		newItem = CloneItem(base);
		newItem->quantity = 4;
	}
	else
	{
		printf("Error: Invalid random item ID\n");
		return;
	}

	if (newItem != nullptr)
	{
		AddNewItemToInventory(&player->inventory, newItem);
		printf("You got %s!\n", base->ItemName);
	}
	else
	{
		printf("Failed to generate item!\n");
	}
}

bool AreAllRoomsCleared(Map* map) 
{

	for (int i = 0; i < map->height; i++)
	{
		for (int j = 0; j < map->width; j++) 
		{
			if (map->rooms[i][j].typeOfRoom != 5 && !map->rooms[i][j].hasBeenCleared) 
			{
				return false;
			}
		}
	}
	return true;

}

void ExploreMap(Map* map, Player* player)
{
	int explorationPosition = 0;
	PlayMusicByAlias("EXPLORATION");
	int input;
	bool quit = false;

	while (!quit)
	{
		system("cls");

		Room* currentRoom = &map->rooms[map->playerY][map->playerX];

		printf("You are in room: %s\n", currentRoom->name);
		printf("Room: [%i][%i]\n", map->playerY, map->playerX);
		printf("Description: ");

		if (currentRoom->typeOfRoom == 0)
		{
			printf("Empty\n");
		}
		else if (currentRoom->typeOfRoom == 1)
		{
			if (!currentRoom->hasBeenCleared)
			{
				printf("There is an enemy in the room!\n");
				explorationPosition = GetCurrentMusicPosition();
				CombatPlay(player, &currentRoom->enemy);
				PlayMusicFromAliasAtPosition("EXPLORATION", explorationPosition);
				PressToContinue();
				system("cls");

				if (currentRoom->enemy.health <= 0)
				{
					currentRoom->hasBeenCleared = true;
					printf("The room doesn't have an enemy anymore\n");
				}
				else
				{
					printf("You need to escape! The enemy is still after you!\n");
				}
			}
			else
			{
				printf("The only thing in the room is the remainings of a body you killed.\n");
			}
		}
		else if (currentRoom->typeOfRoom == 2)
		{
			if (currentRoom->hasBeenCleared == false)
			{
				printf("You see a cool store ran by a Spirit that catches your attention!\n");
				explorationPosition = GetCurrentMusicPosition();
				CheckSpiritStore(player);
				PlayMusicFromAliasAtPosition("EXPLORATION", explorationPosition);
				currentRoom->hasBeenCleared = true;
			}
			else
			{
				printf("The store is right in front of you\n");
			}
		}
		else if (currentRoom->typeOfRoom == 3)
		{
			if (!currentRoom->hasBeenCleared)
			{
				printf("You found some loot!\n");
				GetRandomLoot(player);
				currentRoom->hasBeenCleared = true;
			}
			else
			{
				printf("The loot that there was here has already been taken...\n");
			}
		}
		else if (currentRoom->typeOfRoom == 4)
		{
			if (!currentRoom->hasBeenCleared)
			{
				PrintRandomLore(player);
				currentRoom->hasBeenCleared = true;
			}
			else
			{
				printf("Everything you could learn from this room has already been noticed\n");
			}
		}
		else if (currentRoom->typeOfRoom == 5)
		{
			if (player->canFaceFinalBoss == false)
			{
				printf("You can sense something in the room...\n");
				PressToContinue();
				printf("There's too much fog and mist covering your surroundings for you to search what is inside...\n");
				printf("Whatever there is inside the room, it doesn't recognize as an enemy worth fighting.\n");
				PressToContinue();
				printf("You should return when you cleared everything... or perhaps with a special item?....\n");
				PressToContinue();


			}
			else
			{
				printf("There is something really strong in the room!\n");
				printf("Prepare for imminent combat!\n");
				CombatPlay(player, &currentRoom->enemy);
				SaveGame(player, map);
				GameOver();
			}


		}

		if (AreAllRoomsCleared(map) && player->canFaceFinalBoss == false) 
		{
			printf("The mist protecting the Boss has been disipated!\n");
			player->canFaceFinalBoss = true;
		}

		printf("\nChoose where to go:\n");
		int option = 1;
		int north = 0;
		int south = 0;
		int west = 0;
		int east = 0;
		int isStore = 0;

		if (map->playerY > 0)
		{
			printf("%i: Go North\n", option);
			north = option++;
		}
		if (map->playerY < map->height - 1)
		{
			printf("%i: Go South\n", option);
			south = option++;
		}
		if (map->playerX > 0)
		{
			printf("%i: Go West\n", option);
			west = option++;
		}
		if (map->playerX < map->width - 1)
		{
			printf("%i: Go East\n", option);
			east = option++;
		}
		if (currentRoom->typeOfRoom == 2)
		{
			printf("%i: Enter the Store\n", option);
			isStore = option++;

		}
		printf("%i: Check Status\n", option);
		int status = option++;
		printf("%i: Open Inventory\n", option);
		int inventory = option++;
		printf("%i: Save and Quit\n", option);
		int quitOption = option++;

		do
		{
			scanf_s("%i", &input);
			if (input > option || input < 1)
			{
				printf("Invalid input!\n");
			}

		} while (input < 1 || input >= option);

		if (input == north)
		{
			map->playerY--;
		}
		else if (input == south)
		{
			map->playerY++;
		}
		else if (input == west)
		{
			map->playerX--;
		}
		else if (input == east)
		{
			map->playerX++;
		}
		else if (input == isStore)
		{
			explorationPosition = GetCurrentMusicPosition();
			CheckSpiritStore(player);
			PlayMusicFromAliasAtPosition("EXPLORATION", explorationPosition);
			PressToContinue();
		}
		else if (input == status)
		{
			DisplayPlayer(*player);
			PressToContinue();
		}
		else if (input == inventory)
		{
			PrintInventory(player);
		}
		else if (input == quitOption)
		{
			quit = true;
		}
	}

	if (quit == true)
	{
		printf("\n======= Saving Progress =======\n");
		SaveGame(player, map);
	}





}

void BeforeEntering(Player* player)
{
	PlayMusicByAlias("BEFENTER");
	printf("Narrator: Hours have passed since your last talked with the chief\n");
	PressToContinue();
	printf("Narrator: You notice a bag labeled 'You will need this'\n");
	printf("You recieved:\n");
	printf("1x Exorcists Blade\n");
	printf("1x Five Seven handgun\n");
	printf("7x Handgun Bullets\n");
	printf("5x Bandages\n");
	printf("3x Antidepressants\n");
	printf("25 Coins\n");
	PressToContinue();
	AddNewItemToInventory(&player->inventory, FindItemInDatabase("Exorcists Blade"));
	AddNewItemToInventory(&player->inventory, FindItemInDatabase("Five Seven"));
	Item* handgunBullets = FindItemInDatabase("Handgun Bullets");
	handgunBullets->quantity = 7;
	AddNewItemToInventory(&player->inventory, handgunBullets);
	Item* bandages = FindItemInDatabase("Bandages");
	bandages->quantity = 5;
	AddNewItemToInventory(&player->inventory, bandages);
	Item* antidepressants = FindItemInDatabase("Antidepressants");
	antidepressants->quantity = 3;
	AddNewItemToInventory(&player->inventory, antidepressants);


	int choice = 2;
	do
	{
		system("cls");
		if (choice > 4 || choice < 1)
		{
			printf("Invalid Input!\n");
		}
		printf("You're right in the front door of the Mad House, before entering, you can:\n");
		printf("1: Check status\n");
		printf("2: Open Inventory\n");
		printf("3: Enter the Mad House\n");
		scanf_s("%i", &choice);
		if (choice == 1)
		{
			DisplayPlayer(*player);
			PressToContinue();
		}
		else if (choice == 2)
		{
			PrintInventory(player);
		}


	}while (choice != 3);




}

void PrintMenuLore(Player* player)
{
	printf("Chief: Recruit, let me be real with you...\n");
	PressToContinue();
	printf("Chief: Your mission isn't going to be easy, you're going inside the Mad House\n");
	PressToContinue();
	printf("Chief: The moment you enter, the only way out is by destroying it's core in the end of the rooms\n");
	PressToContinue();
	printf("Chief: It might sound easy, but it won't be, The rooms changes everytime someone enters the house, so we can't assure you the layout\n");
	PressToContinue();
	printf("Chief: You will need to be really careful with your ammo, health and sanity and take whatever you find that might help you survive\n");
	PressToContinue();
	printf("Chief: Good luck recruit, We are all counting on you\n");
	PressToContinue();
	system("cls");
	BeforeEntering(player);
}

int main()
{
	srand((unsigned int)time(NULL));
	itemDatabase = LoadItemDatabase("items.txt");
	if (itemDatabase == nullptr)
	{
		printf("Erro ao carregar a database de itens.\n");
		return 1;
	}
	LoadSongsFromFile("Songs.txt");
	PlayMusicByAlias("MENU");

	Player player;
	char playerName[100] = "";
	int menuOption = 0;
	int isNameCorrect;
	Map map;

	printf("Welcome to:\n");
	printf("          .         .                                                                                                                                              \n");
	printf("         ,8.       ,8.                   .8.          8 888888888o.                8 8888        8     ,o888888o.     8 8888      88    d888888o.   8 888888888888   \n");
	printf("        ,888.     ,888.                 .888.         8 8888    `^888.             8 8888        8  . 8888     `88.   8 8888      88  .`8888:' `88. 8 8888         \n");
	printf("       .`8888.   .`8888.               :88888.        8 8888        `88.           8 8888        8 ,8 8888       `8b  8 8888      88  8.`8888.   Y8 8 8888         \n");
	printf("      ,8.`8888. ,8.`8888.             . `88888.       8 8888         `88           8 8888        8 88 8888        `8b 8 8888      88  `8.`8888.     8 8888         \n");
	printf("     ,8'8.`8888,8^8.`8888.           .8. `88888.      8 8888          88           8 8888        8 88 8888         88 8 8888      88   `8.`8888.    8 888888888888 \n");
	printf("   ,8'   `8.`88'   `8.`8888.       .8' `8. `88888.    8 8888         ,88           8 8888888888888 88 8888        ,8P 8 8888      88     `8.`8888.  8 8888         \n");
	printf("  ,8'     `8.`'     `8.`8888.     .8'   `8. `88888.   8 8888        ,88'           8 8888        8 `8 8888       ,8P  ` 8888     ,8P 8b   `8.`8888. 8 8888         \n");
	printf(" ,8'       `8        `8.`8888.   .888888888. `88888.  8 8888    ,o88P'             8 8888        8  ` 8888     ,88'     8888   ,d8P  `8b.  ;8.`8888 8 8888         \n");
	printf(",8'         `         `8.`8888. .8'       `8. `88888. 8 888888888P'                8 8888        8     `8888888P'        `Y88888P'    `Y8888P ,88P' 8 888888888888 \n");

	printf("\nOptions:\n");
	printf("1: New Game (Deletes existing save)\n");
	printf("2: Load Game\n");
	scanf_s("%i", &menuOption);
	while (menuOption != 1 && menuOption != 2)
	{
		printf("Unknown option, Try again...");
		scanf_s("%i", &menuOption);
	}
	if (menuOption == 1)
	{
		printf("Chief: ");
		do
		{

			printf("Recruit, tell me, What's your name?\n");
			CleanBuffer();
			fgets(playerName, sizeof(playerName), stdin);
			playerName[strcspn(playerName, "\n")] = '\0';
			printf("Is your name: %s?\n", playerName);
			printf("1: Yes\n");
			printf("2: No\n");
			scanf_s("%i", &isNameCorrect);
			while (isNameCorrect != 2 && isNameCorrect != 1)
			{
				printf("Invalid input!\n");
				scanf_s("%i", &isNameCorrect);
			}
			if (isNameCorrect == 2)
			{
				printf("Chief: Then ");
			}

		} while (isNameCorrect != 1);
		printf("Chief: Great name recruit!\n");
		player = CreatePlayer(playerName);
		int difficulty;
		printf("Chose a difficulty:\n");
		printf("1: Quick: 5x5 rooms\n");
		printf("2, Normal: 11x11 rooms\n");
		printf("3, Hard: 21x21 rooms\n");
		scanf_s("%i", &difficulty);
		while (difficulty != 1 && difficulty != 2 && difficulty != 3)
		{
			printf("Invalid input!\n");
			scanf_s("%i", &difficulty);
		}
		if (difficulty == 1)
		{
			map = CreateMap(5, 5);
			map.gamemode = 1;
		}
		else if (difficulty == 2)
		{
			map = CreateMap(11, 11);
			map.gamemode = 2;
		}
		else if (difficulty == 3)
		{
			map = CreateMap(21, 21);
			map.gamemode = 3;
		}
		GenerateMapContent(&map);
		system("cls");
		PrintMenuLore(&player);
		ExploreMap(&map, &player);
	}
	else if (menuOption == 2)
	{
		player = CreatePlayer((char*)"");
		map = LoadGame(&player);
		ExploreMap(&map, &player);
	}
	return 0;
}