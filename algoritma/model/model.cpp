#include <iostream>
#include "../json.hpp"
#include "model.h"
#include <fstream>
#include "./variables/variables.h"

using namespace std;

using json = nlohmann::json;


MoveData searchMoveById(int id, const vector<MoveData>& databaseSol) {
    for (const auto& m : databaseSol) {
        if (m.moveID == id) return m;
    }
    return MoveData();
}


void readMoveData(const string& sourceFile, vector<MoveData>& listMoves) {
    ifstream file(sourceFile);

    // Membuka file
    if (!file.is_open()) {
        cout<<"[ERROR] Gagal membuka file: "<<sourceFile<< endl;
        return;
    }

    // parsing setiap data di JSON
    json jData;
    try {
        file >> jData;
    }catch (json::parse_error& e) {
        cout<< "[ERROR] Gagal parsing JSON: "<< e.what() << endl;
        file.close();
        return;
    }

    file.close();
    listMoves.clear();

    // Memasukkan data yang telah diparsing ke dalam vector 
    for (const auto& item : jData["moves"]) {
        MoveData move;

        move.id               = item["id"];
        move.name             = item["name"];
        move.notation         = item["notation"];
        move.category         = item["category"];
        move.damage           = item["damage"];
        move.startup          = item["startup"];
        move.active           = item["active"];
        move.recovery         = item["recovery"];
        move.attackLevel      = item["attackLevel"];
        move.hitstun          = item["hitstun"];
        move.chHitstunBonus   = item["chHitstunBonus"];
        move.initialProration = item["initialProration"];
        move.forcedProration  = item["forcedProration"];
        move.tensionCost      = item["tensionCost"];
        move.tensionGain      = item["tensionGain"];
        move.pushback         = item["pushback"];
        move.wallDamage       = item["wallDamage"];

        move.properties.causesHardKnockdown = item["properties"]["causesHardKnockdown"];
        move.properties.causesWallSplat     = item["properties"]["causesWallSplat"];
        move.properties.isAirborne          = item["properties"]["isAirborne"];

        move.cancelRoutes.gatling     = item["cancelRoutes"]["gatling"].get<std::vector<int>>();
        move.cancelRoutes.special     = item["cancelRoutes"]["special"].get<std::vector<int>>();
        move.cancelRoutes.super       = item["cancelRoutes"]["super"].get<std::vector<int>>();
        move.cancelRoutes.jumpCancel  = item["cancelRoutes"]["jumpCancel"];
        move.cancelRoutes.romanCancel = item["cancelRoutes"]["romanCancel"];

        listMoves.push_back(move);
    }

    cout<< "[SUKSES] Prosedur berhasil memuat " << listMoves.size() << 
    " simpul gerakan ke memori.\n";

}

