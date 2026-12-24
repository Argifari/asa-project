#ifndef VARIABLES_H
#define VARIABLES_H
#include <string>
#include <vector>   

using namespace std;



// *@brief Konstanta untuk mengurangi hitstun setiap hit
const int DECAY_FACTOR = 1;

struct MoveProperties {
    bool causesHardKnockdown;
    bool causesWallSplat;
    bool isAirborne;
};


struct CancelRoutes {
    std::vector<int> gatling;
    std::vector<int> special;
    std::vector<int> super;
    bool jumpCancel;
    bool romanCancel;

    // Helper untuk mengambil semua ID gerakan yang valid di-cancel sekaligus
    std::vector<int> getAllValidCancels() const {
        std::vector<int> all;
        all.insert(all.end(), gatling.begin(), gatling.end());
        all.insert(all.end(), special.begin(), special.end());
        all.insert(all.end(), super.begin(), super.end());
        return all;
    }
};


// *@brief Penyimpanan setiap nilai pada Node 
struct MoveData {
    int id;
    std::string name;
    std::string notation;
    std::string category;
    int damage;
    int startup;
    int active;
    int recovery;
    int attackLevel;
    int hitstun;
    int chHitstunBonus;
    float initialProration;
    float forcedProration;
    int tensionCost;
    int tensionGain;
    int pushback;
    int wallDamage;
    MoveProperties properties;
    CancelRoutes cancelRoutes;
};

// *@brief Penyimpanan setiap ruang status saat penjelajahan 
struct State {
    uint8_t lastMoveId;
    uint8_t hitstunLeft;
    uint8_t comboCount;
    uint8_t tension;          
    uint16_t wallDamage;      
    float currentProration;   
    int totalDamage;
    bool isCounterHit;
};


// *@brief Penyimpanan setiap node pada queue BFS  
struct BfsNode {
    State state;
    vector<string> rute;
    int lastMoveId;

    BfsNode(State s, vector<string> r, int id) : state(s), rute(r), lastMoveId(id) {}
};




#endif