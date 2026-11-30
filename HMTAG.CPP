#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// ==========================================
// SCOREBOARD RECORD STRUCTURE
// ==========================================
struct GameRecord {
    string playerName;
    string difficulty;
    string result;
    int livesLeft;
    int totalGold;
    int score;
};

// ==========================================
// 1. TREASURE CLASS (OPERATOR OVERLOADING '+')
// ==========================================
class Treasure {
private:
    string treasureName;
    int goldValue;

public:
    Treasure(string name = "", int value = 0)
        : treasureName(name), goldValue(value) {}

    string getName() const { return treasureName; }
    int getValue() const { return goldValue; }

    // Operator Overloading (+) to combine two treasures into total treasure
    Treasure operator+(const Treasure& other) const {
        return Treasure("Combined Mansion Treasure", this->goldValue + other.goldValue);
    }
};

// ==========================================
// 2. ITEM CLASS (OPERATOR OVERLOADING '+')
// ==========================================
class Item {
private:
    string itemName;

public:
    Item(string name = "") : itemName(name) {}

    string getItemName() const { return itemName; }

    // Operator Overloading (+) for crafting special items
    Item operator+(const Item& other) const {
        if ((itemName == "Rusty Key" && other.itemName == "Golden Crest") ||
            (itemName == "Golden Crest" && other.itemName == "Rusty Key")) {
            return Item("Master Escape Key");
        }
        if ((itemName == "Silver Dagger" && other.itemName == "Holy Water") ||
            (itemName == "Holy Water" && other.itemName == "Silver Dagger")) {
            return Item("Enchanted Blade");
        }
        return Item("Invalid Combination");
    }

    bool operator==(const string& name) const {
        return itemName == name;
    }
};

// ==========================================
// 3. PLAYER CLASS (ENCAPSULATION + OPERATOR '<<')
// ==========================================
class Player {
private:
    string playerName;
    string difficultyLevel;
    int currentRoom;
    int lives;
    int maxLives;
    int score;
    int combinedGoldTotal;
    bool escaped;
    vector<Item> inventory;
    vector<Treasure> treasures;

public:
    Player(string name = "Explorer", string diff = "Normal", int startRoom = 0, int startLives = 3)
        : playerName(name), difficultyLevel(diff), currentRoom(startRoom),
          lives(startLives), maxLives(startLives), score(0),
          combinedGoldTotal(0), escaped(false) {}

    string getPlayerName() const { return playerName; }
    string getDifficulty() const { return difficultyLevel; }
    int getCurrentRoom() const { return currentRoom; }
    void setCurrentRoom(int room) { currentRoom = room; }

    int getLives() const { return lives; }
    void loseLife() {
        if (lives > 0) lives--;
    }
    bool isAlive() const { return lives > 0; }

    int getScore() const { return score; }
    void addScore(int pts) { score += pts; }
    int getTotalGold() const { return combinedGoldTotal; }

    bool hasEscaped() const { return escaped; }
    void setEscaped(bool status) { escaped = status; }

    void addItem(const Item& item) {
        inventory.push_back(item);
        addScore(10);
        cout << "\n[Inventory]: Picked up \"" << item.getItemName() << "\"! (+10 pts)\n";
    }

    void addTreasure(const Treasure& t) {
        treasures.push_back(t);
        cout << "[Treasure Found]: Collected \"" << t.getName()
             << "\" worth " << t.getValue() << " Gold!\n";
    }

    bool hasItem(const string& name) const {
        for (const auto& item : inventory) {
            if (item == name) return true;
        }
        return false;
    }

    // Combines all collected treasures using overloaded Treasure::operator+
    void combineAllTreasures() {
        if (treasures.empty()) {
            cout << "\n[Treasure Chest]: You haven't collected any treasures yet!\n";
            return;
        }
        if (treasures.size() == 1 && treasures[0].getName() == "Combined Mansion Treasure") {
            cout << "\n[Treasure Chest]: All treasures are already combined! Total Value: "
                 << treasures[0].getValue() << " Gold\n";
            return;
        }

        Treasure total("Combined Mansion Treasure", 0);
        cout << "\n--- Combining Collected Treasures (Operator '+') ---\n";
        for (const auto& t : treasures) {
            cout << " + " << t.getName() << " (" << t.getValue() << " Gold)\n";
            total = total + t; // Uses overloaded '+' operator
        }

        treasures.clear();
        treasures.push_back(total);
        combinedGoldTotal = total.getValue();
        addScore(combinedGoldTotal / 10); // Bonus score = 10% of total gold

        cout << "----------------------------------------------------\n";
        cout << "Total Combined Treasure Value = " << combinedGoldTotal << " Gold!\n";
        cout << "(+" << (combinedGoldTotal / 10) << " Bonus Score added!)\n";
    }

    bool tryCombineItems(const string& item1, const string& item2) {
        int idx1 = -1, idx2 = -1;
        for (size_t i = 0; i < inventory.size(); ++i) {
            if (inventory[i] == item1) idx1 = i;
            if (inventory[i] == item2) idx2 = i;
        }

        if (idx1 != -1 && idx2 != -1) {
            Item crafted = inventory[idx1] + inventory[idx2]; // Calls Item::operator+
            if (idx1 > idx2) {
                inventory.erase(inventory.begin() + idx1);
                inventory.erase(inventory.begin() + idx2);
            } else {
                inventory.erase(inventory.begin() + idx2);
                inventory.erase(inventory.begin() + idx1);
            }
            inventory.push_back(crafted);
            addScore(25);
            cout << "\n[Crafted via '+']: Combined " << item1 << " + " << item2
                 << " => \"" << crafted.getItemName() << "\"! (+25 pts)\n";
            return true;
        }
        return false;
    }

    void combineMenu() {
        cout << "\n--- Crafting & Treasure Combination (Operator '+') ---\n";
        cout << "1. Rusty Key + Golden Crest   -> Master Escape Key\n";
        cout << "2. Silver Dagger + Holy Water -> Enchanted Blade\n";
        cout << "3. Combine All Treasures      -> Calculate Total Gold\n";
        cout << "Enter choice: ";
        int c;
        if (!(cin >> c)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!\n";
            return;
        }

        if (c == 1) {
            if (!tryCombineItems("Rusty Key", "Golden Crest"))
                cout << "[Info]: You need both Rusty Key and Golden Crest!\n";
        } else if (c == 2) {
            if (!tryCombineItems("Silver Dagger", "Holy Water"))
                cout << "[Info]: You need both Silver Dagger and Holy Water!\n";
        } else if (c == 3) {
            combineAllTreasures();
        } else {
            cout << "Invalid option!\n";
        }
    }

    // Auto-calculate any remaining uncombined treasures at game end
    void finalizeTreasuresAtEnd() {
        if (!treasures.empty() &&
            !(treasures.size() == 1 && treasures[0].getName() == "Combined Mansion Treasure")) {
            combineAllTreasures();
        }
    }

    // Overloaded '<<' operator to display Player HUD
    friend ostream& operator<<(ostream& out, const Player& p) {
        out << "\n=================== PLAYER STATUS ===================\n";
        out << "Player    : " << p.playerName << " | Mode: " << p.difficultyLevel << "\n";
        out << "Lives     : " << p.lives << "/" << p.maxLives
            << " | Score: " << p.score << "\n";
        out << "Items     : ";
        if (p.inventory.empty()) {
            out << "(None)";
        } else {
            for (size_t i = 0; i < p.inventory.size(); ++i) {
                out << p.inventory[i].getItemName();
                if (i + 1 < p.inventory.size()) out << ", ";
            }
        }
        out << "\nTreasures : ";
        if (p.treasures.empty()) {
            out << "(None)";
        } else {
            for (size_t i = 0; i < p.treasures.size(); ++i) {
                out << p.treasures[i].getName() << " [" << p.treasures[i].getValue() << "g]";
                if (i + 1 < p.treasures.size()) out << ", ";
            }
        }
        out << "\n=====================================================\n";
        return out;
    }
};

// ==========================================
// 4. INHERITANCE & POLYMORPHIC ENTITIES
// ==========================================
class Entity {
protected:
    string entityName;
    bool defeated;

public:
    Entity(string name) : entityName(name), defeated(false) {}
    virtual ~Entity() {}

    virtual void interact(Player& player) = 0;
};

class Ghost : public Entity {
public:
    Ghost(string name) : Entity(name) {}

    void interact(Player& player) override {
        if (defeated) {
            cout << "\n[Ghost]: " << entityName << " has already been banished.\n";
            return;
        }
        cout << "\n[Ghost Encounter]: " << entityName << " emerges from the shadows!\n";
        if (player.hasItem("Enchanted Blade")) {
            cout << "You strike with the Enchanted Blade and banish " << entityName << "! (+30 pts)\n";
            player.addScore(30);
            defeated = true;
        } else {
            player.loseLife();
            cout << entityName << " drains your soul! You lost 1 Life! Remaining Lives: "
                 << player.getLives() << "\n";
        }
    }
};

class Trap : public Entity {
public:
    Trap(string name) : Entity(name) {}

    void interact(Player& player) override {
        if (defeated) {
            cout << "\n[Trap]: The " << entityName << " is already disarmed.\n";
            return;
        }
        defeated = true;
        if (player.hasItem("Ancient Shield")) {
            cout << "\n[Trap Blocked]: " << entityName << " triggered, but your Ancient Shield saved you! (+15 pts)\n";
            player.addScore(15);
        } else {
            player.loseLife();
            cout << "\n[Trap Triggered]: You stepped on a " << entityName << "! You lost 1 Life! Remaining Lives: "
                 << player.getLives() << "\n";
        }
    }
};

class Boss : public Entity {
public:
    Boss(string name) : Entity(name) {}

    void interact(Player& player) override {
        cout << "\n[BOSS ENCOUNTER]: " << entityName << " blocks the Exit Gate!\n";
        if (player.hasItem("Master Escape Key")) {
            cout << "You raise the Master Escape Key! " << entityName
                 << " dissolves and the Exit Gate swings open! (+100 pts)\n";
            player.addScore(100);
            player.setEscaped(true);
        } else {
            player.loseLife();
            cout << entityName << ": \"You lack the Master Escape Key!\" It knocks you back to the Entrance!\n";
            cout << "You lost 1 Life! Remaining Lives: " << player.getLives() << "\n";
            player.setCurrentRoom(0);
        }
    }
};

// ==========================================
// 5. ROOM CLASS (ITEMS + TREASURES + LOCKS)
// ==========================================
class Room {
private:
    string roomName;
    string description;
    string roomClue;
    string roomItem;
    bool hasLoot;
    Treasure roomTreasure;
    bool hasTreasure;
    Entity* roomEntity;

    bool isLocked;
    string lockType;
    string unlockCredential;

public:
    Room(string name = "", string desc = "", string clue = "", string item = "",
         Treasure treasure = Treasure(), Entity* entity = nullptr,
         string lType = "NONE", string credential = "")
        : roomName(name), description(desc), roomClue(clue), roomItem(item),
          hasLoot(!item.empty()), roomTreasure(treasure),
          hasTreasure(treasure.getValue() > 0), roomEntity(entity),
          isLocked(lType != "NONE"), lockType(lType), unlockCredential(credential) {}

    ~Room() {
        delete roomEntity;
    }

    string getRoomName() const { return roomName; }
    string getDescription() const { return description; }
    string getClue() const { return roomClue; }

    bool tryEnter(Player& player) {
        if (!isLocked) return true;

        cout << "\n[LOCKED DOOR]: The door to " << roomName << " is locked!\n";

        if (lockType == "KEY") {
            if (player.hasItem(unlockCredential)) {
                cout << "You unlocked the door using \"" << unlockCredential << "\"! (+15 pts)\n";
                player.addScore(15);
                isLocked = false;
                return true;
            } else {
                cout << "You need the \"" << unlockCredential << "\" to open this door.\n";
                return false;
            }
        } else if (lockType == "PASSWORD") {
            cout << "Enter Secret Password to unlock: ";
            string inputPwd;
            cin >> inputPwd;
            if (inputPwd == unlockCredential) {
                cout << "Password Accepted! The door unlocks! (+15 pts)\n";
                player.addScore(15);
                isLocked = false;
                return true;
            } else {
                cout << "Access Denied! Wrong Password.\n";
                return false;
            }
        } else if (lockType == "CODE") {
            cout << "Enter 3-Digit Keypad Code to unlock: ";
            string inputCode;
            cin >> inputCode;
            if (inputCode == unlockCredential) {
                cout << "Code Verified! The magnetic lock clicks open! (+15 pts)\n";
                player.addScore(15);
                isLocked = false;
                return true;
            } else {
                cout << "Invalid Keypad Code! Door remains locked.\n";
                return false;
            }
        }
        return false;
    }

    void collectLoot(Player& player) {
        if (hasLoot) {
            player.addItem(Item(roomItem));
            hasLoot = false;
        }
        if (hasTreasure) {
            player.addTreasure(roomTreasure);
            hasTreasure = false;
        }
    }

    void triggerEntity(Player& player) {
        if (roomEntity != nullptr) {
            roomEntity->interact(player);
        }
    }
};

// ==========================================
// HELPER UI FUNCTIONS
// ==========================================
int getSafeChoice() {
    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return choice;
}

void showWelcomeAndInstructions() {
    cout << "==============================================================\n";
    cout << "          WELCOME TO HAUNTED MANSION TEXT ADVENTURE           \n";
    cout << "==============================================================\n";
    cout << "GAME INSTRUCTIONS:\n";
    cout << "1. Difficulty  : Easy (5 Lives), Normal (3 Lives), or Hard (1 Life).\n";
    cout << "2. Locked Doors: Unlock doors using Keys, Passwords, or Codes.\n";
    cout << "3. Crafting    : Combine Items & Treasures via '+' operator:\n";
    cout << "                 * Rusty Key + Golden Crest   = Master Escape Key\n";
    cout << "                 * Silver Dagger + Holy Water = Enchanted Blade\n";
    cout << "                 * Combine Treasures          = Total Gold + Bonus Score\n";
    cout << "4. Goal        : Defeat the Exit Boss, collect Treasures & Escape!\n";
    cout << "==============================================================\n";
}

void displayScoreboard(const vector<GameRecord>& records) {
    cout << "\n======================== SCOREBOARD ========================\n";
    cout << left << setw(13) << "Player Name"
         << setw(9) << "Mode"
         << setw(8) << "Result"
         << setw(7) << "Lives"
         << setw(11) << "Gold"
         << setw(8) << "Score" << "\n";
    cout << "------------------------------------------------------------\n";
    for (const auto& rec : records) {
        cout << left << setw(13) << rec.playerName
             << setw(9) << rec.difficulty
             << setw(8) << rec.result
             << setw(7) << rec.livesLeft
             << setw(11) << (to_string(rec.totalGold) + "g")
             << setw(8) << rec.score << "\n";
    }
    cout << "============================================================\n";
}

// ==========================================
// 6. MAIN GAME LOOP
// ==========================================
int main() {
    vector<GameRecord> scoreboard;
    char playAgain;

    showWelcomeAndInstructions();

    do {
        string pName;
        cout << "\nEnter Player Name: ";
        getline(cin >> ws, pName);

        cout << "\nSelect Difficulty Level:\n";
        cout << "1. Easy   (5 Lives)\n";
        cout << "2. Normal (3 Lives)\n";
        cout << "3. Hard   (1 Life)\n";
        cout << "Enter choice (1-3): ";

        int diffChoice = getSafeChoice();
        int startingLives = 3;
        string diffName = "Normal";

        if (diffChoice == 1) {
            startingLives = 5;
            diffName = "Easy";
        } else if (diffChoice == 3) {
            startingLives = 1;
            diffName = "Hard";
        }

        // 8 Rooms with Items, Treasures, Locks, and Polymorphic Entities
        Room rooms[8] = {
            Room("Entrance", "The grand foyer. Doors lead to Library, Bedroom, Kitchen, and Exit Gate.",
                 "", "", Treasure(), nullptr, "NONE", ""),
            Room("Library", "Towering bookshelves filled with dusty spellbooks.",
                 "Note on desk: 'Speak the Bedroom mirror's secret word to enter the Study.'",
                 "Rusty Key", Treasure("Silver Goblet", 150), nullptr, "NONE", ""),
            Room("Bedroom", "A dark, freezing bedroom with broken mirrors.",
                 "Scratched on mirror: SECRET PASSWORD = GHOST123",
                 "Holy Water", Treasure("Ruby Necklace", 300), new Ghost("Phantom Bride"), "NONE", ""),
            Room("Kitchen", "An abandoned kitchen with rusted utensils.",
                 "A heavy Brass Key hangs beside the cellar hatch.",
                 "Brass Key", Treasure(), new Trap("Swinging Blade Trap"), "NONE", ""),
            Room("Basement", "A damp stone cellar beneath the kitchen.",
                 "Carved into stone wall: BALCONY KEYPAD CODE = 404",
                 "Silver Dagger", Treasure(), new Trap("Poison Dart Trap"), "KEY", "Brass Key"),
            Room("Secret Study", "A hidden alchemy room behind a rotating bookcase.",
                 "The Golden Crest and Royal Crown rest on a velvet table.",
                 "Golden Crest", Treasure("Royal Crown", 500), nullptr, "PASSWORD", "GHOST123"),
            Room("Balcony", "A foggy outdoor balcony overlooking the dark forest.",
                 "An Ancient Shield and an Emerald Ring lie near the railing.",
                 "Ancient Shield", Treasure("Emerald Ring", 250), new Ghost("Shadow Poltergeist"), "CODE", "404"),
            Room("Exit Gate", "Massive iron gates leading out of the haunted mansion.",
                 "", "", Treasure(), new Boss("The Mansion Warden"), "NONE", "")
        };

        Player player(pName, diffName, 0, startingLives);

        cout << "\nStarting game as " << player.getPlayerName()
             << " on [" << diffName << " Mode] with " << startingLives << " Life/Lives!\n";

        while (player.isAlive() && !player.hasEscaped()) {
            int current = player.getCurrentRoom();

            cout << "\n--------------------------------------------------------------\n";
            cout << "Room: " << rooms[current].getRoomName()
                 << "  |  Lives: " << player.getLives()
                 << "  |  Score: " << player.getScore() << "\n";
            cout << rooms[current].getDescription() << "\n";
            if (!rooms[current].getClue().empty()) {
                cout << "[Clue]: " << rooms[current].getClue() << "\n";
            }

            rooms[current].collectLoot(player);
            rooms[current].triggerEntity(player);

            if (!player.isAlive() || player.hasEscaped()) break;

            current = player.getCurrentRoom();
            int targetRoom = -1;

            switch (current) {
                case 0: // Entrance
                    cout << "\n1. Go to Library\n";
                    cout << "2. Go to Bedroom\n";
                    cout << "3. Go to Kitchen\n";
                    cout << "4. Approach Exit Gate (Boss)\n";
                    cout << "5. Combine Items / Treasures (Operator '+')\n";
                    cout << "6. View Full Status & Bag (Operator '<<')\n";
                    cout << "Enter choice: ";
                    switch (getSafeChoice()) {
                        case 1: targetRoom = 1; break;
                        case 2: targetRoom = 2; break;
                        case 3: targetRoom = 3; break;
                        case 4: targetRoom = 7; break;
                        case 5: player.combineMenu(); break;
                        case 6: cout << player; break;
                        default: cout << "Invalid choice! Try again.\n";
                    }
                    break;

                case 1: // Library
                    cout << "\n1. Return to Entrance\n";
                    cout << "2. Enter Secret Study [Password Locked]\n";
                    cout << "3. Combine Items / Treasures (Operator '+')\n";
                    cout << "Enter choice: ";
                    switch (getSafeChoice()) {
                        case 1: targetRoom = 0; break;
                        case 2: targetRoom = 5; break;
                        case 3: player.combineMenu(); break;
                        default: cout << "Invalid choice! Try again.\n";
                    }
                    break;

                case 2: // Bedroom
                    cout << "\n1. Return to Entrance\n";
                    cout << "2. Step out onto Balcony [Code Locked]\n";
                    cout << "Enter choice: ";
                    switch (getSafeChoice()) {
                        case 1: targetRoom = 0; break;
                        case 2: targetRoom = 6; break;
                        default: cout << "Invalid choice! Try again.\n";
                    }
                    break;

                case 3: // Kitchen
                    cout << "\n1. Return to Entrance\n";
                    cout << "2. Go down to Basement [Key Locked]\n";
                    cout << "Enter choice: ";
                    switch (getSafeChoice()) {
                        case 1: targetRoom = 0; break;
                        case 2: targetRoom = 4; break;
                        default: cout << "Invalid choice! Try again.\n";
                    }
                    break;

                case 4: // Basement
                    cout << "\n1. Climb back to Kitchen\n";
                    cout << "Enter choice: ";
                    if (getSafeChoice() == 1) targetRoom = 3;
                    else cout << "Invalid choice! Try again.\n";
                    break;

                case 5: // Secret Study
                    cout << "\n1. Return to Library\n";
                    cout << "2. Combine Items / Treasures (Operator '+')\n";
                    cout << "Enter choice: ";
                    switch (getSafeChoice()) {
                        case 1: targetRoom = 1; break;
                        case 2: player.combineMenu(); break;
                        default: cout << "Invalid choice! Try again.\n";
                    }
                    break;

                case 6: // Balcony
                    cout << "\n1. Go back inside Bedroom\n";
                    cout << "Enter choice: ";
                    if (getSafeChoice() == 1) targetRoom = 2;
                    else cout << "Invalid choice! Try again.\n";
                    break;
            }

            if (targetRoom != -1) {
                if (rooms[targetRoom].tryEnter(player)) {
                    player.setCurrentRoom(targetRoom);
                }
            }
        }

        // Automatically combine any uncombined treasures at the end of run
        player.finalizeTreasuresAtEnd();

        // Win / Lose Messages & Scoreboard Update
        cout << "\n==============================================================\n";
        if (player.hasEscaped()) {
            cout << "VICTORY! CONGRATULATIONS, " << player.getPlayerName() << "!\n";
            cout << "Mode: " << diffName << " | Lives Left: " << player.getLives()
                 << " | Total Treasure: " << player.getTotalGold() << " Gold"
                 << " | Final Score: " << player.getScore() << "!\n";
            scoreboard.push_back({player.getPlayerName(), diffName, "WIN",
                                  player.getLives(), player.getTotalGold(), player.getScore()});
        } else {
            cout << "GAME OVER! YOU LOST, " << player.getPlayerName() << "!\n";
            cout << "Mode: " << diffName << " | Total Treasure: " << player.getTotalGold() << " Gold"
                 << " | Final Score: " << player.getScore() << "\n";
            scoreboard.push_back({player.getPlayerName(), diffName, "LOSE",
                                  0, player.getTotalGold(), player.getScore()});
        }
        cout << "==============================================================\n";

        displayScoreboard(scoreboard);

        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\nThank you for playing Haunted Mansion Text Adventure!\n";
    return 0;
}
