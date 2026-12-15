#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;
const int MAX_PLAYERS = 50; // max players allowed in the game. (using 50 instead of 40 incase new players added later)
const int TOTAL_TEAMS = 8; // total teams allowed in the game.
const int SQUAD_MEMBERS = 5; // max amount of players per team.
const int STARTING_BUDGET = 125; // starting budget to draft a beginner team.
const string ADMIN_PASSWORD = "admin123"; // admin password so game playing managers cant access admin tasks.

string playerNames[MAX_PLAYERS]; 
int playerCost[MAX_PLAYERS];
int playerStats[MAX_PLAYERS][3]; // column 1 holds attack, column 2 holds defense, column 3 holds stamina.
bool isDrafted[MAX_PLAYERS]; // holds false if not drafted, holds true if drafted.
int totalPlayers = 0; // this number increases with every new player added into the database.

string teamNames[TOTAL_TEAMS];
int teamSquads[TOTAL_TEAMS][SQUAD_MEMBERS];

void displayAllPlayers(int count, bool onlyAvailable);
void addNewPlayer();
void loadPlayersFromFile();
void managerMenu();
void adminMenu();
bool verifyAdminPassword();
void displayMainMenu();
void editPlayerInDatabase();
void resetTournamentHistory();
void draftUserSquad();
void generateAITeams(int squads[][SQUAD_MEMBERS], bool drafted[], int num);
int calculateTeamPower(int teamID, int tactic);
int simulateMatch(int teamA, int teamB, int* scoreA, int* scoreB);
int playKnockoutRound(int activeTeams[], int numTeams);
void updateManagerRecord(int championID, int& played, int& won);
void saveTournamentResult(int championID);
void viewTournamentHistory();

void displayMainMenu(){
    cout<<"=================================================="<<endl;
    cout<<"|    8-TEAM 5-A-SIDE KNOCKOUT FOOTBALL MANAGER   |"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"|                                                |"<<endl;
    cout<<"|   [1] Enter as Manager                         |"<<endl;
    cout<<"|   [2] Enter as Admin                           |"<<endl;
    cout<<"|   [3] Exit Game                                |"<<endl;
    cout<<"|                                                |"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Select your role (1-3): ";
}