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

bool verifyAdminPassword(){
    string enteredPassword;
    cout<<"Enter Admin Password: ";
    cin>>enteredPassword;

    if (enteredPassword == ADMIN_PASSWORD){
        return true;
    } else {
        return false;
    }
}

void managerMenu(){
    int choice = 0;
    int tournamentsPlayed = 0;
    int tournamentsWon = 0;

    do {
        cout<<"--- MANAGER MENU ---"<<endl;
        cout<<"1. View Available Players"<<endl;
        cout<<"2. Draft Squad & Play Tournament"<<endl;
        cout<<"3. View Tournament History"<<endl;
        cout<<"4. Back to Main Menu"<<endl;
        cout<<"Enter your choice (1-4): ";
        cin>>choice;

        switch (choice){
        case 1:
            cout<<"Opening Player Market..."<<endl;
            displayAllPlayers(totalPlayers,true); // passing it as true so managers can only view available players
            break;
        case 2:
            {
            cout<<"Starting Squad Draft..."<<endl;
            draftUserSquad();
            generateAITeams(teamSquads, isDrafted, totalPlayers);

            int initialTeams[TOTAL_TEAMS];
            for (int i = 0; i < TOTAL_TEAMS; i++){
                initialTeams[i] = i;
            }

            int championID = playKnockoutRound(initialTeams, TOTAL_TEAMS);
            updateManagerRecord(championID, tournamentsPlayed, tournamentsWon);
            saveTournamentResult(championID);
            break;
        }
        case 3:
            cout<<"Loading Tournament History..."<<endl;
            viewTournamentHistory();
            break;
        case 4:
            cout<<"Returning To Main Menu..."<<endl;
            break;
        default:
            cout<<"Invalid choice! Please enter 1 to 4."<<endl;
            break;
        }
    } while (choice != 4);
}   

void adminMenu(){
    int choice;
    do {
        cout<<"--- ADMIN MENU ---"<<endl;
        cout<<"1. View All Players"<<endl;
        cout<<"2. Add New Player"<<endl;
        cout<<"3. Edit Player Stats or Cost"<<endl;
        cout<<"4. Reset Tournament History"<<endl;
        cout<<"5. Back to Main Menu"<<endl;
        cout<<"Enter your choice (1-5): ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Displaying All Players..."<<endl;
                displayAllPlayers(totalPlayers,false); // passing it as false so admin can view both drafted and available players
                break;
            case 2:
                cout<<"Adding a New Player..."<<endl;
                addNewPlayer();
                break;
            case 3:
                cout<<"Editing Player..."<<endl;
                editPlayerInDatabase();
                break;
            case 4:
                cout<<"Resetting Tournament Records..."<<endl;
                resetTournamentHistory();
                break;
            case 5:
                cout<<"Returning to Main Menu..."<<endl;
                break;
            default:
                cout<<"Invalid Choice! Please enter 1 to 5"<<endl;
                break;
        }
    } while (choice != 5);
}

void loadPlayersFromFile(){
    ifstream inFile("players.txt"); // open the file for reading (like cin, but from a file).

    if (!inFile){ // file missing or wrong name/folder.
        cout<<"Error: Could not open players.txt!"<<endl;
        return;
    }

    totalPlayers = 0;

    // Keep reading 5 values per line until the file ends or the arrays are full.
    while (totalPlayers < MAX_PLAYERS &&
           inFile>>playerNames[totalPlayers]
                 >>playerCost[totalPlayers]
                 >>playerStats[totalPlayers][0]   // attack
                 >>playerStats[totalPlayers][1]   // defense
                 >>playerStats[totalPlayers][2]){ // stamina
        isDrafted[totalPlayers] = false; // nobody has drafted this player yet.
        totalPlayers++;
    }

    inFile.close();
    cout<<"Loaded "<<totalPlayers<<" players from database."<<endl;
}

void addNewPlayer(){
    if (totalPlayers >= MAX_PLAYERS){
        cout<<"Database is full! Cannot Add New Players";
        return;
    }

    string newName;
    int newCost, newAtt, newDef, newSta;

    cout<<"Enter Player Name: ";
    cin>>newName;

    cout<<"Enter Player Cost(10 to 30): ";
    cin>>newCost;

    cout<<"Enter Player Attack(1 to 99): ";
    cin>>newAtt;

    cout<<"Enter player Defense(1 to 99): ";
    cin>>newDef;

    cout<<"Enter player Stamina(1 to 99): ";
    cin>>newSta;

    playerNames[totalPlayers] = newName;
    playerCost[totalPlayers] = newCost;
    playerStats[totalPlayers][0] = newAtt;
    playerStats[totalPlayers][1] = newDef;
    playerStats[totalPlayers][2] = newSta;
    isDrafted[totalPlayers] = false;

    ofstream outFile("players.txt", ios::app);

    if (!outFile)
    {
        cout<<"Error: Could not open players.txt to save!"<<endl;
        return;
    }

    outFile << endl // use of endl here incase 40th player entry didnt end the line, this will take the new entry straight to next line
            << newName << " "
            << newCost << " "
            << newAtt << " "
            << newDef << " "
            << newSta;

    outFile.close();

    totalPlayers++;

    cout << "Player added and saved to database successfully!" << endl;
}
void displayAllPlayers(int count, bool onlyAvailable){
    cout<<"------------------------------------------------------------------"<<endl;
    cout<<"ID\tName\t\tCost\tATT\tDEF\tSTA\tStatus"<<endl;
    cout<<"------------------------------------------------------------------"<<endl;

    for(int i = 0; i < count; i++){
        if (onlyAvailable == true && isDrafted[i] == true){
            continue;
        }

        cout << i + 1 << "\t";
        cout << playerNames[i];
        if (playerNames[i].length() < 8){
            cout << "\t\t";
        } else {
            cout << "\t";
        }
        cout << playerCost[i] << "\t";
        cout << playerStats[i][0] << "\t";
        cout << playerStats[i][1] << "\t";
        cout << playerStats[i][2] << "\t";

        if (isDrafted[i] == true){
            cout<<"Drafted"<<endl;
        }else{
            cout<<"Available"<<endl; 
        }
        
    }

    cout<<"------------------------------------------------------------------"<<endl;

}

void editPlayerInDatabase(){

    if (totalPlayers <= 0)
    {
        cout<<"No players available in the database!"<<endl;
        return;
    }

    displayAllPlayers(totalPlayers,false);

    int playerID;

    cout<<"Enter the Player ID to edit (1 to "<<totalPlayers<<"): ";
    cin>>playerID;

    if (playerID < 1 || playerID > totalPlayers)
    {
        cout<<"Invalid Player ID!"<<endl;
        return;
    }

    int index = playerID - 1;

    cout<<"\nEditing Player: "<<playerNames[index]<<endl;

    cout<<"Enter new Cost in coins: ";
    cin>>playerCost[index];

    cout<<"Enter new Attack rating (1-99): ";
    cin>>playerStats[index][0];

    cout<<"Enter new Defense rating (1-99): ";
    cin>>playerStats[index][1];

    cout<<"Enter new Stamina rating (1-99): ";
    cin>>playerStats[index][2];


    ofstream outFile("players.txt");

    if (!outFile){
        cout<<"Error: Could not open players.txt to save changes!"<<endl;
        return;
    }

    for (int i = 0; i < totalPlayers; i++){
        outFile << playerNames[i] << " "
                << playerCost[i] << " "
                << playerStats[i][0] << " "
                << playerStats[i][1] << " "
                << playerStats[i][2];

        if (i < totalPlayers - 1){
            outFile<<endl;
        }
    }

    outFile.close();

    cout<<"Player updated and saved to players.txt successfully!"<<endl;
}

void resetTournamentHistory(){
    char confirm;

    cout<<"Are you sure you want to erase all tournament history? (y/n): ";
    cin>>confirm;

    if (confirm != 'y' && confirm != 'Y'){
        cout<<"Reset cancelled."<<endl;
        return;
    }

    ofstream outFile("tournament_history.txt", ios::trunc); // ios::trunc erases all existing content in a file when opened

    if (!outFile){
        cout<<"Error: Could not access tournament_history.txt!"<<endl;
        return;
    }

    outFile.close();

    cout<<"Tournament history has been cleared successfully!"<<endl;
}

void draftUserSquad()
{
    
    for (int i = 0; i < totalPlayers; i++){
        isDrafted[i] = false;
    }

    cout<<"Enter your team name (single word, no spaces): ";
    cin>>teamNames[0];

    
    int budget = 125;
    int pickedCount = 0;


    while (pickedCount < SQUAD_MEMBERS){
        cout << "\nBudget Remaining: " << budget << " coins" << endl;
        cout << "Players Drafted: " << pickedCount
             << " / " << SQUAD_MEMBERS << endl;

        displayAllPlayers(totalPlayers, true);

        int playerID;

        cout<<"Enter Player ID to draft (1 to "
            << totalPlayers<<"): ";
        cin>>playerID;

        if (playerID < 1 || playerID > totalPlayers)
        {
            cout<<"Invalid Player ID! Try again."<<endl;
            continue;
        }


        int index = playerID - 1;

        if (isDrafted[index] == true){
            cout<<"You already drafted this player! Choose someone else."<<endl;
            continue;
        }

        if (playerCost[index] > budget){
            cout<<"Not enough coins! Pick a cheaper player."<<endl;
            continue;
        }

    
        teamSquads[0][pickedCount] = index;

        isDrafted[index] = true;

        budget = budget - playerCost[index];

        pickedCount++;

        cout<<playerNames[index]<<" joined "
            <<teamNames[0] << "!"<<endl;

        if (pickedCount < SQUAD_MEMBERS){
            int cheapestCost = 9999;

            for (int i = 0; i < totalPlayers; i++)
            {
                if (isDrafted[i] == false &&
                    playerCost[i] < cheapestCost)
                {
                    cheapestCost = playerCost[i];
                }
            }


            if (budget < cheapestCost){
                cout << "\nYou ran out of coins before finishing a 5-man squad!" << endl;
                cout << "Restarting your draft..." << endl;

                budget = 125;
                pickedCount = 0;

                for (int i = 0; i < totalPlayers; i++)
                {
                    isDrafted[i] = false;
                }
            }
        }
    }

    
    cout<<"\nSquad draft complete! Your 5 players are ready."<<endl;

    cout<<"\nYour Team: " << teamNames[0]<<endl;

    cout<<"\nYour Squad:"<<endl;

    for (int i = 0; i < SQUAD_MEMBERS; i++){
        int index = teamSquads[0][i];

        cout<<i + 1<<". "<<playerNames[index]
            <<" - "<<playerCost[index]<<" coins"<<endl;
    }

}
void generateAITeams(int squads[][SQUAD_MEMBERS], bool drafted[], int num){

    teamNames[1] = "Real_Madrid";
    teamNames[2] = "Man_United";
    teamNames[3] = "Bayern";
    teamNames[4] = "Liverpool";
    teamNames[5] = "Arsenal";
    teamNames[6] = "Barcelona";
    teamNames[7] = "PSG";

    int availableCount = 0;

    for (int i = 0; i < num; i++){
        if (drafted[i] == false){
            availableCount++;
        }
    }

    if (availableCount < (TOTAL_TEAMS - 1) * SQUAD_MEMBERS){
        cout<<"Not enough available players to generate AI teams!"<<endl;
        return;
    }

    for (int team = 1; team < TOTAL_TEAMS; team++){
        int picked = 0;

        while (picked < SQUAD_MEMBERS){
            int randIndex = rand() % num; // Generate random player index

            if (drafted[randIndex] == false){ // Check if player is available
                squads[team][picked] = randIndex; // Assign player to AI team

                drafted[randIndex] = true; // Mark player as drafted

                picked++;
            }
        }
    }

    
    cout<<"\n=========================================="<<endl;
    cout<<"        ALL 8 TOURNAMENT ROSTERS          "<<endl;
    cout<<"=========================================="<<endl;

    for (int t = 0; t < TOTAL_TEAMS; t++){
        cout << "\nTeam " << t + 1 << ": " << teamNames[t] << endl;

        for (int p = 0; p < SQUAD_MEMBERS; p++){
            int playerIndex = squads[t][p];

            cout << "   - " << playerNames[playerIndex]
                 << " (ATT: " << playerStats[playerIndex][0]
                 << ", DEF: " << playerStats[playerIndex][1]
                 << ", STA: " << playerStats[playerIndex][2]
                 << ")" << endl;
        }

        cout<<endl;
    }
}

int calculateTeamPower(int teamID, int tactic){
    int totalAtt = 0;
    int totalDef = 0;
    int totalSta = 0;

    for(int i = 0; i < SQUAD_MEMBERS; i++){
        int playerindex = teamSquads[teamID][i];

        totalAtt += playerStats[playerindex][0];
        totalDef += playerStats[playerindex][1];
        totalSta += playerStats[playerindex][2];
    }

    int basePower = (totalAtt + totalDef + totalSta) / 3;

    switch (tactic){
    case 1:
        if (totalAtt > totalDef){
                basePower += 15;
            }else{
                basePower -= 10;
            }
        break;
    case 2:
        basePower += 5;
        break;
    case 3:
        if (totalDef >= totalAtt){
                basePower += 15;
            }else{
                basePower -= 10;
            }
        break;  
    default:
        break;
    }

    return basePower;
}
int simulateMatch(int teamA, int teamB, int* scoreA, int* scoreB){
    cout<<"\n--------------------------------------------------"<<endl;
    cout<<"MATCH: "<<teamNames[teamA]<<" VS "<<teamNames[teamB]<<endl;
    cout<< "--------------------------------------------------"<<endl;

    int tacticA,tacticB;

    // Choose tactic for Team A
    if (teamA == 0)
    {
        while (true)
        {
            cout << "Choose your tactic for " << teamNames[0]
                 << " (1 = Attack, 2 = Balanced, 3 = Defend): ";

            cin >> tacticA;

            if (cin.fail() || tacticA < 1 || tacticA > 3)
            {
                cin.clear();
                cin.ignore(10000, '\n');

                cout << "Invalid tactic! Please enter 1, 2, or 3."
                     << endl;
            }
            else
            {
                break;
            }
        }
    }
    else
    {
        tacticA = (rand() % 3) + 1;
    }

    // Choose tactic for Team B
    if (teamB == 0)
    {
        while (true)
        {
            cout << "Choose your tactic for " << teamNames[0]
                 << " (1 = Attack, 2 = Balanced, 3 = Defend): ";

            cin >> tacticB;

            if (cin.fail() || tacticB < 1 || tacticB > 3)
            {
                cin.clear();
                cin.ignore(10000, '\n');

                cout << "Invalid tactic! Please enter 1, 2, or 3."
                     << endl;
            }
            else
            {
                break;
            }
        }
    }
    else
    {
        tacticB = (rand() % 3) + 1;
    }

    // Calculate team powers
    int powerA = calculateTeamPower(teamA, tacticA);
    int powerB = calculateTeamPower(teamB, tacticB);

    // Calculate goals
    int goalsA = ((powerA - 360) / 20) + (rand() % 3);
    int goalsB = ((powerB - 360) / 20) + (rand() % 3);

    if (goalsA < 0)
        goalsA = 0;

    if (goalsB < 0)
        goalsB = 0;

    // Store scores using pointer dereferencing
    *scoreA = goalsA;
    *scoreB = goalsB;

    cout << "\nFull-Time Score: " << teamNames[teamA]
         << " " << *scoreA << " - " << *scoreB
         << " " << teamNames[teamB] << endl;

    // Determine winner
    if (*scoreA > *scoreB)
    {
        cout << "Winner: " << teamNames[teamA] << endl;
        return teamA;
    }
    else if (*scoreB > *scoreA)
    {
        cout << "Winner: " << teamNames[teamB] << endl;
        return teamB;
    }
    else
    {
        cout << "\nMatch is tied! Heading to a Penalty Shootout..."
             << endl;

        int penA = (rand() % 5) + 1;
        int penB = (rand() % 5) + 1;

        // Sudden death if penalties are equal
        if (penA == penB)
        {
            if ((rand() % 2) == 0)
                penA++;
            else
                penB++;
        }

        cout << "Penalty Shootout: " << teamNames[teamA]
             << " (" << penA << ") - (" << penB << ") "
             << teamNames[teamB] << endl;

        if (penA > penB)
        {
            cout << "Winner on Penalties: "
                 << teamNames[teamA] << endl;
            return teamA;
        }
        else
        {
            cout << "Winner on Penalties: "
                 << teamNames[teamB] << endl;
            return teamB;
        }
    }
}
int playKnockoutRound(int activeTeams[], int numTeams){
    if (numTeams == 1){
        cout<<"\n=================================================="<<endl;
        cout<<"   TOURNAMENT CHAMPION: "<<teamNames[activeTeams[0]]<<endl;
        cout<<"=================================================="<<endl;

        return activeTeams[0];
    }

    cout << "\n";

    if (numTeams == 8)
    {
        cout << "================ QUARTER-FINALS ================"
             << endl;
    }
    else if (numTeams == 4)
    {
        cout << "================= SEMI-FINALS =================="
             << endl;
    }
    else if (numTeams == 2)
    {
        cout << "================== GRAND FINAL ================="
             << endl;
    }

    // Array to store winners
    int nextRoundTeams[4];
    int matchIndex = 0;

    // Pair teams and simulate matches
    for (int i = 0; i < numTeams; i += 2)
    {
        int teamA = activeTeams[i];
        int teamB = activeTeams[i + 1];

        int goalsA = 0;
        int goalsB = 0;

        // Simulate match and get winner
        int winner = simulateMatch(teamA, teamB, &goalsA, &goalsB);

        // Store winner for next round
        nextRoundTeams[matchIndex] = winner;
        matchIndex++;
    }

    // RECURSION: Move to the next round
    return playKnockoutRound(nextRoundTeams, numTeams / 2);
} 

void updateManagerRecord(int championID, int& played, int& won){
    played++;

    if (championID == 0){
        won++;
        cout << "\nCONGRATULATIONS! You led " << teamNames[0] << " to glory!" << endl;
    } else {
        cout << "\nTough luck! " << teamNames[championID] << " won the trophy this time." << endl;
    }

    cout << "--------------------------------------------------" << endl;
    cout << "MANAGER CAREER RECORD (Current Session)" << endl;
    cout << "Tournaments Played: " << played << endl;
    cout << "Tournaments Won:    " << won << endl;
    cout << "--------------------------------------------------" << endl;
}

void saveTournamentResult(int championID){
    // Open file in append mode
    ofstream outFile("tournament_history.txt", ios::app);

    // Check if file opened successfully
    if (!outFile)
    {
        cout << "Error: Could not save to tournament_history.txt!"
             << endl;
        return;
    }

    // Determine manager's result
    string status;

    if (championID == 0)
    {
        status = "CHAMPION";
    }
    else
    {
        status = "Eliminated";
    }

    // Write tournament summary
    outFile << "Manager Club: " << teamNames[0]
            << " | Tournament Winner: " << teamNames[championID]
            << " | Result: " << status << endl;

    // Close file
    outFile.close();

    cout << "Tournament result saved to history!" << endl;
}
void viewTournamentHistory(){
    // Open tournament history file
    
    ifstream inFile("tournament_history.txt");

    // Check if file exists
    if (!inFile)

    {

        cout << "No tournament history found yet. "
             << "Play a tournament first!" << endl;
        return;

    }


    // Display decorated header
    cout << "\n=================================================================="
         << endl;
    cout << "                     PAST TOURNAMENT HISTORY"
         << endl;
    cout << "=================================================================="
         << endl;

    string line;

    bool hasRecords = false;


    // Read and display every line
    while (getline(inFile, line))
    {

        if (line != "")
        {
            cout << line << endl;
            hasRecords = true;
        }
    }


    // Check if history is empty
    if (hasRecords == false)
    {
        cout << "Tournament history is currently empty."

             << endl;
    }

    // Close file
    inFile.close();

    cout << "=================================================================="<< endl;
}


int main(){


    srand(time(0)); // this starts our time clock for random generation. This will later help with auto generating teams, random goals and penalty shootouts.
    loadPlayersFromFile();

    int rolechoice;

    do {
        displayMainMenu();
        cin>>rolechoice;

        switch(rolechoice){  // switch statement to enter either manager or admin menu, or exiting the program
        case 1:

            cout<<"Entering Manager mode..."<<endl;
            managerMenu();
            break;


        case 2:
            if (verifyAdminPassword() == true){
                cout<<"Access granted! Entering Admin mode..."<<endl;
                adminMenu();
            } else {
                cout<<"Wrong Password! Access denied."<<endl;
            }
            break;
            case 3:
                cout<<"Exiting game, Goodbye!";
                break;
        default:
            cout<<"Invalid choice, Please choose 1 , 2 or 3"<<endl;
            break;
        }

    } while (rolechoice != 3);
    
 

    return 0;
}